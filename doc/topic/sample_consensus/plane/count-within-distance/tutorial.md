# 普通平面内点计数的 RVV 实现

一次平面计数使用固定系数 `(a,b,c,d)`、double 阈值和索引列表，返回内点出现次数。RANSAC（随机采样一致性）每次生成有效平面假设后调用计数。[公开接口](https://pointclouds.org/documentation/classpcl_1_1_sample_consensus_model_plane.html) · [主题命令](../../../../../topic/sample_consensus/plane/count-within-distance/doc/run-command.md)

## 普通入口与批计算

PCL 的 `sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp` 中，公开 `countWithinDistance` 首先检查模型有效性，已有 x86 SIMD 路径由宏分流。普通循环按给定索引构造齐次坐标，取 float 点积的绝对值，与 double 阈值严格比较。

```cpp
Eigen::Vector4f pt ((*input_)[(*indices_)[i]].x,
                    (*input_)[(*indices_)[i]].y,
                    (*input_)[(*indices_)[i]].z,
                    1.0f);
if (std::abs (model_coefficients.dot (pt)) < threshold)
  nr_p++;
```

法向量归一化时，距离为 $|ax+by+cz+d|$。第四项的齐次坐标固定为 1，索引的每次出现都参与计算。相邻索引彼此独立，可并行读入坐标、计算点积并统计掩码位数。

## 从向量系数助手开始迁移

V1 保留原向量系数参数的数学助手和调用，以当前已提交的点字段助手适配读取。V3 接入后的每批 XYZ 读取完成后执行以下计算。

```cpp
const vfloat32m2_t v_dist = distRVV_f32m2 (v_px, v_py, v_pz, v_a, v_b, v_c, v_d, vl);
const vbool16_t v_mask = __riscv_vmflt_vf_f32m2_b16 (v_dist, t, vl);
nr_p += __riscv_vcpop_m_b16 (v_mask, vl);
```

`v_a` 至 `v_d` 各为同一个平面系数广播后的向量，数学助手只计算距离，读取留给调用方。历史数学核从常数 d 开始融合乘加。当前三个版本都先累加 XYZ，再加 d。现有标量系数签名用于法线模型，按其当前实现维护。[各版本补丁](../../../../../topic/sample_consensus/plane/count-within-distance/patch/README.md)

## 严格阈值转换

`DoubleThreshold` 的平面系数为 `(0,0,1,0)`，末点为 z=0.125f。输入 double 阈值恰为 0.125 时计 0；输入 `std::nextafter(0.125,1.0)` 时计 1。将后一阈值就近转为 float 得 0.125，旧比较遗漏内点。这一误差与点积计算无关。

V1 使用 `vfwcvt.f.f.v` 精确扩宽单精度残差，再用 `vmflt.vf` 与调用者的 double 阈值比较。每批有效通道数保持不变。V2 和 V3 将转换移到循环外。

设 $U$ 是正 double 阈值 $T$ 的向上 float 取整。任何非负 float 残差 $r$ 的严格条件 $r<T$ 等价于 $r<U$，因为相邻两种 float 表示之间没有其他 float 值。候选只在进入批循环前做一次转换。

```cpp
if (!(threshold > 0.0) || i >= total_n)
  return 0;
float t = std::numeric_limits<float>::infinity ();
if (threshold <= std::numeric_limits<float>::max ())
{
  t = static_cast<float> (threshold);
  if (static_cast<double> (t) < threshold)
    t = std::nextafter (t, std::numeric_limits<float>::infinity ());
}
```

正阈值超过 float 最大值时，float 无穷仍可排除无穷残差。NaN 或非正阈值的合法计数结果为零。次正规数、恰好相等与两侧的相邻 double 都由测试核对。

## 计算次序与精度取舍

修正前的 V1 在阈值为 0.5 的抵消例中出现计数差异。取 `(0.5,0.5,√0.5,1)` 和 `(2²⁵,−2²⁵,0)`，先累加 XYZ 的两个大项相消，再加 d 得 1；从 d 开始累加，1 在 float 舍入中丢失，随后抵消得 0。另一组 d 为 −2²⁴、x 为 2²⁵、y 为 2 的反例则出现漏计。

当前 RISC-V Release 的 Eigen 普通点积经编译器生成 `b*y`、融合加入 `a*x`、融合加入 `c*z`、最后加 d。当前 V1 至 V3 在向量系数助手中采用该顺序。

```cpp
auto res = __riscv_vfmul_vv_f32m2 (b_vec, y_vec, vl);
res = __riscv_vfmacc_vv_f32m2 (res, a_vec, x_vec, vl);
res = __riscv_vfmacc_vv_f32m2 (res, c_vec, z_vec, vl);
res = __riscv_vfadd_vv_f32m2 (res, d_vec, vl);
return __riscv_vfsgnjx_vv_f32m2 (res, res, vl);
```

融合乘加只舍入一次，计算路径比从 d 开始多一个向量操作。此处保持固定的浮点求值顺序。编译配置变化会影响普通实现的融合方式，在极接近门限的点可能出现舍入归属差异。专项诊断以高精度齐次点积 $r_*$ 为独立参考，令 $S=|ax|+|by|+|cz|+|d|$，对有限、未溢出的 float 运算检查差异点的真实距阈值 $|r_*-T|$ 是否落在保守测试界 $8\epsilon S+\mathrm{FLT\_MIN}$ 内。该界以 float epsilon 及乘积量级解释舍入变化，记录真实观察的差异数量和最大边界距离。它属于工作台测试，所有兼容点的生产 RVV 循环仍执行同一融合计算、阈值比较和掩码计数。具体观测在[报告](report.md)列出。

## 索引和字段加载

索引宽度为 32 位、注册的 XYZ 字段为对齐 float，且成员布局及注册字节偏移吻合时，允许通过已提交的字段助手取点。`pcl::rvv::offsetsFitU32<PointT>(input_->size())` 返回真时，保证合法点号转为 32 位字节偏移时可表示。不满足地址表示或点型条件的合法输入交给普通计数。

`PointXYZI` 在本构建中占 32 字节，XYZ 位于 0、4、8。索引 `[5,2,5]` 转换为记录字节偏移 `[160,64,160]`，同一个点号出现两次即计算两次。恒等列表先通过端点预检，再用 `vid` 核实每批的实际点号序列。索引位置等于点号的批次调用 `strided_load3_f32m2`。其余批次调用 `indexed_load3_f32m2`，相邻字段用索引分段读，有间隔字段按各自基址读。V1 和 V2 使用 `indexed_load3_fields_f32m2` 作为读取方式的独立对照。已归档的等差步长试验从端点推导步长并逐批核实。实际完整入口测量支持当前 V3 的读法。

云大小和索引列表长度不同。宽记录上界反例使用一 MiB 点记录，4097 项云中点号 4096 的偏移等于 2³²，三个重复内点应计 3。未对齐、未注册及注册字段与成员别名不重合的用例核对普通分流。

Jupiter 的 e32m2 在 256 位 VLEN 下最多处理 16 个 float 元素。循环每次按剩余长度调用 `vsetvl`，本次计算到 `vl`，由 `i += vl` 推进起点；最后不足最大批长的输入仍用向量操作。17、33 项及非零起点的专项测试验证了末批和重复下标。

## 测量

性能程序只测通过基础模型的公开计数调用。轴向 `PointXYZ` 输入及局部换位索引用于核对相同工作负载下的历史结果。`PointXYZI` 的正常恒等、递增非连续、随机含重复和临界混合输入分别采样。模型及点云提前准备，在计时前后核对已知内点数。所有计时区间包含模型验证、索引、读取、计算及掩码计数。[实测、数值结果及接入依据](report.md)
