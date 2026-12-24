# 圆模型如何在平方环带内统计命中次数

RANSAC 反复调用 countWithinDistance 给候选模型计票。它只需要一个总数，同一合法点号重复出现就重复计票。调用方位于 PCL 的 `sample_consensus/include/pcl/sample_consensus/impl/ransac.hpp`。下面看同一公开入口 `SampleConsensusModelCircle2D::countWithinDistance` 如何处理四个位置。

## 当前组合与历史测量

三个公开入口均负责共同检查和分发。计数沿用已有的 Standard、SSE、AVX 与 RVV 成员，距离和选点也分别拥有独立的 Standard 与 RVV 成员。

当前入口计数在 y 紧邻 x 时分段加载，否则逐字段读取。生产代码在编译期以 `Count` 和成员偏移决定读法。历史报告中的两种读法仅为独立选型对照。[报告](report.md)给出适用负载。

显式 RVV 路径统一先将 dy² 舍入为 float，再融合计算 dx×dx 与该值的和。Count 只选择坐标读法。断言开关不参与数值分流。普通 C++ 和回退循环保留原表达式，乘加收缩顺序仍可能随构建变化。

## 从访问位置到圆周

令 $i$ 为访问位置，$j=\mathrm{indices}[i]$ 为实际点号，圆心为 $(a,b)$，半径 $r\ge 0$，阈值 $t\ge 0$。只用 x 和 y 计算

$$
q_i=(x_j-a)^2+(y_j-b)^2,\qquad d_i=\left|\sqrt{q_i}-r\right|.
$$

在实数域，$d_i\le t$ 等价于 $\max(0,r-t)\le\sqrt{q_i}\le r+t$。两边都非负，平方保序。令

$$
L=\max(0,r-t)^2,\quad U=(r+t)^2,\quad h_i=\mathbf{1}\{L\le q_i\le U\}.
$$

若列表有 $N$ 项，返回 $\sum_{i=0}^{N-1} h_i$。这一步只依赖布尔值，无需开方。

## 用平移圆心区分点号与位置

`Circle.TranslatedCenter` 先建立四条记录。只访问其中三条，索引的第一项与最后一项都取点号 1[^case]。

```cpp
auto cloud=pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>();
cloud->resize(4);
(*cloud)[0]=pcl::PointXYZ(2,-.25f,7);
(*cloud)[1]=pcl::PointXYZ(.75f,-1,11);
(*cloud)[2]=pcl::PointXYZ(2,-3,3);
pcl::SampleConsensusModelCircle2D<pcl::PointXYZ> model(cloud,pcl::Indices{1,2,0,1});
Eigen::VectorXf c(3);
c<<2,-1,1;
EXPECT_EQ(model.countWithinDistance(c,.25),3u);
EXPECT_EQ(model.countWithinDistance(c,0),0u);
```

系数依次是圆心 x、圆心 y 和半径，故中心为 (2, −1)，半径为 1。z 虽然不同，但这个模型只读 x 和 y。先把中心移到原点，再求每个点到中心的平方距离 `q = dx² + dy²`。阈值 0.25 时命中三次，阈值改为零则没有命中。

| 索引位置 | 点号 | (x,y) | (dx,dy) | q | 到圆心距离 |
|---:|---:|---|---|---:|---:|
| 0 | 1 | (0.75, −1) | (−1.25, 0) | 1.5625 | 1.25 |
| 1 | 2 | (2, −3) | (0, −2) | 4 | 2 |
| 2 | 0 | (2, −0.25) | (0, 0.75) | 0.5625 | 0.75 |
| 3 | 1 | (0.75, −1) | (−1.25, 0) | 1.5625 | 1.25 |

取索引 [1,2,0,1]、圆心 (2,−1)、半径 1，四个平方距离是 [1.5625,4,0.5625,1.5625]。例如点 1 的 x 为 0.75，y 为 −1，故平方距离为 (0.75−2)²+0²=1.5625。取阈值 0.25，闭界为 [0.5625,1.5625]，两个外端点位置和内端点都保留，掩码为 [1,0,1,1]。指示值之和为 3，同一点号出现两次就计两次。

实数推导只说明数学关系。工作台默认构建先按单精度求平方距离，用 double 阈值参与上下界运算，平方完成后才各转一次 float。实际按平方闭区间比较，不能把舍入后的距离数组拿来筛点。实际浮点判定见下文的临界点。

## 通用 C++ 从哪里取值

普通实现位于 PCL 的 `sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp`。入口先用 `isModelValid` 检查模型。不合格时直接返回 0。

先看入口选择的实现。当前 RISC-V 构建没有 x86 的编译宏，普通程序进入 `countWithinDistanceStandard`。

```cpp
#if defined (__AVX__) && defined (__AVX2__)
  return countWithinDistanceAVX (model_coefficients, threshold);
#elif defined (__SSE__) && defined (__SSE2__) && defined (__SSE4_1__)
  return countWithinDistanceSSE (model_coefficients, threshold);
#else
  return countWithinDistanceStandard (model_coefficients, threshold);
#endif
```

设到圆心的距离为 d，阈值为 t，半径为 r。这里 t 非负。由 |d−r| ≤ t 得 max(0,r−t) ≤ d ≤ r+t。各项非负，平方保序，所以判断成员资格时不必开方。

```cpp
const float sqr_inner_radius = (model_coefficients[2] <= threshold ? 0.0f : (model_coefficients[2] - threshold) * (model_coefficients[2] - threshold));
const float sqr_outer_radius = (model_coefficients[2] + threshold) * (model_coefficients[2] + threshold);
```

本例的界为 0.5625 与 1.5625。半径不大于阈值时内界归零，不能把负内半径直接平方。下面的两个比较都含等号。点号 1 在外界，点号 0 在内界，点号 2 在外侧。

```cpp
const float sqr_dist = ( (*input_)[(*indices_)[i]].x - model_coefficients[0] ) *
                       ( (*input_)[(*indices_)[i]].x - model_coefficients[0] ) +
                       ( (*input_)[(*indices_)[i]].y - model_coefficients[1] ) *
                       ( (*input_)[(*indices_)[i]].y - model_coefficients[1] );
if ((sqr_dist <= sqr_outer_radius) && (sqr_dist >= sqr_inner_radius))
  nr_p++;
```

指令只需知道每个位置是否命中。把四个布尔值 [1,0,1,1] 相加就得到 3，无需构造点号表。阈值为零时上下界都为 1，四个 q 都不等于 1。

### 为什么不能搬用 x86 的等号规则

同一头的 SSE 分支一次处理四项，用 `sqr_dist4` 计算平方距离。`_mm_set_ps` 的第一个参数进入高位，因此从低位到高位读到 [1,0,2,1]，平方距离为 [1.5625,0.5625,4,1.5625]。最后只加总，调换通道顺序本身不影响结果。

```cpp
for (; (i + 4) <= indices_->size (); i += 4)
{
  const __m128 sqr_dist = sqr_dist4 (i, a_vec, b_vec);
  const __m128 mask = _mm_and_ps (_mm_cmplt_ps (sqr_inner_radius, sqr_dist), _mm_cmplt_ps (sqr_dist, sqr_outer_radius)); // The mask contains 1 bits if the corresponding points are inliers, else 0 bits
  res = _mm_add_epi32 (res, _mm_and_si128 (_mm_set1_epi32 (1), _mm_castps_si128 (mask))); // The latter part creates a vector with ones (as 32bit integers) where the points are inliers
```

这里 `_mm_cmplt_ps` 是严格小于，本例整批的边界会被排除，按源码推算为 0。AVX2 的八项比较同样使用 `_CMP_LT_OQ`，但本例只有四项，全部交给通用尾循环，结果为 3。

```cpp
for (; (i + 8) <= indices_->size (); i += 8)
{
  const __m256 sqr_dist = sqr_dist8 (i, a_vec, b_vec);
  const __m256 mask = _mm256_and_ps (_mm256_cmp_ps (sqr_inner_radius, sqr_dist, _CMP_LT_OQ), _mm256_cmp_ps (sqr_dist, sqr_outer_radius, _CMP_LT_OQ)); // The mask contains 1 bits if the corresponding points are inliers, else 0 bits
```

```cpp
// Process the remaining points (at most 7)
nr_p += countWithinDistanceStandard (model_coefficients, threshold, i);
```

这是 x86 源码对照，没有在 Jupiter 执行。目标向量实现遵循通用闭区间。

## 从点记录推导两种读法

在这次构建中，`PointXYZ` 的基类 `_PointXYZ` 使用 `PCL_ADD_POINT4D`。在 `common/include/pcl/impl/point_types.hpp` 中展开可以看到四个 float 的存储和三个具名成员。

```cpp
#define PCL_ADD_UNION_POINT4D \
  union EIGEN_ALIGN16 { \
    float data[4]; \
    struct { \
      float x; \
      float y; \
      float z; \
    }; \
  };
```

记录占 16 字节，x、y 相对起点偏移为 0、4。设原云起点为 B，点号 2 的 x 在 B+32，y 在 B+36。下面把索引位置从左到右排开，数字是相对 B 的字节偏移。重复的点号会重复读取同一对地址。

```text
索引位置      0     1     2     3
ids           1     2     0     1
offsets      16    32     0    16
x 地址       16    32     0    16
y 地址       20    36     4    20
```

### 入口分流与私有成员

模型声明头 `sample_consensus/include/pcl/sample_consensus/sac_model_circle.h` 在 `__RVV10__` 下引入向量类型，私有内联成员与 `sqr_dist4`、`sqr_dist8` 并列[^decl]。4 和 8 是 x86 固定通道数。`f32m2` 表示单精度与两个寄存器的分组，实际项数由 vl 给出。圆心作为标量传给向量减法，无需为每批手动广播。z 不参与公式，也没有 z 加载。XYZMembers 仍要求具备合格的 z 成员，这是保守的布局条件。生产模型预实例化使用 PCL_XYZ_POINT_TYPES。

```cpp
template <bool Count>
inline vfloat32m2_t
sqr_distRVV_f32m2 (const vuint32m2_t &ids,
                   const Eigen::VectorXf &model_coefficients,
                   std::size_t vl) const;
```

用 `PCL_NO_PRECOMPILE` 让驱动实例化模型。通用构建取消 `__RVV10__`，仍允许编译器自动向量化。显式构建定义该宏，进入以下分支[^fields]。

```cpp
#elif defined (__RVV10__)
  if constexpr (pcl::rvv::XYZMembers<PointT>::alignedF32 &&
                std::is_same_v<pcl::index_t, std::int32_t>)
  {
    if (pcl::rvv::offsetsFitU32<PointT> (input_->size ()))
      return countWithinDistanceRVV (model_coefficients, threshold);
  }
  return countWithinDistanceStandard (model_coefficients, threshold);
```

满足布局与范围条件才进入私有成员 `countWithinDistanceRVV`。默认起点为 0，和已有计数辅助函数一样按传入的 i 开始扫描。

`XYZMembers` 取直接成员，要求布局、类型和对齐可用。点号需为 32 位有符号整数。`offsetsFitU32` 看的是原云长度。它用 `UINT32_MAX / sizeof(PointT)` 作为保守上限，并不检查每个点号是否合法。若检查不通过，继续执行普通路径。

```cpp
const auto vl = __riscv_vsetvl_e32m2 (indices_->size () - i);
const auto ids = __riscv_vle32_v_u32m2 (
    reinterpret_cast<const std::uint32_t*> (indices_->data () + i), vl);
const auto squared = sqr_distRVV_f32m2<true> (ids, model_coefficients, vl);
```

RISC-V 向量扩展（RVV）的 e32m2 使用 32 位元素和两个寄存器组成的一组向量。寄存器位宽 256 位时最多容纳 16 项。本例 `vsetvl` 取 4，`vle32` 一次读出四个点号。`sqr_distRVV_f32m2` 调用 `common/include/pcl/rvv_point_traits.h` 中的 `byte_offsets_u32m2`，把各点号乘以记录大小，得到上面的 offsets。

```cpp
const auto offsets = pcl::rvv::byte_offsets_u32m2<PointT> (ids, vl);
const auto* base = reinterpret_cast<const std::uint8_t*> (input_->data ());
vfloat32m2_t x, y;
if constexpr (Count && M::offsets[1] == M::offsets[0] + sizeof (float))
{
  const auto xy = __riscv_vluxseg2ei32_v_f32m2x2 (
      reinterpret_cast<const float*> (base + M::offsets[0]), offsets, vl);
  x = __riscv_vget_v_f32m2x2_f32m2 (xy, 0);
  y = __riscv_vget_v_f32m2x2_f32m2 (xy, 1);
}
else
{
  x = __riscv_vluxei32_v_f32m2 (
      reinterpret_cast<const float*> (base + M::offsets[0]), offsets, vl);
  y = __riscv_vluxei32_v_f32m2 (
      reinterpret_cast<const float*> (base + M::offsets[1]), offsets, vl);
}
```

这里 `Count` 为 true，PointXYZ 相邻成员走分段分支。两种加载在同一偏移表示下得到 x=[0.75,2,2,0.75] 和 y=[−1,−3,−0.25,−1]。分段指令的元组包含两列[^segment]。

`vluxseg2ei32` 从 x 起点连续取两个 float，`vget` 分别取出元组的两列。检查在编译期完成。`AliasXY` 把常量 42 所在的 dummy 注册为 x，真正的 x、y 在 4、12 字节。按标签会取到 42，强行分段会把间隔值 99 当 y。因此这里仍按成员分两次取值。`DerivedXY` 是非标准布局，整个调用沿普通路径[^fixture]。

## 四路平方如何合并

```cpp
  const auto dx = __riscv_vfsub_vf_f32m2 (x, model_coefficients[0], vl);
  const auto dy = __riscv_vfsub_vf_f32m2 (y, model_coefficients[1], vl);
  // Use one rounding order for all three queries.
  return __riscv_vfmacc_vv_f32m2 (__riscv_vfmul_vv_f32m2 (dy, dy, vl), dx, dx, vl);
```

两次 `vfsub` 分别减去圆心的一个分量，得到 dx=[−1.25,0,0,−1.25] 和 dy=[0,−2,0.75,0]。计数实例的 Count 为 true，vfmul 先得到 y 项 [0,4,0.5625,0]，vfmacc 融合加入 dx×dx。本例得到 [1.5625,4,0.5625,1.5625]，四项都能精确表示。

```cpp
const auto hit = __riscv_vmand_mm_b16 (
    __riscv_vmfge_vf_f32m2_b16 (squared, sqr_inner_radius, vl),
    __riscv_vmfle_vf_f32m2_b16 (squared, sqr_outer_radius, vl), vl);
const auto n = __riscv_vcpop_m_b16 (hit, vl);
```

`vmfge` 检查内界，得到 [1,1,1,1]。`vmfle` 检查外界，得到 [1,0,1,1]。`vmand` 逐位求交，`vcpop` 数出 3 个置位。NaN 与有序边界比较失败，不贡献命中。

```cpp
  nr_p += n;
  i += vl;
}
return (nr_p);
```

累加器从 0 变为 3。输入按 `i += vl` 推进，本例一次消耗四项。`Circle.Boundaries` 还覆盖 15、16、17、31、32、33 项。本次 QEMU 对 17 项先处理 16 项，再用 1 项完成末批。按实际 vl 走，不能用命中数替代它。空列表不进入循环。

## 检查边界和输出

```cpp
EXPECT_EQ(model.countWithinDistance(c,.25),3u);
EXPECT_EQ(model.countWithinDistance(c,0),0u);
```

忽略边界或去重都会少计，第二个断言还检查零带宽。

`Circle.ZeroThresholdRounding` 单独访问两个点，防止相反的选点差异在计数时抵消。单位圆、阈值 0 和 2⁻²⁸ 下，两端平方存为 float 均为 1。分别访问 (0.1056056f, 0.9944081f) 和交换坐标后的点。显式 RVV 的平方距离依次为 1 和 1−2⁻²⁴，残差为 0 和 2⁻²⁴，前者选中并计 1，后者排除并计 0。

用 `std::fma(x, x, float(y*y))` 独立验算。交换 XY 保持实数平方和不变，但会交换先舍入的乘积，因此固定次序不保证旋转对称。GCC 16.1.1 在本次 Release 下的普通结果与上述 RVV 一致。未定义 `NDEBUG` 时，普通距离和选点先舍入 dx²，两点的结果对调，普通计数仍先舍入 dy²。该差异仅描述所测工具链，不作为选择算法的条件。

边界用 double 阈值算完平方再存为 float。单位圆、x=1.0014497f、y=0、t=0.0014496841702270507 时 q 约 1.0029016，超过约 1.0029014 的外界。若先收窄阈值再做单精度加法，会误收该点。`Circle.OffsetOverflow` 的末点号为 1048576，记录大小 4096，偏移恰为 2³²。若按三项索引列表的长度判断，偏移回绕后会误读点号 0[^large]。

## 从末批回到断言

`Circle.Boundaries` 的 17 项按 `(i*11)%29` 取点。前 16 项消耗后，位置 16 的点号为 2，x 为 1.25，y 为 0。这组数据的圆心是原点，半径为 1。阈值为 0.25 时恰好命中外界，归约总数增加 1。当前数字只适用于这组输入。换用其他向量长度时按实际 vl 前进。

## 验算性能输入

`Operation::call` 只调用本题入口[^bench]。点云与点号使用独立随机流。先建模型并生成参考，再完整调用一次、校验、预热，在 `elapsed_ns` 中反复调用，计时后再次校验。模型及输出容量复用，内部调整长度、计算和写回都在计时内。用[测试命令](../../../../../topic/sample_consensus/circle2d/count-within-distance/doc/test-command.md)定位断言，再看[板卡对照](report.md)。

## 参考资料

[^case]: [平移圆心调用与断言](../../../../../topic/sample_consensus/circle2d/count-within-distance/test/src/case/circle.cpp)
[^fixture]: [混合输入与舍入检查](../../../../../topic/sample_consensus/circle2d/count-within-distance/test/include/fixture.hpp)
[^large]: [跨越 32 位偏移的测试](../../../../../topic/sample_consensus/circle2d/count-within-distance/test/src/case/large.cpp)
[^fields]: [逐字段读取的入口与计算](../../../../../topic/sample_consensus/circle2d/count-within-distance/patch/v2/sac_model_circle.hpp.patch)
[^segment]: [相邻分段及间隔分支](../../../../../topic/sample_consensus/circle2d/count-within-distance/patch/v2/sac_model_circle.hpp.patch)
[^bench]: [公开调用与输出校验](../../../../../topic/sample_consensus/circle2d/count-within-distance/perf/src/bench_count.cpp)

[^decl]: [私有成员声明](../../../../../topic/sample_consensus/circle2d/count-within-distance/patch/v2/sac_model_circle.h.patch)
