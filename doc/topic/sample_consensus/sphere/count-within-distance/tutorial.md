# 球模型内点计数源码教程

PCL 的 `SampleConsensusModelSphere::countWithinDistance()` 接收球心、半径与阈值，在模型已有的点云和索引上返回内点数。RANSAC（随机抽样一致性）拟合出候选球后调用它。下面用同一个专项用例跟踪前四个索引 `0、2、4、6`。[^api]<sup>,</sup>[^index-test]

## 普通路径

这里的 `SACMODEL_SPHERE` 只读取点坐标，不读取点法线，也不调用角度函数。点到球心的长度用于判断球壳，不能先把坐标差单位化。

另一个模型 `SACMODEL_NORMAL_SPHERE` 还要比较点法线与径向量的夹角，见[法线球的判定例子](../../../common/rvv-math/acos/deferred/non-unit-directions.md#法线球的判定例子)。

构造模型时可以给出有效的点下标。整云模式生成连续索引。公开入口先验证模型系数和用户设置的限制，然后选择对应架构的实现。普通计数通过 `(*indices_)[i]` 取得点下标，再从 `input_` 读对应的坐标。索引向量中出现两次的下标会参与两次判定。[^api]

对球心 $c$、半径 $r$、非负阈值 $t$，先求点 $p$ 的平方距离 $d^2=\lVert p-c\rVert^2$。计算内界 $L$ 时，若 $r\le t$ 则取零，其余情况为 $(r-t)^2$。外界 $U=(r+t)^2$。这让循环可以用平方距离比较。普通路径用双精度求界限，再将两个界限转为 `float`。在闭区间 $[L,U]$ 内时计数加一。[^api]

```cpp
const float sqr_dist = ((*input_)[(*indices_)[i]].getVector3fMap () - center).squaredNorm ();
if ((sqr_dist <= sqr_outer_radius) && (sqr_dist >= sqr_inner_radius))
  nr_p++;
```

用例取球心 `(1, -2, 0.5)`、半径 2 和阈值 0.25。球壳平方界限为 `[3.0625, 5.0625]`。例如索引 2 读到 `(1, 0.25, 0.5)`，减球心得 `(0, 2.25, 0)`，平方距离恰好等于外界。[^index-test]

| 索引 | 点减球心后的坐标 | 平方距离 | 普通计数 |
| ---: | --- | ---: | ---: |
| 0 | `(1.75, 0, 0)` | 3.0625 | 1 |
| 2 | `(0, 2.25, 0)` | 5.0625 | 1 |
| 4 | `(0, 0, 1.5)` | 2.25 | 0 |
| 6 | `(0, 0, 2.5)` | 6.25 | 0 |

## 已有 SSE 计数

PCL 在启用 SSE4.1 的相应 x86 构建中可以调用 `countWithinDistanceSSE()`。其 `sqr_dist4()` 通过 `AT(i)` 等四次索引访问收集每个坐标，用 `_mm_set_ps` 分别组装 x、y、z。随后分别减球心、乘方并相加，得到四个平方距离。进入循环前，内外界已经广播到各通道。[^api]

SSE 的两次 `_mm_cmplt_ps` 分别检查 `L < d²` 与 `d² < U`。前四个索引组成完整的一批。两个等号点因此落空，按输入索引排列的掩码为 `0、0、0、0`。向量掩码与整数 1 按位相与，每个通道累计命中数，出循环后相加得到完整批次的计数。[^api]

```cpp
const __m128 mask = _mm_and_ps (_mm_cmplt_ps (sqr_inner_radius, sqr_dist),
                                _mm_cmplt_ps (sqr_dist, sqr_outer_radius));
```

SSE 以 4 项为一批，将剩余至多 3 项交给 `countWithinDistanceStandard(coefficients, threshold, i)`。33 项的有序索引中，最后的索引 64 恰好在内界，普通尾部返回 1。AVX2 优先于 SSE，使用 8 项批次和严格有序比较 `_CMP_LT_OQ`，再用普通路径处理剩余至多 7 项。用同一组 33 个有序索引在 x86 主机复核，普通、SSE 和 AVX2 分别返回 17、1 和 1。[^api]<sup>,</sup>[^report]

## 当前 RVV 的入口检查

打开头文件 `pcl/sample_consensus/impl/sac_model_sphere.hpp`，从 `countWithinDistance()` 的 `__RVV10__` 分支看起。这里先检查能否用 RISC-V 向量扩展（RVV）按索引读取坐标。编译期要求每个索引为 32 位，且 `kRVVAlignedFloatFields` 确认 XYZ 是已注册的单个 `float`、点是标准布局、记录和字段偏移满足对齐。向量计数是成员模板，仅在该分支成立时实例化。显式实例化整个球模型类时，无法向量读取的点型也能使用普通路径。[^patch]

```cpp
if constexpr (sizeof(pcl::index_t) == sizeof(std::uint32_t) &&
              pcl::rvv::kRVVAlignedFloatFields<PointT, pcl::fields::x, pcl::fields::y, pcl::fields::z>)
{
  // Use the cloud size to bound the byte offsets of all valid indices.
  if (input_->size () <= pcl::rvv::rvvMaxU32ByteOffsetElements<PointT> ())
    return countWithinDistanceRVV<pcl::rvv::RVVXYZFloatFields<PointT>> (model_coefficients, threshold);
}
return countWithinDistanceStandard (model_coefficients, threshold);
```

取数助手把 `index * sizeof(PointT)` 存进 32 位无符号向量。16 字节的 `PointXYZ` 若访问索引 268,435,456，乘积正好是 $2^{32}$ 字节，窄化后会读到第 0 点。入口对照公共助手给出的保守上限 $\lfloor(2^{32}-1)/\mathrm{sizeof}(\mathrm{PointT})\rfloor$ 判定整个点云。对于合法索引，最大下标小于点数，一次入口检查即可覆盖全部索引。超出规模或布局条件时，下方普通计数入口继续按原索引取数。[^patch]<sup>,</sup>[^report]

### 自定义点型的两种取值方式

普通计数使用 `getVector3fMap()` 返回的坐标，向量计数用 `RVVXYZFloatFields` 给出的注册字段偏移取数。自定义点型即使分开存储两套坐标，也应让它们表示同一个点。若球心在原点、半径为 1、阈值为 0.01，映射返回 `(1, 0, 0)` 而注册字段保存 `(2, 0, 0)`，前者落在球壳上，后者在球壳外。对 17 个这样的点，两条路径会分别计入 17 个和 0 个。偏移和对齐检查无法判断映射函数返回的值，保持两种读法一致是点型作者的责任。[自定义点型的约定](../../../../workflow/point-access.md#自定义点型的约定)

## 从索引到掩码计数

向量实现进入循环前沿用双精度界限计算。循环用 `total_n - i` 决定本批活跃长度 `vl`，再将本批索引转换成字节偏移。以下取当前用例的前四个活跃位置。256 位向量长度、32 位元素、两倍寄存器组的完整一批可以含 16 项。[^patch]

```cpp
const std::size_t vl = __riscv_vsetvl_e32m2(total_n - i);
const vuint32m2_t v_idx = __riscv_vle32_v_u32m2(reinterpret_cast<const uint32_t*>(indices_ptr + i), vl);
const vuint32m2_t v_off = pcl::rvv_load::byte_offsets_u32m2<PointT>(v_idx, vl);
```

`v_idx` 的开头是 `0、2、4、6`。每个 `PointXYZ` 占 16 字节，`v_off` 对应 `0、32、64、96` 字节。第 2 号点的 x、y、z 在字节 32、36、40。虽然点号有跳跃，同一个点的三个坐标却紧挨着。这里可以按索引定位到 x，再一次读出这个点的三个分量。[取点方式](../../../common/rvv-point-kernel/tutorial.md#按地址关系选指令)

```cpp
pcl::rvv_load::indexed_load3_f32m2<
    PointT, Layout::kX, Layout::kY, Layout::kZ>(
    points_base, v_off, vl, v_px, v_py, v_pz);
```

[公共加载助手](../../../common/rvv-point-kernel/tutorial.md#索引加载的字节偏移)用 `if constexpr` 检查相邻坐标的偏移差。相差一个 `float` 时，`indexed_load3_seg_f32m2` 从第一个 x 所在的位置出发，加上每个通道的字节偏移，用 `vluxseg3ei32.v` 取得三列坐标。若字段之间有空隙，`indexed_load3_fields_f32m2` 分别从 x、y、z 的位置出发，三次读取共用同一批偏移。两种读法都保留重复的点号。[^distance]

[布局用例](../../../../../topic/sample_consensus/sphere/count-within-distance/test/src/case/test_registered_offsets.cpp)给每个点加了一个值为 100 的前置字段。这时 x 偏移为 4，直接从记录起点读取会把 100 当成 x。另一种布局还在坐标之间放入 100，若从 x 连着读，第二个数就会读成 100。测试取球心 `(1, 2, 3)`、半径 2、阈值 0.25，索引 `[3, 0, 2, 1, 3]` 中只有 0 对应球心。两种布局都应计入其余四项。[^tests]

在 `sqr_distRVV_f32m2()` 中，三列坐标分别减去球心分量，得到 `dx`、`dy`、`dz`。当前构建的普通路径先算 $dz^2$，再依次融入 $dy^2$ 和 $dx^2$。向量助手对所有点复用同样的顺序。融合乘加将乘积与累加值相加后舍入一次。[^distance]

```cpp
const vfloat32m2_t z_squared = __riscv_vfmul_vv_f32m2 (dz, dz, vl);
const vfloat32m2_t yz_squared = __riscv_vfmacc_vv_f32m2 (z_squared, dy, dy, vl);
return __riscv_vfmacc_vv_f32m2 (yz_squared, dx, dx, vl);
```

对前四个索引，`z_squared` 得到 `0、0、2.25、6.25`，加入 y 的平方后得到 `0、5.0625、2.25、6.25`，最后加入 x 的平方，得到 `3.0625、5.0625、2.25、6.25`。这个用例的每个点只有一个非零差值，下面的[球壳边界](#球壳边界)再用三个非零分量检验舍入顺序。

`vmfge` 判定平方距离大于等于内界，前四项为 `1、1、0、1`。`vmfle` 判定小于等于外界，得到 `1、1、1、0`。`vmand` 取交集后为 `1、1、0、0`，其中两位置位。`vcpop` 把整批的置位数加进总数，`i += vl` 进入下一批。最后不足一整批的索引由同一循环按较短的活跃长度处理。[^patch]

```cpp
const vbool16_t mask_inner = __riscv_vmfge_vf_f32m2_b16(v_sqr_dist, sqr_inner_radius, vl);
const vbool16_t mask_outer = __riscv_vmfle_vf_f32m2_b16(v_sqr_dist, sqr_outer_radius, vl);
const vbool16_t inliers_mask = __riscv_vmand_mm_b16(mask_inner, mask_outer, vl);
nr_p += __riscv_vcpop_m_b16(inliers_mask, vl);
```

回到 `IndexedSubsetAndTail`，33 个有序索引有八组完整的四种点，末尾索引 64 重现内界点，所以计数为 $8\times 2+1=17$。乱序索引只是排列了同一组下标，也得到 17。再次附加索引 0 时，其内界点多判定一次，结果为 18。`PointXYZI` 用同样的断言检查不同记录步长。[^index-test]

## 球壳边界

`DoubleThresholdBounds` 的半径 2、轴向点距 0.5 给出 $d^2=0.25$。阈值 `1.5 - 0x1.4p-25` 在提前转成 `float` 时舍入到 1.5，内界就成了 0.25。双精度完成减法和平方再转换得到 `0x1.000002p-2`，点在内界以内，计数为零。半径 0.5、点距 2 的用例以同样方式检验外界。[^tests]<sup>,</sup>[^report]

### 同一个点为何会多计一次

`SquaredDistanceOrder` 在原点为球心的单位球上取零阈值，平方内界和外界都为 1。点 `(1, 2^-12, 2^-12)` 的三个平方项分别是 $1$、$2^{-24}$ 和 $2^{-24}$，每个乘积都能用单精度精确表示。1 之后的下一个单精度数是 $1+2^{-23}$。在默认的就近舍入、遇中点取偶数的模式下，$1+2^{-24}$ 恰好在两者中间，舍入到 1。[^zero-order]

| 累加次序 | 首项 | 第二项加入后 | 第三项加入后 | 与外界 1 比较 |
| --- | ---: | ---: | ---: | --- |
| 早期向量路径 x、y、z | $1$ | $1$ | $1$ | 等于外界，计入 |
| 当前普通和向量路径 z、y、x | $2^{-24}$ | $2^{-23}$ | $1+2^{-23}$ | 超出外界，排除 |

在这个例子上，固定顺序后，融合乘加与分开乘加得到相同的平方距离。改为先合并 y 和 z 的平方后，两个小项的贡献都保留下来。普通和当前 RVV 都按闭区间判断，计数均为 0。[^distance]

`PositiveThresholdSquaredDistanceOrder` 保持同一个点，取半径 0.75 和阈值 0.25。内界降为 0.25，外界仍为 1，普通和当前 RVV 均排除这个点。再把阈值增至 $0.25+2^{-24}$，外界平方转成单精度后为 $1+2^{-23}$，此时等号成立，两侧都返回 1。[^positive-order]

## 性能程序

程序预先构造相邻换位的索引和 `PointXYZ` 点云。双精度径向距离给出参考内点数，计时只包住对已准备模型的公开计数调用。用 `perf-check` 检查返回值，用 `perf-asm` 从字段地址跟踪三个减法结果，再核对乘法和两次融合乘加的操作数。报告中的两份程序都用 `TOPIC_VERSION=pcl` 直接编译同一棵 PCL 源码。打开 `__RVV10__` 后，直接编译与重放补丁生成的程序都按索引分段读取 `PointXYZ`，再按 z、y、x 累加平方项，与逐字段读取的对照保持相同顺序。[^run]<sup>,</sup>[^report]

## 参考资料

[^api]: [PCL 球模型公开接口及源码入口](https://pointclouds.org/documentation/classpcl_1_1_sample_consensus_model_sphere.html)
[^index-test]: [索引子集与尾批用例](../../../../../topic/sample_consensus/sphere/count-within-distance/test/src/case/test_indexed_subset.cpp)
[^patch]: [入口检查与向量计数补丁](../../../../../topic/sample_consensus/sphere/count-within-distance/patch/README.md)
[^distance]: [平方距离助手与计数循环](../../../../../topic/sample_consensus/sphere/count-within-distance/patch/v5/sac_model_sphere.hpp.patch)
[^zero-order]: [零阈值的平方距离用例](../../../../../topic/sample_consensus/sphere/count-within-distance/test/src/case/test_squared_distance_order.cpp)
[^positive-order]: [正阈值与相邻外界用例](../../../../../topic/sample_consensus/sphere/count-within-distance/test/src/case/test_positive_threshold_order.cpp)
[^tests]: [单项验证与边界用例](../../../../../topic/sample_consensus/sphere/count-within-distance/doc/test-command.md)
[^run]: [构建与测量命令](../../../../../topic/sample_consensus/sphere/count-within-distance/doc/run-command.md)
[^report]: [正确性与板卡结果](report.md)
