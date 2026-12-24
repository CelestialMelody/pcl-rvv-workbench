# 球模型内点计数源码教程

PCL 的 `SampleConsensusModelSphere::countWithinDistance()` 接收球心、半径与阈值，在模型已有的点云和索引上返回内点数。RANSAC（随机抽样一致性）拟合出候选球后调用它。下面用同一个专项用例跟踪前四个索引 `0、2、4、6`[^api]<sup>,</sup>[^index-test]。

## 一次公开调用

工作台测试 `SphereCount.IndexedSubsetAndTail` 中的 `check_indexed_subset<pcl::PointXYZ>()` 准备 67 条记录，只挑偶数点号。先看用例实际传入的四个系数和阈值[^index-test]。

```cpp
const Eigen::Vector4f coefficients(1, -2, 0.5f, 2);
pcl::SampleConsensusModelSphere<PointT> model(cloud, ordered);
EXPECT_EQ(17u, model.countWithinDistance(coefficients, 0.25));
```

这里的 17 从何而来？用例先让所有点落在球面上，再把 33 个偶数位置改成四种循环出现的偏移。前四个点号分别对应内界、外界、离球心太近和离球心太远的点。奇数位置虽也是内点，却没有进入索引。按整云读取会误计它们。

```cpp
const Eigen::Vector3f offsets[] = {{1.75f, 0, 0}, {0, 2.25f, 0}, {0, 0, 1.5f}, {0, 0, 2.5f}};
// 未被索引选中的奇数位置全是内点，可识别错误的连续读取。
for (auto& point : *cloud)
  point.getVector3fMap() = center + Eigen::Vector3f(2, 0, 0);

pcl::Indices ordered, permuted;
for (pcl::index_t i = 0; i < chosen_points; ++i) {
  (*cloud)[2 * i].getVector3fMap() = center + offsets[i % 4];
  ordered.push_back(2 * i);
  permuted.push_back(2 * ((5 * i) % chosen_points));
}
```

下文未特别注明的 PCL 代码均在 `sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp`。公开入口先调用 `isModelValid`。同一个球面点在半径限制不满足时返回 0，见 `InvalidModel`。通过检查后按以下顺序选择编译分支[^tests]。

```cpp
#if defined (__AVX__) && defined (__AVX2__)
  return countWithinDistanceAVX (model_coefficients, threshold);
#elif defined (__SSE__) && defined (__SSE2__) && defined (__SSE4_1__)
  return countWithinDistanceSSE (model_coefficients, threshold);
#elif defined (__RVV10__)
```

本次目标为 RISC-V。测试与性能程序都用 `PCL_NO_PRECOMPILE` 让调用方实例化模板，普通模式取消 `__RVV10__` 后进入最后的 `#else`，向量模式定义它。下文的 SSE 和 AVX2 只用于解释另一种批处理方式。

## 普通路径

这里的 `SACMODEL_SPHERE` 只读取点坐标，不读取点法线，也不调用角度函数。点到球心的长度用于判断球壳，不能先把坐标差单位化。

另一个模型 `SACMODEL_NORMAL_SPHERE` 还要比较点法线与径向量的夹角，见[法线球的判定例子](../../../common/rvv-math/acos/deferred/non-unit-directions.md#法线球的判定例子)。

构造模型时可以给出有效的点下标。整云模式生成连续索引。公开入口先验证模型系数和用户设置的限制，然后选择对应架构的实现。普通计数通过 `(*indices_)[i]` 取得点下标，再从 `input_` 读对应的坐标。索引向量中出现两次的下标会参与两次判定[^api]。

对球心 $c$、半径 $r$、非负阈值 $t$，先求点 $p$ 的平方距离 $d^2=\lVert p-c\rVert^2$。计算内界 $L$ 时，若 $r\le t$ 则取零，其余情况为 $(r-t)^2$。外界 $U=(r+t)^2$。这让循环可以用平方距离比较。普通路径用双精度求界限，再将两个界限转为 `float`。在闭区间 $[L,U]$ 内时计数加一[^api]。

在 `countWithinDistanceStandard` 中，半径来自第四个浮点系数，与 `double threshold` 运算时提升到双精度。先算两个半径的平方，再把结果存到单精度变量。

```cpp
const float sqr_inner_radius = (model_coefficients[3] <= threshold ? 0.0f : (model_coefficients[3] - threshold) * (model_coefficients[3] - threshold));
const float sqr_outer_radius = (model_coefficients[3] + threshold) * (model_coefficients[3] + threshold);
const Eigen::Vector3f center (model_coefficients[0], model_coefficients[1], model_coefficients[2]);
```

循环每次读取一个点，`squaredNorm()` 求三项平方和。此前的内点总数对当前判断没有影响，因此可并行算每项的 0 或 1，只在最后合并。

```cpp
const float sqr_dist = ((*input_)[(*indices_)[i]].getVector3fMap () - center).squaredNorm ();
if ((sqr_dist <= sqr_outer_radius) && (sqr_dist >= sqr_inner_radius))
  nr_p++;
```

用例取球心 `(1, -2, 0.5)`、半径 2 和阈值 0.25。球壳平方界限为 `[3.0625, 5.0625]`。例如索引 2 读到 `(1, 0.25, 0.5)`，减球心得 `(0, 2.25, 0)`，平方距离恰好等于外界[^index-test]。

| 索引 | 点减球心后的坐标 | 平方距离 | 普通计数 |
| ---: | --- | ---: | ---: |
| 0 | `(1.75, 0, 0)` | 3.0625 | 1 |
| 2 | `(0, 2.25, 0)` | 5.0625 | 1 |
| 4 | `(0, 0, 1.5)` | 2.25 | 0 |
| 6 | `(0, 0, 2.5)` | 6.25 | 0 |

## 已有 SSE 计数

PCL 在启用 SSE4.1 的相应 x86 构建中可以调用 `countWithinDistanceSSE()`。其 `sqr_dist4()` 通过 `AT(i)` 等四次索引访问收集每个坐标，用 `_mm_set_ps` 分别组装 x、y、z。随后分别减球心、乘方并相加，得到四个平方距离。进入循环前，内外界已经广播到各通道[^api]。

宏 `AT(POS)` 展开为 `((*input_)[(*indices_)[(POS)]])`。下面摘自 `sqr_dist4`。

```cpp
const __m128 tmp1 = _mm_sub_ps (_mm_set_ps (AT(i  ).x, AT(i+1).x, AT(i+2).x, AT(i+3).x), a_vec);
const __m128 tmp2 = _mm_sub_ps (_mm_set_ps (AT(i  ).y, AT(i+1).y, AT(i+2).y, AT(i+3).y), b_vec);
const __m128 tmp3 = _mm_sub_ps (_mm_set_ps (AT(i  ).z, AT(i+1).z, AT(i+2).z, AT(i+3).z), c_vec);
return _mm_add_ps (_mm_add_ps (_mm_mul_ps (tmp1, tmp1), _mm_mul_ps (tmp2, tmp2)), _mm_mul_ps(tmp3, tmp3));
```

按输入顺序，x 坐标是 2.75、1、1、1。注意 `_mm_set_ps` 把第一个实参放在高位，按低位到高位读出的是点号 6、4、2、0。减去广播的球心 x 分量后得到 0、0、0、1.75。三列反序一致，平方距离从低位到高位为 6.25、2.25、5.0625、3.0625。

```cpp
const __m128 mask = _mm_and_ps (_mm_cmplt_ps (sqr_inner_radius, sqr_dist), _mm_cmplt_ps (sqr_dist, sqr_outer_radius)); // The mask contains 1 bits if the corresponding points are inliers, else 0 bits
res = _mm_add_epi32 (res, _mm_and_si128 (_mm_set1_epi32 (1), _mm_castps_si128 (mask))); // The latter part creates a vector with ones (as 32bit integers) where the points are inliers
```

这里检查严格的 `L < d²` 和 `d² < U`。等号点被排除，两掩码交集为四个零。掩码与整数 1 按位相与后，命中的位置才会给对应的整数累加器加一。退出向量循环后将四个通道的累计值相加，再从当前位置 i 开始按普通路径计数。

SSE 以 4 项为一批，将剩余至多 3 项交给 `countWithinDistanceStandard(coefficients, threshold, i)`。33 项的有序索引中，最后的索引 64 恰好在内界，普通尾部返回 1。AVX2 优先于 SSE，使用 8 项批次和严格有序比较 `_CMP_LT_OQ`，再用普通路径处理剩余至多 7 项。用同一组 33 个有序索引在 x86 主机复核，普通、SSE 和 AVX2 分别返回 17、1 和 1[^api]<sup>,</sup>[^report]。

## 当前 RVV 的入口检查

打开头文件 `pcl/sample_consensus/impl/sac_model_sphere.hpp`，从 `countWithinDistance()` 的 `__RVV10__` 分支看起。这里先检查能否用 RISC-V 向量扩展（RVV）按索引读取坐标。编译期要求每个索引为 32 位，且 `XYZFields<PointT>::alignedF32` 确认 XYZ 是已注册的单个 `float`、点是标准布局、记录和字段偏移满足对齐。向量计数是成员模板，仅在该分支成立时实例化。显式实例化整个球模型类时，无法向量读取的点型也能使用普通路径[^patch]。

```cpp
if constexpr (sizeof(pcl::index_t) == sizeof(std::uint32_t) &&
              pcl::rvv::XYZFields<PointT>::alignedF32)
{
  // Use the cloud size to bound the byte offsets of all valid indices.
  if (pcl::rvv::offsetsFitU32<PointT>(input_->size ()))
    return countWithinDistanceRVV<pcl::rvv::XYZFields<PointT>> (model_coefficients, threshold);
}
return countWithinDistanceStandard (model_coefficients, threshold);
```

这个调用的最大有效点号是 66，实际只用到 64。检查的实参为原云的 67 条记录，即使换成仅含一个点号的列表也不能用 1 来判断地址是否越界。`common/include/pcl/rvv_point_traits.h` 中的上限来自

```cpp
return cloud_size <= std::numeric_limits<std::uint32_t>::max() / sizeof(PointT);
```

取数助手把 `index * sizeof(PointT)` 存进 32 位无符号向量。16 字节的 `PointXYZ` 若访问索引 268,435,456，乘积正好是 $2^{32}$ 字节，窄化后会读到第 0 点。入口对照公共助手给出的保守上限 $\lfloor(2^{32}-1)/\mathrm{sizeof}(\mathrm{PointT})\rfloor$ 判定整个点云。对于合法索引，最大下标小于点数，一次入口检查即可覆盖全部索引。超出规模或布局条件时，下方普通计数入口继续按原索引取数[^patch]<sup>,</sup>[^report]。

例如用 65 条各占 64 MiB 的宽记录，令点 0 在球心、点 64 在单位球面，只传点号 64。偏移为 4 GiB，若回绕到 0 会漏计。整云检查使公开入口走普通循环，零阈值计数为 1。未对齐点型则在编译期排除向量分支，`RegisteredUnalignedPointFallsBack` 用偏移为 1 的 x 字段和两个点验证只命中一个[^tests]。

### 自定义点型的两种取值方式

普通计数使用 `getVector3fMap()` 返回的坐标，向量计数用 `XYZFields` 给出的注册字段偏移取数。自定义点型即使分开存储两套坐标，也应让它们表示同一个点。若球心在原点、半径为 1、阈值为 0.01，映射返回 `(1, 0, 0)` 而注册字段保存 `(2, 0, 0)`，前者落在球壳上，后者在球壳外。对 17 个这样的点，两条路径会分别计入 17 个和 0 个。偏移和对齐检查无法判断映射函数返回的值，保持两种读法一致是点型作者的责任。[自定义点型的约定](../../../../../.agents/skills/pcl-workbench-implementation/references/point-access.md#从普通实现确定取值)

## 从索引到掩码计数

`common/include/pcl/impl/point_types.hpp` 中的 `PointXYZ` 继承 `_PointXYZ`。成员定义经 `PCL_ADD_POINT4D` 引入下列联合体片段，四个 float 与坐标字段共用存储。

```cpp
#define PCL_ADD_UNION_POINT4D \
  union EIGEN_ALIGN16 { \
    float data[4]; \
    struct { \
      float x; \
      float y; \
      float z; \
```

本构建的记录按 16 字节对齐，XYZ 起点为 0、4、8 字节，第四个槽不参与计数。先把索引数组和点记录的相对地址分开看。下图按位置示意，索引与点记录各有自己的基址。

```text
通道（首批前四项）      0      1      2      3
索引数组字节位置        0      4      8     12
读取的点号 v_idx        0      2      4      6
点记录偏移 v_off        0     32     64     96
x 字节位置              0     32     64     96
y 字节位置              4     36     68    100
z 字节位置              8     40     72    104
```

`countWithinDistanceRVV` 先准备同一对闭区间界限，再以记录数组起点和索引数组起点为两个基址。

```cpp
// Compute both bounds in double before rounding to float, as in the scalar loop.
const float sqr_inner_radius = r <= threshold
                                  ? 0.0f
                                  : static_cast<float>((r - threshold) * (r - threshold));
const double outer_radius = r + threshold;
const float sqr_outer_radius = static_cast<float>(outer_radius * outer_radius);

// Base pointers for AoS data gathering
const uint8_t* const points_base = reinterpret_cast<const uint8_t*>(input_->points.data());
const pcl::index_t* const indices_ptr = indices_->data();
```

第一次调用 `vsetvl` 的请求是 33。本次 m2 返回 16，`vle32` 从连续的 16 个索引槽读取点号。循环里有一个地址换算助手，其乘法见 `common/include/pcl/rvv_point_traits.h`。

```cpp
return __riscv_vmul_vx_u32m2(ids, sizeof(PointT), vl);
```

循环用 `total_n - i` 决定本批活跃长度 `vl`，再将本批索引转换成字节偏移。以下取当前用例的前四个活跃位置。256 位向量长度、32 位元素、两倍寄存器组的完整一批可以含 16 项[^patch]。

```cpp
for (; i < total_n; )
{
  // Dynamically set vector length
  const std::size_t vl = __riscv_vsetvl_e32m2(total_n - i);

  // Load indices and compute byte offsets: offset = index * sizeof(PointT)
  const vuint32m2_t v_idx = __riscv_vle32_v_u32m2(reinterpret_cast<const uint32_t*>(indices_ptr + i), vl);
  const vuint32m2_t v_off = pcl::rvv::byte_offsets_u32m2<PointT>(v_idx, vl);
```

`v_idx` 的开头是 `0、2、4、6`。每个 `PointXYZ` 占 16 字节，`v_off` 对应 `0、32、64、96` 字节。第 2 号点的 x、y、z 在字节 32、36、40。虽然点号有跳跃，同一个点的三个坐标却紧挨着。这里可以按索引定位到 x，再一次读出这个点的三个分量。[取点方式](../../../common/rvv-point-kernel/tutorial.md#按地址关系选指令)

```cpp
pcl::rvv_load::indexed_load3_f32m2<
    PointT, Layout::offsets[0], Layout::offsets[1], Layout::offsets[2]>(
    points_base, v_off, vl, v_px, v_py, v_pz);
```

[公共加载助手](../../../common/rvv-point-kernel/tutorial.md#索引加载的字节偏移)用 `if constexpr` 检查相邻坐标的偏移差。相差一个 `float` 时，`indexed_load3_seg_f32m2` 从第一个 x 所在的位置出发，加上每个通道的字节偏移，用 `vluxseg3ei32.v` 取得三列坐标。若字段之间有空隙，`indexed_load3_fields_f32m2` 分别从 x、y、z 的位置出发，三次读取共用同一批偏移。两种读法都保留重复的点号[^distance]。

在 `common/include/pcl/impl/rvv_point_load.hpp` 中，`indexed_load3_f32m2` 按编译期偏移决定调用哪一支。

```cpp
if constexpr (pcl::rvv::detail::consecutive(
                  std::array{kXOff, kYOff, kZOff})) {
  const auto* seg_base = reinterpret_cast<const float*>(base_u8 + kXOff);
  indexed_load3_seg_f32m2(seg_base, v_off_bytes, vl, vx, vy, vz);
}
else {
  indexed_load3_fields_f32m2<T, kXOff, kYOff, kZOff>(
      base_u8, v_off_bytes, vl, vx, vy, vz);
}
```

相邻分支的 `indexed_load3_seg_f32m2` 取回三列。`vget` 选取的是整列，比如第 1 列是所有通道的 y。

```cpp
const vfloat32m2x3_t v_xyz =
    __riscv_vluxseg3ei32_v_f32m2x3(indexed_seg_base, v_off_bytes, vl);
vx = __riscv_vget_v_f32m2x3_f32m2(v_xyz, 0);
vy = __riscv_vget_v_f32m2x3_f32m2(v_xyz, 1);
vz = __riscv_vget_v_f32m2x3_f32m2(v_xyz, 2);
```

把四个点的坐标放进下表，按列减去球心。第 1 号通道读的是点号 2，列 y 的值来自字节 36。

|向量|通道 0|通道 1|通道 2|通道 3|
|---|---:|---:|---:|---:|
|v_px|2.75|1|1|1|
|v_py|−2|0.25|−2|−2|
|v_pz|0.5|0.5|2|3|
|dx|1.75|0|0|0|
|dy|0|2.25|0|0|
|dz|0|0|1.5|2.5|

`vfmv` 将同一球心分量复制到每个活跃通道。下面的 x 列减法用通道对通道的 `vfsub`，所以 dx 的第 0 项是 2.75 − 1。

```cpp
const vfloat32m2_t v_xc = __riscv_vfmv_v_f_f32m2(xc, vl);
const vfloat32m2_t v_yc = __riscv_vfmv_v_f_f32m2(yc, vl);
const vfloat32m2_t v_zc = __riscv_vfmv_v_f_f32m2(zc, vl);

// Compute Squared 3D Distances
const vfloat32m2_t v_sqr_dist = sqr_distRVV_f32m2(v_px, v_py, v_pz, v_xc, v_yc, v_zc, vl);
```

进入 `sqr_distRVV_f32m2` 后，a、b、c 三列分别对应球心的 x、y、z。

```cpp
const vfloat32m2_t dx = __riscv_vfsub_vv_f32m2(x_vec, a_vec, vl);
const vfloat32m2_t dy = __riscv_vfsub_vv_f32m2(y_vec, b_vec, vl);
const vfloat32m2_t dz = __riscv_vfsub_vv_f32m2(z_vec, c_vec, vl);
```

[布局用例](../../../../../topic/sample_consensus/sphere/count-within-distance/test/src/case/test_registered_offsets.cpp)给每个点加了一个值为 100 的前置字段。这时 x 偏移为 4，直接从记录起点读取会把 100 当成 x。另一种布局还在坐标之间放入 100，若从 x 连着读，第二个数就会读成 100。测试取球心 `(1, 2, 3)`、半径 2、阈值 0.25，索引 `[3, 0, 2, 1, 3]` 中只有 0 对应球心。两种布局都应计入其余四项[^tests]。

在 `sqr_distRVV_f32m2()` 中，三列坐标分别减去球心分量，得到 `dx`、`dy`、`dz`。当前构建的普通路径先算 $dz^2$，再依次融入 $dy^2$ 和 $dx^2$。向量助手对所有点复用同样的顺序。融合乘加将乘积与累加值相加后舍入一次[^distance]。

```cpp
const vfloat32m2_t z_squared = __riscv_vfmul_vv_f32m2 (dz, dz, vl);
const vfloat32m2_t yz_squared = __riscv_vfmacc_vv_f32m2 (z_squared, dy, dy, vl);
return __riscv_vfmacc_vv_f32m2 (yz_squared, dx, dx, vl);
```

对前四个索引，`z_squared` 得到 `0、0、2.25、6.25`，加入 y 的平方后得到 `0、5.0625、2.25、6.25`，最后加入 x 的平方，得到 `3.0625、5.0625、2.25、6.25`。这个用例的每个点只有一个非零差值，下面的[球壳边界](#球壳边界)再用三个非零分量检验舍入顺序。

`vmfge` 判定平方距离大于等于内界，前四项为 `1、1、0、1`。`vmfle` 判定小于等于外界，得到 `1、1、1、0`。`vmand` 取交集后为 `1、1、0、0`，其中两位置位。`vcpop` 把整批的置位数加进总数，`i += vl` 进入下一批。最后不足一整批的索引由同一循环按较短的活跃长度处理[^patch]。

```cpp
  const vbool16_t mask_inner = __riscv_vmfge_vf_f32m2_b16(v_sqr_dist, sqr_inner_radius, vl);
  const vbool16_t mask_outer = __riscv_vmfle_vf_f32m2_b16(v_sqr_dist, sqr_outer_radius, vl);
  const vbool16_t inliers_mask = __riscv_vmand_mm_b16(mask_inner, mask_outer, vl);

  // Count the set bits in the mask (Population Count).
  nr_p += __riscv_vcpop_m_b16(inliers_mask, vl);

  // Advance the loop index by the number of processed elements (vl).
  i += vl;
}
```

在 33 项有序输入里，m2 前两批各有 16 个位置，每批包含四组 `1100`。两次 `vcpop` 各返回 8，i 从 0 到 16 再到 32。第三批请求 1，只读取点号 64，记录起点为 1,024 字节，命中内界。此时总数从 16 变为 17，i 变为 33，循环结束。

回到 `IndexedSubsetAndTail`，33 个有序索引有八组完整的四种点，末尾索引 64 重现内界点，所以计数为 $8\times 2+1=17$。乱序索引只是排列了同一组下标，也得到 17。再次附加索引 0 时，其内界点多判定一次，结果为 18。`PointXYZI` 用同样的断言检查不同记录步长[^index-test]。

## 同一读法下的寄存器分组

以 17 个 PointXYZ 点号为例。向量寄存器宽度 VLEN 为 256 位时，每个寄存器容纳八个 32 位数。LMUL 指一组数据占用的向量寄存器倍数。默认 m2 每批最多处理 16 项，m1 最多处理 8 项。在本次模拟器上，两者实际批长分别为 16、1 和 8、8、1。循环将 `vsetvl` 返回的实际长度加到索引位置上，因此末批只访问有效点号。

|分组|点号和字节偏移|坐标和平方距离|比较掩码|三个坐标占用的数据寄存器|
|---|---|---|---|---:|
|m2|u32m2|f32m2|b16|6|
|m1|u32m1|f32m1|b32|3|

同一组 33 项改用 m1 时，`vsetvl_e32m1` 在这里依次返回 8、8、8、8、1，计数为 4 + 4 + 4 + 4 + 1。再看专项用例如何让单个尾项决定结果。

```cpp
for (int n : {7, 8, 9, 15, 16, 17}) {
  pcl::Indices tail(n, 4);
  tail.back() = 0;
  model.setIndices(tail);
  EXPECT_EQ(1u, model.countWithinDistance(coefficients, 0.25)) << n;
}
```

前 n − 1 项都指向点号 4，平方距离为 2.25。最后一项换成点号 0，平方距离为 3.0625。因此 17 项时两个分组在最后一批之前都应为零，最后一批必须恰好返回 1。

例如点号 5 对应字节偏移 80。两种实现都从该记录的 x 开始用 `vluxseg3ei32.v` 读取相邻 XYZ，保持 z、y、x 的平方项次序。原来的 m1 跨步助手不能表达任意点号次序。[m1 增量](../../../../../topic/sample_consensus/sphere/count-within-distance/patch/v5/m1/group.patch)补齐索引助手和偏移换算，间隔布局依旧分字段读取。换分组还要同步距离函数、掩码和置位计数，Eigen 的默认分组保持不变。

[向量扩展规范的分段访存约束](https://docs.riscv.org/reference/isa/unpriv/v-st-ext)要求每字段有效分组 EMUL 乘字段数不超过 8。这里数据、索引和元素宽度都是 32 位，EMUL 等于 LMUL。m4、m8 各需 12、24 个数据寄存器，无法用于这条三字段指令。mf2 合法但满批只有 4 项，本轮只比较两个整数分组。小分组节省寄存器，也会增加批次。收益需要看[完整调用的对照](report.md#固定分段读取的分组对照)。

## 球壳边界

`DoubleThresholdBounds` 的半径 2、轴向点距 0.5 给出 $d^2=0.25$。阈值 `1.5 - 0x1.4p-25` 在提前转成 `float` 时舍入到 1.5，内界就成了 0.25。双精度完成减法和平方再转换得到 `0x1.000002p-2`，点在内界以内，计数为零。半径 0.5、点距 2 的用例以同样方式检验外界[^tests]<sup>,</sup>[^report]。

### 同一个点为何会多计一次

`SquaredDistanceOrder` 在原点为球心的单位球上取零阈值，平方内界和外界都为 1。点 `(1, 2^-12, 2^-12)` 的三个平方项分别是 $1$、$2^{-24}$ 和 $2^{-24}$，每个乘积都能用单精度精确表示。1 之后的下一个单精度数是 $1+2^{-23}$。在默认的就近舍入、遇中点取偶数的模式下，$1+2^{-24}$ 恰好在两者中间，舍入到 1[^zero-order]。

| 累加次序 | 首项 | 第二项加入后 | 第三项加入后 | 与外界 1 比较 |
| --- | ---: | ---: | ---: | --- |
| 早期向量路径 x、y、z | $1$ | $1$ | $1$ | 等于外界，计入 |
| 当前普通和向量路径 z、y、x | $2^{-24}$ | $2^{-23}$ | $1+2^{-23}$ | 超出外界，排除 |

在这个例子上，固定顺序后，融合乘加与分开乘加得到相同的平方距离。改为先合并 y 和 z 的平方后，两个小项的贡献都保留下来。普通和当前 RVV 都按闭区间判断，计数均为 0[^distance]。

`PositiveThresholdSquaredDistanceOrder` 保持同一个点，取半径 0.75 和阈值 0.25。内界降为 0.25，外界仍为 1，普通和当前 RVV 均排除这个点。再把阈值增至 $0.25+2^{-24}$，外界平方转成单精度后为 $1+2^{-23}$，此时等号成立，两侧都返回 1[^positive-order]。

## 性能程序

常规计时驱动使用球心 (1, −2, 0.5)、半径 1.35f 和双精度阈值 0.18。点号每四项交换前两项。构造模型时准备相邻换位点号与双精度径向参考。`sphere_count_call` 显式调用模型的公开方法，防止把整个重复调用优化掉。下段来自 `measure`，每次更新一个返回值，结束后检查最后一次结果[^driver]。

```cpp
const auto elapsed = timer.elapsed_ns(iterations, [&] { count = input.call(); });
input.require_count(count);
```

分组对照则预分配每次返回值的空间，在计时后逐个核验。三种程序采用相同的保存操作。首轮从点号文件读取，新驱动按相同规则生成点号，用模型最终持有的索引摘要核对顺序。两种准备都在计时外，点号换算字节偏移仍在公开入口内[^study]。

```cpp
std::vector<std::size_t> results(iterations);
std::size_t i = 0;
elapsed = timer.elapsed_ns(iterations, [&] { results[i++] = input.call(); });
for (auto count : results)
  input.require_count(count);
```

两批计时范围不同，分别在同一批内做配对。[检查性能程序和反汇编](../../../../../topic/sample_consensus/sphere/count-within-distance/doc/run-command.md#核对构建来源)时，普通侧按编译器生成的实际顺序核对乘法和融合乘加，向量侧同时核对加载指令、分组和掩码计数。

## 参考资料

[^api]: [PCL 球模型公开接口及源码入口](https://pointclouds.org/documentation/classpcl_1_1_sample_consensus_model_sphere.html)
[^index-test]: [索引子集与尾批用例](../../../../../topic/sample_consensus/sphere/count-within-distance/test/src/case/test_indexed_subset.cpp)
[^patch]: [入口检查与向量计数补丁](../../../../../topic/sample_consensus/sphere/count-within-distance/patch/README.md)
[^distance]: [平方距离助手与计数循环](../../../../../topic/sample_consensus/sphere/count-within-distance/patch/v5/sac_model_sphere.hpp.patch)
[^zero-order]: [零阈值的平方距离用例](../../../../../topic/sample_consensus/sphere/count-within-distance/test/src/case/test_squared_distance_order.cpp)
[^positive-order]: [正阈值与相邻外界用例](../../../../../topic/sample_consensus/sphere/count-within-distance/test/src/case/test_positive_threshold_order.cpp)
[^tests]: [单项验证与边界用例](../../../../../topic/sample_consensus/sphere/count-within-distance/doc/test-command.md)
[^driver]: [公开计数驱动](../../../../../topic/sample_consensus/sphere/count-within-distance/perf/src/bench_sphere_count.cpp)
[^study]: [分组对照的检查与计时](../../../../../topic/sample_consensus/sphere/count-within-distance/perf/include/lmul.hpp)
[^report]: [正确性与板卡结果](report.md)
