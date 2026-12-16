# 平面整云裁剪的保序写回

`PlaneClipper3D<PointT>::clipPointCloud3D()` 从点云中选出平面一侧和恰在平面上的点，把它们在原云中的下标追加到调用者提供的 `clipped`。下面沿整云追加用例的一批点讲普通循环和当前的 RISC-V 向量扩展（RVV）实现。[^api]<sup>,</sup>[^append-test]

## 从普通循环读平面判据

用例传入一片 257 点的 `PointXYZ` 云，平面参数为 `(2, -1, 0.5, -3)`，已有输出是 `{101, 17}`。第三个参数 `indices` 默认为空。这里的空子集表示按原云下标逐点访问。无论是整云还是显式子集，保留下标都是通过 `push_back()` 添加的。[^api]<sup>,</sup>[^append-test]

```cpp
for (unsigned pIdx = 0; pIdx < cloud_in.size (); ++pIdx)
  if (clipPoint3D (cloud_in[pIdx]))
    clipped.push_back (pIdx);
```

`clipPoint3D()` 把 `(a, b, c, d)` 的前三项与点的三个坐标相乘，并把 `(ax + by) + cz` 与 `-d` 比较。构造器接受未归一化的平面参数。用例中的阈值 `-d` 为 3，比较包含等号。[^api]

```cpp
return ((plane_params_[0] * point.x + plane_params_[1] * point.y + plane_params_[2] * point.z ) >= -plane_params_[3]);
```

| 原下标 | 坐标 `(x, y, z)` | `(2x - y) + z/2` | 是否追加 |
| ---: | --- | ---: | --- |
| 16、18 | `(1, 1, 0)` | 1 | 排除 |
| 17、256 | `(2, 1, 0)` | 3 | 保留 |
| 31 | `(2, 1, 2)` | 4 | 保留 |
| 32、64、127、254 | `(3, 1, 0)` | 5 | 保留 |

如果传入非空子集，循环按 `indices` 提供的次序访问，每次仍把原下标追加到输出。同一用例的 `{256, 18, 17, 31, 17}` 从点 256 开始，跳过负侧的 18，并两次追加 17。[^append-test]

```cpp
for (const auto& index : indices)
  if (clipPoint3D (cloud_in[index]))
    clipped.push_back (index);
```

## 由逐点判定得到向量分流

整云中每个点可以独立判定，结果顺序取决于遍历次序。向量实现按原云顺序分批计算，在每批内按位置从低到高收集保留项，再接到上一批末尾。调用者给出非空子集时，仍由原循环按其顺序逐点处理。[^current]

```cpp
if (indices.empty ())
{
#if defined(__RVV10__) && defined(__cpp_rtti)
    // The vector store writes signed 32-bit indices.
    if constexpr (pcl::detail::planeClipper3DHasAlignedXYZ<PointT> () &&
                  std::is_same_v<pcl::index_t, std::int32_t>)
      // Use the scalar loop to honor overrides of clipPoint3D in derived classes.
      if (typeid (*this) == typeid (pcl::PlaneClipper3D<PointT>) &&
          pcl::detail::clipPointCloud3DRVV (cloud_in, clipped, plane_params_))
        return;
#endif
    clipped.reserve (cloud_in.size ());
```

编译时先确认点有三个单精度坐标成员，且输出元素是有符号 32 位整数。字节取数还要求点起始地址、点步长和三个坐标偏移满足 `float` 对齐。即使对象本身已对齐，坐标偏移仍可能未对齐，例如带一字节标签并紧密排列坐标的结构。提前检查这些偏移，普通循环便能处理这种点型，编译器也能丢弃向量加载分支。[^current]<sup>,</sup>[^packed-test]

入口先检查子集是否为空，显式子集直接进入自己的普通循环。整云分支通过运行时类型信息（RTTI）确认实际对象是 `PlaneClipper3D<PointT>` 本身，让派生类继续调用它覆盖的逐点谓词。关闭 RTTI 的构建使用普通循环。向量助手再核对点数和有符号下标上限，算例的 257 点整云符合这些条件。[^current]

## 读出一批坐标并计算掩码

`old_size` 保存已有输出长度，算例中是 2。向量助手先把输出扩到 `old_size + n`，得到可写空间，然后取出首个可写地址 `out = clipped.data() + old_size`。`kept` 数已经追加的下标，`i` 数已经访问的输入点，两者初始都是零。[^current]

```cpp
const std::size_t vl = __riscv_vsetvl_e32m2 (n - i);
const auto* chunk = base + i * sizeof (PointT);
vfloat32m2_t vx;
vfloat32m2_t vy;
vfloat32m2_t vz;
pcl::rvv_load::strided_load3_f32m2<sizeof (PointT),
                                   offsetof (PointT, x),
                                   offsetof (PointT, y),
                                   offsetof (PointT, z)> (chunk, vl, vx, vy, vz);
```

`vl` 是本次实际处理的点数。板卡的向量寄存器宽 256 位，`e32,m2` 的一批最多容纳 16 个单精度值。第二批从 `i=16` 开始读 16 点。`chunk` 指向点 16，`PointXYZ` 在该构建中的记录步长为 16 字节，三个坐标偏移为 0、4、8。三个坐标紧挨着，助手从点 16 的 x 开始，按 16 字节步长用一条 `vlsseg3e32.v` 把这批点的三个坐标分别放进 `vx`、`vy`、`vz`。第二批位置 1 对应点 17，从相对 `base` 的 272、276、280 字节处取到 `(2, 1, 0)`。[^current]<sup>,</sup>[^hotspot]

逐字段版直接调用 `strided_load3_fields_f32m2`，每批都分三次读。当前版改为调用 `strided_load3_f32m2`，把三个偏移交给公共助手。决定读法的 `if constexpr` 就在 PCL 的 `common/include/pcl/impl/rvv_point_load.hpp` 里。编译器针对每个点型选定一种读法。[^layout]

```cpp
constexpr bool kTightlyPacked =
    (kYOff == kXOff + sizeof(float)) && (kZOff == kYOff + sizeof(float));

if constexpr (kTightlyPacked) {
  const float* seg_base = reinterpret_cast<const float*>(base_u8 + kXOff);
  strided_load3_seg_f32m2<kStrideBytes>(seg_base, vl, vx, vy, vz);
}
else {
  strided_load3_fields_f32m2<kStrideBytes, kXOff, kYOff, kZOff>(
      base_u8, vl, vx, vy, vz);
}
```

这里有两个独立的问题。整云从前往后读，点与点之间隔着固定的字节数，所以使用跨步加载。法线平面按传入的点号取数，使用索引加载。当前 PCL 的公共索引入口 `indexed_load3_f32m2()` 和跨步入口 `strided_load3_f32m2()` 都在内部判断三个字段是否相邻，调用处只需要提供步长或索引以及字段偏移。[^layout]

例如，点前面有一个标签，坐标偏移为 4、8、12 字节，从偏移 4 开始就能读齐三个数。换成 4、12、20 字节，紧跟 x 的是附加字段，助手会按三个偏移分别读取。用例把附加字段设成 100，让错误地址直接改变点的去留。两种布局都满足坐标对齐条件。[布局用例](../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/test-command.md#坐标前面和中间有附加字段)

取到三个坐标向量后，两种读法执行相同的判定。

```cpp
vfloat32m2_t distance = __riscv_vfmul_vf_f32m2 (vy, b, vl);
distance = __riscv_vfmacc_vf_f32m2 (distance, a, vx, vl);
distance = __riscv_vfmacc_vf_f32m2 (distance, c, vz, vl);
const vbool16_t keep = __riscv_vmfge_vf_f32m2_b16 (distance, neg_d, vl);
```

先算 `b*y`，再用两次融合乘加将 `a*x` 和 `c*z` 依次加入。对点 17，累加值依次为 −1、3、3。末句与 `neg_d=3` 做包含等号的比较，每个位置产生一个真假值。第二批只有位置 1 和 15 为真，对应算出的 3 和 4。目标 Release 的普通判据也按同样的顺序生成机器指令。[^current]<sup>,</sup>[^hotspot]

顺序会影响接近阈值的点。消去算例令 `a*x` 的精确乘积为 $1-2^{-46}$，令 `b*y=-1` 并取零阈值。先舍入 `a*x` 会得到 1，随后相加为 0，点被保留。先算 `b*y` 并融合加入 `a*x` 会得到 $-2^{-46}$，点被排除。此前 63 点走普通循环，从 64 点起的向量路径使用分开的乘加，因此同一点会改变去留。统一次序后，三档整云与普通判据给出相同下标。[消去和边界用例](../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/test-command.md#平面与切换边界)

## 由掩码追加原下标

```cpp
const vuint32m2_t local = __riscv_vid_v_u32m2 (vl);
const vuint32m2_t source = __riscv_vadd_vx_u32m2 (local, static_cast<std::uint32_t> (i), vl);
const vint32m2_t source_i32 = __riscv_vreinterpret_v_u32m2_i32m2 (source);
const vint32m2_t compact = __riscv_vcompress_vm_i32m2 (source_i32, keep, vl);
const std::size_t count = __riscv_vcpop_m_b16 (keep, vl);
__riscv_vse32_v_i32m2 (out + kept, compact, count);

kept += count;
i += vl;
```

`vid` 生成批内的 `0, 1, …, 15`，加上 `i=16` 得到原下标 `16, …, 31`。位重解释让这些可表示的下标可以用有符号存储指令写出。`vcompress` 按掩码保留的次序把 `17, 31` 移到向量开头，`vcpop` 数到 2，从 `out + kept` 写入这两项。首批全在平面外，第二批开始时 `kept` 仍为 0，所以这两项紧接 `{101, 17}`。写完后 `kept` 变为 2，`i` 变为 32。循环末尾只保留 `old_size + kept` 项，算例最终长度为 9。[^current]

## 用完整序列验收

```cpp
pcl::Indices clipped{101, 17};
clipper.clipPointCloud3D(cloud, clipped);
EXPECT_EQ(clipped, (pcl::Indices{101, 17, 17, 31, 32, 64, 127, 254, 256}));

const pcl::Indices subset{256, 18, 17, 31, 17};
clipped = {101, 17};
clipper.clipPointCloud3D(cloud, clipped, subset);
EXPECT_EQ(clipped, (pcl::Indices{101, 17, 256, 17, 31, 17}));
```

第一个断言同时检查旧前缀、点 17 的重复追加、跨批次顺序和云末尾的点 256。第二个断言用同一组输入验证子集自己的顺序。消去和派生类用例另外检查算术舍入与虚函数分流。目标构建允许隐式融合时，逐点与向量判据的结果需要按实际编译选项复验。[^append-test] · [单项测试](../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/test-command.md) · [构建复验与实板结果](report.md)

## 参考资料

[^api]: [PCL PlaneClipper3D 公开接口及源码](https://pointclouds.org/documentation/classpcl_1_1_plane_clipper3_d.html)
[^layout]: [跨步加载与点内布局](../../../common/rvv-point-kernel/tutorial.md#按地址关系选指令)
[^current]: [当前裁剪实现与构建说明](../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/patch/README.md)
[^packed-test]: [未对齐点型的整云和显式子集用例](../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/test/src/case/test_packed_point_layout.cpp)
[^append-test]: [整云与显式子集追加用例](../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/test/src/case/test_append_order.cpp)
[^hotspot]: [热点指令检查入口](../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/run-command.md#核对性能程序)
