# 从逐点计数推导 RVV 的掩码归约

## 问题与手算

RANSAC 每试一个候选平面，就用 `countWithinDistance()` 统计支持这个平面的内点数。模型用同一个索引分别读取点坐标、点法线与曲率，最终返回一个计数。这里统计的是索引序列中的每一次出现。重复索引通过阈值时，每次都贡献 1。[^ransac]<sup>,</sup>[^ordinary]。

设平面方向为单位向量 $\mathbf n_p=(a,b,c)$，偏移为 $d$。点 $i$ 的位置、单位法线和曲率分别为 $\mathbf p_i$、$\mathbf n_i$ 与 $\kappa_i$。基础法线权重是 $w_0$，锐角 $\theta_i$ 以弧度计。常规输入上的几何项、锐角与混合残差为[^model]<sup>,</sup>[^ordinary]。

$$
\begin{aligned}
g_i &= \left|\mathbf n_p\cdot\mathbf p_i+d\right|, \\
\theta_i &= \arccos\!\left(\min\{1,\left|\mathbf n_p\cdot\mathbf n_i\right|\}\right), \\
w_i &= w_0(1-\kappa_i), \\
D_i &= \left|w_i\theta_i+(1-w_i)g_i\right|.
\end{aligned}
$$

将 `UsesUnitDirections` 用例里的两次单项调用放在一起手算。平面是 $z=0.125$，两个点的 $z$ 都是 $0.1875$，所以 $g_i=0.0625$。曲率均为零，$w_i=w_0=0.5$，阈值 $T=0.1$。点 0 的点积为 $0.8$，$D_0=0.5\arccos(0.8)+0.03125\approx0.353$。点 1 的点积为 $-1$，锐角为零，$D_1=0.03125$。原用例分别断言两次计数为 0 和 1。[^unit]。

| 输入索引 | 点法线 | 几何项 $g_i$ | 锐角 $\theta_i$ | 残差 $D_i$ | 计入 |
| ---: | --- | ---: | ---: | ---: | :---: |
| 0 | `(0.6,0,0.8)` | 0.0625 | `acos(0.8)` | ≈ 0.353 | 0 |
| 1 | `(0,0,-1)` | 0.0625 | 0 | 0.03125 | 1 |

## 从逐项累加到分段计数

`countWithinDistanceStandard()` 在 `impl/sac_model_normal_plane.hpp` 中使用 `d_euclid`、`d_normal` 和 `weight` 表示 $g_i$、$\theta_i$ 和 $w_i$，每遇到一个命中就递增 `nr_p`。[^ordinary]。

```cpp
if (std::abs (weight * d_normal + (1.0 - weight) * d_euclid) < threshold)
{
  nr_p++;
}
```

第 $j$ 个输入项使用索引 $i_j$。它的比较结果可以独立计算成一位 $m_j$。因此总计数也能先在每个向量段内相加，再把各段内点数累加起来。这里的和按输入位置 $j$ 计算，保留重复索引的贡献。

$$
m_j=\mathbf{1}\{D_{i_j}<T\},\qquad C=\sum_{j=0}^{N-1}m_j.
$$

例如把前面的两项放进同一段，残差比较产生 `{0, 1}`。本段只需数掩码里有几个 1。[^rvv]。

![两点的残差与阈值 0.1 比较，得到掩码 0 和 1，本段有一个内点](img/mask-count.svg)

## 在公开入口分流

公开入口先检查法线云和模型。RISC-V 构建定义 `__RVV10__` 时尝试向量计数。RVV 成员先在编译期核对索引位宽、字段类型和对齐，再进入内核。空的 `std::optional` 表示回到普通计数。即使向量结果为 0，`optional` 仍然有值，会直接返回。[^rvv-count]<sup>,</sup>[^build]。[入口分流的写法](../../../../../.agents/skills/pcl-workbench-implementation/SKILL.md#在原入口分流)

```cpp
#elif defined (__RVV10__)
  if (const auto count = countWithinDistanceRVV (model_coefficients, threshold))
    return *count;
#endif
  return countWithinDistanceStandard (model_coefficients, threshold);
```

### 阈值、权重与平面方向

`countWithinDistanceRVVKernel()` 在进入向量循环前检查字节偏移、阈值、权重和平面方向。任一检查提前返回空值时，公开入口都会回到 `countWithinDistanceStandard()`。[^rvv-count]。

```cpp
constexpr float max_float = std::numeric_limits<float>::max();
if (!pcl::rvv::offsetsFitU32<PointT>(points.size()) ||
    !pcl::rvv::offsetsFitU32<NormalT>(normals.size()) ||
    !(std::abs(threshold) <= max_float) || !std::isfinite(normal_weight))
  return std::nullopt;

// For a valid plane, the model coefficients supply a unit normal.
const Eigen::Vector3f plane = coefficients.head<3>();
const float plane_norm_sq = plane.squaredNorm();
constexpr float min_norm_sq = std::numeric_limits<float>::min();
if (!(plane_norm_sq >= min_norm_sq && plane_norm_sq <= max_float))
  return std::nullopt;

const float float_threshold = static_cast<float>(threshold);
const float weight_scale = static_cast<float>(normal_weight);
```

- **阈值与权重。** 普通计数用 `double` 阈值比较，向量计数用 `float_threshold`。转成 `float` 前要求阈值有限，绝对值至多为 `float` 最大有限值。非有限权重同样回到普通计数。`ExceptionalModelAndParameters` 传入一个混合残差为 `0.0625` 的点，正无穷阈值得到 1，NaN 阈值得到 0。报告的性能输入使用阈值 `0.03`。略大于 `float` 最大值的构造阈值用于验证窄化的范围边界[^ordinary]<sup>,</sup>[^nonfinite]<sup>,</sup>[^fixture]。
- **平面方向。** `squaredNorm()` 求 $a^2+b^2+c^2$。长度平方为零、低于 `float` 的最小正规正数、上溢或 NaN 时，普通路径按 `getAngle3D()` 的归一化规则处理。单位方向由上游模型提供，向量成员在检查通过后直接使用三个分量。`ExceptionalModelAndParameters` 也覆盖长度平方为零的情形[^ordinary]<sup>,</sup>[^model]<sup>,</sup>[^nonfinite]。

## 共用索引，分别算字节偏移

计数入口分别检查 `XYZFields<PointT>`、`NormalFields<NormalT>` 与 `Fields<NormalT, pcl::fields::curvature>` 的 `alignedF32`。通过后，`NormalFields<NormalT>::offsets` 提供法线分量的偏移。自定义点型应使注册偏移指向普通计数读取的相应成员。[字段特征的选用](../../../common/rvv-point-kernel/tutorial.md#点字段特征的命名与选用)

`countWithinDistanceRVV()` 用 `vsetvl` 决定本段处理几项，随后只加载一次索引。对点云和法线云分别乘以自己的记录大小。以索引 1 为例，偏移分别是 `sizeof(PointT)` 和 `sizeof(NormalT)`，都指向各自数组中的第 1 条记录。[^rvv-count]。

```cpp
const std::size_t vl = __riscv_vsetvl_e32m2(indices.size() - i);
const auto index = __riscv_vle32_v_u32m2(index_base + i, vl);
const auto point_offsets = pcl::rvv::byte_offsets_u32m2<PointT>(index, vl);
const auto normal_offsets = pcl::rvv::byte_offsets_u32m2<NormalT>(index, vl);
```

XYZ 和点法线都将注册偏移交给 `indexed_load3_f32m2()` 判断字段是否相邻。相邻时用一条索引分段加载。字段有间隔时按各自的基址读取。三项法线偏移是点型的编译期常量，同一种点型的每批索引都使用同一种读法。曲率单独读取，两种读法都能处理缺口、重复和乱序。[^rvv-count]。[点字段的共用加载方式](../../../common/rvv-point-kernel/tutorial.md#索引加载的字节偏移) · [法线取数复测](report.md#字段读取方式的选择)

```cpp
pcl::rvv_load::indexed_load3_f32m2<
    NormalT, NormalLayout::offsets[0], NormalLayout::offsets[1], NormalLayout::offsets[2]>(
    normal_base, normal_offsets, vl, nx, ny, nz);
```

`IndexedGappedNormals` 把值为 1 的字段放在 `normal_x` 与 `normal_y` 之间。若错误地把三个连续位置当成法线，读到的方向会旋转 90°，应被统计的点就会漏计。用例按倒序跨多个向量段，核对实际实现一直读取注册字段。[布局与尾段单项](../../../../../topic/sample_consensus/normal-plane/count-within-distance/doc/test-command.md#实际点型索引和尾段)

## 直接使用单位方向

SSE4.1、AVX2 和 RVV 的计数主循环都要求点法线与平面法向已归一化，直接用三分量点积求锐角。普通计数在求角时临时归一化两个方向。[各实现的求角方式](../select-within-distance/deferred/input-domain-recheck.md#计数主循环与尾段)

PCL 将平面前三个系数定义为单位方向。法线估计与原生 SIMD 用例在上游准备点法线。设第 $i$ 项的法线为 $(n_{ix},n_{iy},n_{iz})$，平面的单位方向为 $(a,b,c)$。计数用点积 $t_i$ 和 $u_i$ 求锐角的近似值。$Q$ 是公共数学函数使用的拟合多项式。[^model]<sup>,</sup>[^acute]<sup>,</sup>[^rvv-count]。[输入约定与兼容范围](../select-within-distance/tutorial.md#输入约定与归一化)

$$
t_i = a n_{ix} + b n_{iy} + c n_{iz},\qquad
u_i = \max(0,1-|t_i|),\qquad
\theta_i \approx \sqrt{u_i}\,Q(u_i).
$$

计数直接把三个平面分量传给接受标量的锐角重载。用 `vfmul.vf` 和两次 `vfmacc.vf` 算点积，源码无需显式广播三个系数。实际寄存器分配要看完整循环的反汇编。有限点积才进行上式中的截断，非有限项仍产生 NaN 角度。[^rvv-count]<sup>,</sup>[^acute]。[与选点的传参对照](../../../common/rvv-math/acos/tutorial.md#两个方向怎样传给锐角函数)

```cpp
const auto angle = pcl::getAcuteAngle3DRVV_f32m2(
    nx, ny, nz,
    plane[0], plane[1], plane[2], vl);
```

点 1 的反向单位法线与平面方向点积为 −1。取绝对值后 $u_i$ 为零，该点的残差只含几何项。普通 `getAngle3D()` 会归一化两条方向，所以非单位点法线可以产生不同结果。`NonUnitNormalDifference` 用 `(3,0,4)` 记录了这个行为边界。[^unit]<sup>,</sup>[^acute]。

## 迁入点距和 float 加权

`distRVV_f32m2()` 用已经加载的 XYZ，从偏移 $d$ 起做融合乘加，算出 `euclidean`。本例两项都得到 $0.0625$。接着用 `weight` 对应 $w_i$，以一次融合乘加合并角度项和几何项。`abs_distance` 是供比较的 $D_i$。[^rvv-count]。

```cpp
const auto weight = __riscv_vfmul_vf_f32m2(
    __riscv_vfrsub_vf_f32m2(curvature, 1.0f, vl), weight_scale, vl);
const auto distance = __riscv_vfmacc_vv_f32m2(
    __riscv_vfmul_vv_f32m2(weight, angle, vl),
    __riscv_vfrsub_vf_f32m2(weight, 1.0f, vl), euclidean, vl);
const auto abs_distance = __riscv_vfsgnjx_vv_f32m2(distance, distance, vl);
```

普通路径的加权求和也会用融合乘加。目标构建先算双精度几何项，再用 `fmadd.d` 加入角度项。上面的向量代码先算单精度角度项，再融合几何项。即使两边都融合了，也要检查最终计数和具体下标。[固定阈值用例](../../../../../topic/sample_consensus/normal-plane/count-within-distance/doc/test-command.md#固定阈值下的内点数) · [下标 106 的计算](../select-within-distance/tutorial.md#为什么要把阈值固定下来)

## 累加掩码并处理尾段

例如要统计 9 个点，SSE4.1 计算两组 4 点，AVX2 计算一组 8 点，两者都把最后 1 点交给普通计数。最后一点随普通求角执行归一化。RVV 则按剩余点数设置 `vl`，末批继续用同一套向量公式。[尾段分流与输入约定](../select-within-distance/deferred/input-domain-recheck.md#计数主循环与尾段)

`vmflt` 比较每项的残差与 `float_threshold`，产生掩码 `within`。`vcpop.m` 将掩码中的 1 计入 `count`。两项示例使 `i` 增加 2，`count` 增加 1。即使同一段全是外点，也要推进 `i`。[^rvv-count]<sup>,</sup>[^rvv]。

```cpp
const auto within = __riscv_vmflt_vf_f32m2_b16(abs_distance, float_threshold, vl);
count += __riscv_vcpop_m_b16(within, vl);
i += vl;
```

Jupiter 的向量寄存器为 256 位，`e32m2` 每段最多处理 16 个 `float` 或同宽索引。`IndexedXYZTail` 和 `IndexedXYZITail` 分别用两种点型核对 0、1、15、16、17、33 项。33 项用例的三个内点来自两次访问同一合格索引和末项的另一次命中。只漏掉末项便会少计 1。[^tail]。[单项复跑](../../../../../topic/sample_consensus/normal-plane/count-within-distance/doc/test-command.md#实际点型索引和尾段)

## 无效法线和临界比较

- **NaN 法线的阈值判定。** `NonFiniteNormals` 将点放在 `z=0` 平面的原点，取法线 `(NaN,0,1)`、曲率 `0`、权重 `0.5` 和阈值 `0.1`。若用 `vfmin(abs_dot, 1)` 直接截断，NaN 点积会变为 1，锐角与点距都为零，该点就会计入。公共助手 `getAcuteAngle3DRVV_f32m2()` 保留该 NaN，混合残差也为 NaN，`vmflt` 写出 0。普通计数的 `distance < threshold` 同样为假。用例在两条路径上都断言这项计 0[^acute]<sup>,</sup>[^nonfinite]。
- **临界项沿用同一个比较。** 阈值从 `double` 窄化为 `float`、点距融合乘加的舍入顺序、点积及反余弦近似，均可能改变阈值附近的结果。用例把阈值设在两种结果之间，分别观察多计与漏计。[计数结果](report.md#临界点与总计数) · [差异来源与后续研究](../select-within-distance/deferred/threshold-recheck.md#差异从哪里产生)

## 测量一次公开计数

完整任务的计时包含公开函数的分流、按索引取数、残差计算、掩码计数，以及基准累加返回值。两组输入选同一批奇数索引，分别按乱序和递增顺序访问。末项 NaN 任务只修改乱序输入最后一条选中法线的一个分量，在奇数规模时少计一个内点。[^fixture]。[命令与计时边界](../../../../../topic/sample_consensus/normal-plane/count-within-distance/doc/run-command.md)

## 给定角度后的计数

诊断任务在计时前准备好锐角数组。两侧按同样的索引读取预存角度，接着求点距、加权并计数。性能差衡量这一输入下显式向量化带来的收益，角度数组读取也包含在计时内。[^precomputed]。[对照结果](report.md#给定角度后的计数)

## 参考资料

[^ransac]: [PCL RANSAC 的评分与最后选点调用](https://pointclouds.org/documentation/ransac_8hpp_source.html)
[^ordinary]: [PCL 普通法线平面计数](https://pointclouds.org/documentation/sac__model__normal__plane_8hpp_source.html)
[^model]: [PCL 法线平面系数约定](https://pointclouds.org/documentation/classpcl_1_1_sample_consensus_model_normal_plane.html#details) · [PCL 单位点法线约定](https://pointclouds.org/documentation/classpcl_1_1_feature_from_normals.html)
[^rvv-count]: [法线平面计数内核与基类点距入口](../../../../../topic/sample_consensus/normal-plane/count-within-distance/patch/README.md#计数内核与基类点距)
[^build]: [主题构建、配置及分流](../../../../mirror/topic/sample_consensus/normal-plane/count-within-distance/Makefile.md)
[^acute]: [公共锐角处理非有限点积的源码与算例](../../../common/rvv-math/acos/tutorial.md#保留非有限点积)
[^unit]: [单位方向与非单位点法线用例](../../../../../topic/sample_consensus/normal-plane/count-within-distance/test/src/case/test_normalization.cpp)
[^tail]: [点型、重复索引和尾段用例](../../../../../topic/sample_consensus/normal-plane/count-within-distance/test/src/case/test_indexed_tail.cpp)
[^nonfinite]: [非有限输入、混合法线与参数边界用例](../../../../../topic/sample_consensus/normal-plane/count-within-distance/test/src/case/test_nonfinite.cpp)
[^rvv]: [RISC-V 向量规范中的浮点比较和掩码计数](https://docs.riscv.org/reference/isa/v20240411/unpriv/v-st-ext.html)
[^fixture]: [性能输入构造与输出检查](../../../../../topic/sample_consensus/normal-plane/count-within-distance/perf/include/bench_normal_plane.hpp)
[^precomputed]: [预存锐角的性能驱动与计时入口](../../../../../topic/sample_consensus/normal-plane/count-within-distance/perf/src/bench_precomputed_angle.cpp)
