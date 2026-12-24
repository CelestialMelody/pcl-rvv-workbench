# 整云矩阵变换的 RVV 实现

## 公开调用与输出准备

`pcl::transformPointCloud(input, output, matrix, copy_all_fields)` 按点序变换坐标。用例给一朵 7×5 的 `PointXYZI` 云，第一个点的位置是 $(-2,3,0.5)$，强度为 100。矩阵先绕 z 轴旋转 −90°，再平移 $(0.25,-1.5,3)$。本页沿这个点追踪通用 C++、SSE2、AVX 和工作台的 RISC-V 向量扩展（RVV）实现[^api]<sup>,</sup>[^fixture]。

配准模块计算整云匹配的适应度时，传入变换矩阵并生成另一朵点云。ESF（整体形状函数）先移除质心并计算缩放量，再用同一份工作云作为两个实参，仿射对象转发到矩阵入口[^registration]<sup>,</sup>[^esf]。

公开入口先处理整朵输出云。摘录自 PCL 的矩阵重载[^ordinary]。

```cpp
if (&cloud_in != &cloud_out)
{
  cloud_out.header   = cloud_in.header;
  cloud_out.is_dense = cloud_in.is_dense;
  cloud_out.reserve (cloud_in.size ());
  if (copy_all_fields)
    cloud_out.assign (cloud_in.begin (), cloud_in.end (), cloud_in.width);
  else
    cloud_out.resize (cloud_in.width, cloud_in.height);
  cloud_out.sensor_orientation_ = cloud_in.sensor_orientation_;
  cloud_out.sensor_origin_      = cloud_in.sensor_origin_;
}
```

异地调用先预留 35 个点的位置，并复制标头、密度标记和传感器位姿。标志为 `true` 时，`assign` 复制点记录，输出首点带有输入的强度 100。标志为 `false` 时，`resize(7, 5)` 保留目标中已有的点，新建的点按点类型的默认构造初始化。原地调用时两个地址相同，直接处理已有点记录。接着，普通实现按索引把每个点的 `data` 交给 `Transformer::se3`。密度标记为假时，入口先检查三个坐标是否有限，遇到非有限点跳过坐标写回[^ordinary]。

## 普通路径怎样保护原地输入

设矩阵左上 3×3 子矩阵为 $R$，末列前三格的平移为 $t$，则第 $j$ 个输出坐标为 $p'_j=R_{j0}x+R_{j1}y+R_{j2}z+t_j$。代入同一个首点，得到

$$
(x', y', z') = (y + 0.25, -x - 1.5, z + 3)
             = (3.25, 0.5, 3.5).
$$

`Transformer<Scalar>::se3` 先将 `src` 的前三个分量读进局部数组 `p`，再计算三行并写入 `tgt`[^ordinary]。

```cpp
const Scalar p[3] = { src[0], src[1], src[2] };  // need this when src == tgt
tgt[0] = static_cast<float> (tf (0, 0) * p[0] + tf (0, 1) * p[1] + tf (0, 2) * p[2] + tf (0, 3));
tgt[1] = static_cast<float> (tf (1, 0) * p[0] + tf (1, 1) * p[1] + tf (1, 2) * p[2] + tf (1, 3));
tgt[2] = static_cast<float> (tf (2, 0) * p[0] + tf (2, 1) * p[1] + tf (2, 2) * p[2] + tf (2, 3));
tgt[3] = 1;
```

当 `src == tgt` 时，第一行已经把点内的 x 写成 3.25，第二行仍应使用旧 x。局部数组中的 `p[0]` 保持 −2，输出 y 因而是 0.5。第二行若重读点内的新 x，结果会变成 −4.75。最后写入的 1 是点的齐次分量，平移由矩阵末列直接加到 XYZ 上[^ordinary]<sup>,</sup>[^in-place]。

## SSE2 在一条点记录内计算四行

在支持 SSE2（x86 的向量指令扩展）的构建中，`Transformer<float>` 把矩阵的四列读进 `c[0]` 到 `c[3]`，每个向量包含一列的四个浮点数。对一条点记录，`_mm_load_ps1` 将一个坐标广播到四个向量元素，`_mm_mul_ps` 将它与对应矩阵列逐元素相乘。以下是该特化的 `se3` 函数体[^ordinary]。

```cpp
__m128 p0 = _mm_mul_ps (_mm_load_ps1 (&src[0]), c[0]);
__m128 p1 = _mm_mul_ps (_mm_load_ps1 (&src[1]), c[1]);
__m128 p2 = _mm_mul_ps (_mm_load_ps1 (&src[2]), c[2]);
_mm_store_ps (tgt, _mm_add_ps(p0, _mm_add_ps(p1, _mm_add_ps(p2, c[3]))));
```

| 向量 | 首点代入 | 四个分量 |
| --- | --- | --- |
| `p0` | $(-2)c[0]$ | $(0,2,0,0)$ |
| `p1` | $3c[1]$ | $(3,0,0,0)$ |
| `p2` | $0.5c[2]$ | $(0,0,0.5,0)$ |
| `c[3]` | 矩阵末列 | $(0.25,-1.5,3,1)$ |

三个源坐标读完后，`_mm_add_ps` 按 `p0 + (p1 + (p2 + c[3]))` 求和，`_mm_store_ps` 一次写回 $(3.25,0.5,3.5,1)$。每个向量元素对应矩阵的一行。原地调用时，写回发生在三个广播和乘法完成之后。刚体矩阵的末行为 $(0,0,0,1)$，所以第四个结果为 1[^ordinary]。

### AVX 用四个双精度元素计算同一个点

PCL 对 `float` 矩阵使用上面的 SSE2 特化。对 `double` 矩阵，启用 AVX 时用一个 256 位寄存器保存一列四个双精度系数，未启用 AVX 的 SSE2 构建则把一列拆成两组。两种实现都在公开循环中为每个点调用一次 `se3`，输入来自 `cloud_in[i].data`，输出写入 `cloud_out[i].data`[^ordinary]。

| 实现 | 一个向量元素对应什么 | 第四分量 |
| --- | --- | --- |
| SSE2 单精度、AVX 双精度 | 当前点的一个输出分量 | 由矩阵第四行计算 |
| 整云 RVV 单精度 | 一批点中某一点的同一分量 | 跟随 RISC-V 普通循环，写入 1 |

例如，将上例矩阵末行改为 $(0,0,0,2)$，x86 两个特化会写入 2，通用标量实现和 RVV 则写入 1。常规仿射变换末行是 $(0,0,0,1)$。该例只用于区分第四分量的计算规则。x86 特化还使用需要 16 字节对齐的 `_mm_store_ps`。下文自定义点型的 4 字节对齐条件适用于这条 RISC-V 路径。

## RVV 将同一坐标分量跨点并行

相邻点各自乘同一个矩阵。矩阵的某一行可以同时用在整批点上，每个向量元素对应一条点记录的同一坐标。输出仍按输入点序写回[^candidate]。

### 选择实现和批长

通用 `se3` 从 `data[0..2]` 取坐标，并写出 `data[0..3]`。对 `PointXYZI`，前三项与 x、y、z 共用存储，第四项是齐次分量，强度在数组之外。按 XYZ 成员偏移读取时，要先确认三个成员与 `data[0..2]` 共用存储，否则只能走普通循环。直接读取 `data` 数组时，输入和输出都以数组为准，三个成员的地址不再影响稠密点云的分流[^candidate]。

例如，某个自定义点依次存放三个独立的单精度成员、四个单精度坐标槽和一个整数标签。在当前构建中，一条记录占 32 字节。第 0 个点从字节 12 读入坐标，写回字节 12 到 27。第 1 个点从字节 44 开始。独立的 x、y、z 和标签都保留输出准备后的值。对齐的前置标签点型同样可以从非零偏移读写[^storage]。

编译时先确认 `data` 是标准布局点型的非静态 `float[4]` 成员，且点记录至少按 `float` 对齐。点数组的记录步长自然是该对齐量的整数倍。随后才用 `offsetof` 检查数组在点内的偏移。这样可避免在非标准布局类型上查询偏移。即便一条记录占 20 字节，数组起点偏移 1 字节仍不满足要求[^packed]。

```cpp
if constexpr (std::is_same_v<Scalar, float> && std::is_standard_layout_v<PointT> &&
              std::is_same_v<decltype (PointT::data), float[4]> &&
              std::is_member_object_pointer_v<decltype (&PointT::data)> &&
              alignof (PointT) >= alignof (float))
{
  if constexpr (offsetof (PointT, data) % alignof (float) == 0)
  {
    if (cloud_in.is_dense && cloud_out.size () >= detail::kTransformRvvMinPoints)
      return detail::transformPointCloudXYZRVV (cloud_in, cloud_out, transform);
  }
}
```

非稠密时，PCL 普通循环仍通过具名的 x、y、z 跳过非有限点。对同时维护两份坐标的自定义点型，调用方要保证数据一致。退出向量路径后，普通 `se3` 仍需要对齐的浮点地址。[自定义点型的约定](../../../../../.agents/skills/pcl-workbench-implementation/references/point-access.md#从普通实现确定取值) · [未对齐坐标的限制](deferred/unaligned-access.md)

满足布局和矩阵要求后，稠密且至少有 16 点的整云进入向量循环。短云、双精度矩阵和非稠密输入按普通路径处理。[边界用例](../../../../../topic/common/transforms/transform-point-cloud/doc/test-command.md#短输入和回退) · [布局用例](../../../../../topic/common/transforms/transform-point-cloud/doc/test-command.md#坐标区与对齐)

非稠密输入中，无效点所占比例和分布会影响普通循环能跳过多少工作。[非稠密路径的复验条件](deferred/non-dense.md)

```cpp
const std::size_t n = cloud_out.size ();
const auto* src_base = cloud_in.data ();
auto* dst_base = cloud_out.data ();

std::size_t i = 0;
while (i < n)
{
  const std::size_t vl = __riscv_vsetvl_e32m2 (n - i);
  // Load all three coordinates before writing any of them in place.
  vfloat32m2_t vx, vy, vz;
  pcl::rvv_load::strided_load3_seg_f32m2<sizeof (PointT)> (
      src_base[i].data, vl, vx, vy, vz);
  // 下文给出本批的矩阵运算和写回。
  i += vl;
}
```

`n` 来自输出点数，`i` 是本批第一个点的下标。用剩余的 `n-i` 请求批长 `vl`。`e32m2` 表示 32 位元素和两个寄存器组成的向量组。在 256 位向量寄存器的 Jupiter 上，一批最多 16 点，17 点需跨批处理。输出准备完成后，先在循环外取得两个点数组的基址，原地调用时二者相同。每批从 `src_base[i].data` 开始，以 `sizeof(PointT)` 为步长。三个坐标在数组内连续，公共助手用三字段跨步分段指令 `vlsseg3e32.v` 读取。三列分别进入 `vx`、`vy`、`vz`，首点所在的元素依次是 −2、3、0.5[^candidate]。

### 按矩阵的行累加

本次普通 RISC-V 构建先将 y 项乘积舍入到单精度，再融合累加 x 项和 z 项，最后加平移。向量版按同样次序计算每一行。计算 x 时，`tx` 先保存 `transform(0, 1) * vy`，两次融合乘加完成后再加 `transform(0, 3)`[^candidate]。[反汇编检查](../../../../../topic/common/transforms/transform-point-cloud/doc/run-command.md#检查性能程序)

```cpp
vfloat32m2_t tx = __riscv_vfmul_vf_f32m2 (vy, transform (0, 1), vl);
tx = __riscv_vfmacc_vf_f32m2 (tx, transform (0, 0), vx, vl);
tx = __riscv_vfmacc_vf_f32m2 (tx, transform (0, 2), vz, vl);
tx = __riscv_vfadd_vf_f32m2 (tx, transform (0, 3), vl);
```

对首点，`tx` 从 $1\cdot3$ 开始，加上 $0\cdot(-2)$ 和 $0\cdot0.5$ 后再加 0.25，得到 3.25。`ty` 的旋转和为 $(-1)\cdot(-2)=2$，加上 −1.5 得 0.5。`tz` 的旋转和为 $1\cdot0.5=0.5$，加上 3 得 3.5。三条结果向量求完才写出，输入和输出重合时仍按原始的 `vx`、`vy`、`vz` 求值。带一般旋转的点云按双精度参照检查误差[^candidate]。[坐标误差与判断依据](report.md#坐标与字段是否保持约定)

### 旋转抵消与平移

取绕 z 轴旋转 45°，x 行的旋转项是 $cx-cy$，其中 $c$ 是单精度的 $\sqrt{0.5}$。若 $x=y=2^{26}$，两个乘积抵消，x 输出应恰好等于平移 1。以平移量 1 为初值累加正乘积时，单精度舍入吞掉 1，随后减去相同的乘积得到 0[^numeric]。

若 $x=y=2^{127}$，平移为 $1.5\times2^{127}$，那么提前相加的正乘积和平移之和超出单精度上限，后续减去有限项仍得到正无穷。先完成旋转求和时，两个乘积先抵消，再加平移得到有限的约 $2.55212\times10^{38}$[^numeric]。

上述抵消断言针对 RISC-V。SSE2 的嵌套加法先把平移并入 z 项，再加 y 和 x 项，在小平移算例中可得到 0。

15 点用普通路径验证期望值，16 和 17 点用向量入口覆盖满批与尾批。两个用例循环移动矩阵的三行，使每条轴分别承担抵消项，逐点检查异地、原地和两个复制标志[^numeric]。[复现与验收命令](../../../../../topic/common/transforms/transform-point-cloud/doc/test-command.md#旋转抵消与有限性)

### 第四分量

本批结果已经保存在 `tx`、`ty`、`tz` 中。把常数 1 广播到同样长的第四个向量，四个分量可以用一条 `vssseg4e32.v` 指令写回。起点为第 `i` 条记录的 `data`，相邻输出点的间距为 `sizeof (PointT)`。对首点，写入的是 `(3.25, 0.5, 3.5, 1)`，写入范围到第四分量为止，强度仍是输出准备阶段确定的值[^candidate]。

```cpp
// Write the same four components as the scalar se3 transform.
pcl::rvv_store::strided_store4_seg_f32m2<sizeof (PointT)> (
    dst_base[i].data, vl, tx, ty, tz, __riscv_vfmv_v_f_f32m2 (1.0f, vl));
i += vl;
```

`i += vl` 跳到下一个未处理的点，末批只访问剩余记录。三字段存储加单独写 1 和四字段存储的结果都经过同一组用例检查。完整公开调用中的耗时对照见[读写方式的选择](report.md#分段读取和合并写回各节省多少时间)。[反汇编命令](../../../../../topic/common/transforms/transform-point-cloud/doc/run-command.md#检查性能程序)

## 回到测试断言

`InPlace` 把同一朵 35 点云作为两个实参，分别传入 `true` 和 `false`。下列断言逐点从变换前的副本算出预期 XYZ，并检查强度。首点的 y 应为 0.5，强度仍为 100。用例还核对原存储地址和云元数据[^in-place]。

```cpp
expect_xyz(original[i], cloud[i]);
EXPECT_EQ(cloud[i].intensity, original[i].intensity);
```

异地测试使用同一组 35 点。复制全部字段时，首点强度与输入相同。关闭复制时，预置目标首点保留 −7，扩容出的点使用默认强度。第四分量用例另把输入设为 −4、异地目标设为 7，在 15、16、17 点核对异地和原地的四种组合。每点第四分量都应为 1[^fields]<sup>,</sup>[^fourth]。[单项测试命令](../../../../../topic/common/transforms/transform-point-cloud/doc/test-command.md)

`CoordinateStorage` 检查 15、16、17、33 点。仅写坐标且输出另存时，独立成员应保留输出的 201、202、203。复制全部字段或原地调用时，应保留输入的 101、102、103。`SeparateCoordinatesNonDense` 让第 16 号点的具名 x 为 NaN，同时保留有限的坐标数组，检验原有的跳过规则[^storage]。

[核对独立坐标区是否使用向量指令](../../../../../topic/common/transforms/transform-point-cloud/doc/run-command.md#核对独立坐标区是否使用向量指令)

[PCL 原生回归](../../../../../topic/common/transforms/transform-point-cloud/doc/test-command.md#整云变换原生回归)用 17 个点分别检查写回和数值顺序。复验已接入 PCL 的实现时，用 `TOPIC_VERSION=pcl` 让调用方直接包含 PCL 的实现头。工作台另保留门槛附近的点数、三轴轮换和不同存储布局的检查。

## 参考资料

[^api]: [PCL common 模块的整云矩阵重载](https://pointclouds.org/documentation/group__common.html)
[^ordinary]: [PCL transforms.hpp 中的入口与 Transformer](https://pointclouds.org/documentation/transforms_8hpp_source.html)
[^registration]: [Registration::getFitnessScore 的变换调用](https://pointclouds.org/documentation/registration_8hpp_source.html)
[^esf]: [ESFEstimation::scale_points_unit_sphere 的变换调用](https://pointclouds.org/documentation/esf_8hpp_source.html)
[^fixture]: [组织点云及矩阵构造](../../../../../topic/common/transforms/transform-point-cloud/test/include/transform_cloud.hpp)
[^candidate]: [直接访问坐标数组的补丁](../../../../../topic/common/transforms/transform-point-cloud/patch/v6/transforms.hpp.patch)
[^in-place]: [原地写回测试](../../../../../topic/common/transforms/transform-point-cloud/test/src/case/test_in_place.cpp)
[^fields]: [复制和保留字段测试](../../../../../topic/common/transforms/transform-point-cloud/test/src/case/test_copy_all_fields.cpp)
[^fourth]: [齐次分量测试](../../../../../topic/common/transforms/transform-point-cloud/test/src/case/test_fourth_lane.cpp)
[^numeric]: [旋转抵消与有限性测试](../../../../../topic/common/transforms/transform-point-cloud/test/src/case/test_numeric_order.cpp)
[^packed]: [紧凑记录的空云实例化](../../../../../topic/common/transforms/transform-point-cloud/test/src/layout/test_packed_point.cpp)
[^storage]: [独立坐标区与前置标签](../../../../../topic/common/transforms/transform-point-cloud/test/src/layout/test_coordinate_storage.cpp)
