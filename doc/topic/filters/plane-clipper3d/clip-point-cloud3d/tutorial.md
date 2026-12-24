# 平面点云裁剪的保序写回

`PlaneClipper3D<PointT>::clipPointCloud3D()` 从点云中选出平面正侧和恰在平面上的点，把命中的原云下标追加到调用者提供的 `clipped`。已接入的 RISC-V 向量扩展（RVV）实现支持整云顺序裁剪和显式索引子集，两种访问方式共用逐点判据及保序压紧写回。[^api]<sup>,</sup>[^current]

## 从普通循环读平面判据

用例传入一片 257 点的 `PointXYZ` 云，平面参数为 `(2, -1, 0.5, -3)`，已有输出是 `{101, 17}`。第三个参数 `indices` 默认为空，表示按原云下标逐点访问。普通实现由私有成员 `clipPointCloud3DStandard()` 按既有顺序调用虚函数 `clipPoint3D()`。[^append-test]<sup>,</sup>[^current]

```cpp
for (unsigned pIdx = 0; pIdx < cloud_in.size (); ++pIdx)
  if (clipPoint3D (cloud_in[pIdx]))
    clipped.push_back (pIdx);
```

`clipPoint3D()` 把 `(a, b, c, d)` 的前三项与点的三个坐标相乘，将 `(ax + by) + cz` 与 `-d` 比较。构造器接受未归一化的平面参数。用例中的阈值为 3，比较包含等号。[^api]

```cpp
return ((plane_params_[0] * point.x + plane_params_[1] * point.y + plane_params_[2] * point.z ) >= -plane_params_[3]);
```

| 原下标 | 坐标 `(x, y, z)` | `(2x - y) + z/2` | 是否追加 |
| ---: | --- | ---: | --- |
| 16、18 | `(1, 1, 0)` | 1 | 排除 |
| 17、256 | `(2, 1, 0)` | 3 | 保留 |
| 31 | `(2, 1, 2)` | 4 | 保留 |
| 32、64、127、254 | `(3, 1, 0)` | 5 | 保留 |

传入非空索引时，普通循环按给出的次序访问，每次仍然追加原点号。同一用例传入 `{256, 18, 17, 31, 17}` 时跳过 18，并两次追加 17。[^append-test]

```cpp
for (const auto& index : indices)
  if (clipPoint3D (cloud_in[index]))
    clipped.push_back (index);
```

输入索引与输出容器可能引用同一个数组。普通实现对这种调用另设分支，先保存原列表长度 `n`，每次将 `indices[i]` 复制为一个局部点号再判定和追加。即使追加使数组重新分配存储，也只读取原有的 `n` 项，前缀保留。[别名用例](../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/test-command.md#输入输出别名)

## 由逐点判定得到向量分流

公开入口 `clipPointCloud3D()` 根据输入选择整云或显式索引的向量助手，统一通过 `clipPointCloud3DStandard()` 执行普通回退。下面是已接入源码的分流。[^current]

```cpp
#if defined(__RVV10__) && defined(__cpp_rtti)
  if constexpr (pcl::rvv::XYZMembers<PointT>::alignedF32 &&
                std::is_same_v<pcl::index_t, std::int32_t>)
  {
    const bool whole_cloud = indices.empty ();
    if ((whole_cloud || indices.size () >= pcl::detail::kPlaneClipper3DMinSubsetPoints) &&
        typeid (*this) == typeid (pcl::PlaneClipper3D<PointT>))
    {
      if (whole_cloud)
      {
        if (pcl::detail::clipPointCloud3DRVV (cloud_in, clipped, plane_params_))
          return;
      }
      else if (pcl::detail::clipPointCloud3DSubsetRVV (cloud_in, clipped, indices, plane_params_))
        return;
    }
  }
#endif
  clipPointCloud3DStandard (cloud_in, clipped, indices);
```

编译时先确认点有三个单精度坐标成员，且输出元素是有符号 32 位整数。字节取数还要求对象对齐、点记录大小和三个坐标偏移满足 `float` 对齐。运行时类型信息（RTTI）确认实际对象是 `PlaneClipper3D<PointT>` 本身，让派生类继续调用它覆盖的逐点谓词。关闭 RTTI 的构建直接使用普通成员。[^current]<sup>,</sup>[^packed-test]

空索引尝试整云助手，助手检查原云是否达到 64 点及其点号是否可表示。非空列表达到 64 项才尝试子集助手。索引长度可以超过原云点数，因为同一点号可能重复。合法点号均须位于原云内。将其乘以点记录大小即可得到记录偏移，所以子集助手用 `pcl::rvv::offsetsFitU32<PointT>(cloud_in.size())` 将原云点数限制在以下上限内，即 `floor(UINT32_MAX / sizeof(PointT))`。16 字节 PointXYZ 的上限为 268,435,455 点。超出该界限的云、别名输入或者最坏输出长度无法表示的调用都走普通成员。[点云读写约定](../../../../../.agents/skills/pcl-workbench-implementation/references/point-access.md)

## 读出一批坐标并计算掩码

两个向量助手都从 `old_size = clipped.size()` 开始，调整输出长度到 `old_size + n` 并取得首个可写地址。子集助手在扩容前额外核对 `n <= clipped.max_size() - old_size`。`i` 记录已经访问的项数，`kept` 记录实际追加量，循环按剩余项数设置 `vl`。板卡的向量寄存器宽 256 位，`e32,m2` 每批最多包含 16 个单精度值。[^current]

### 整云的跨步加载

```cpp
const std::size_t vl = __riscv_vsetvl_e32m2 (n - i);
const auto* chunk = base + i * sizeof (PointT);
vfloat32m2_t vx;
vfloat32m2_t vy;
vfloat32m2_t vz;
pcl::rvv_load::strided_load3_f32m2<sizeof (PointT),
                                   pcl::rvv::XYZMembers<PointT>::offsets[0],
                                   pcl::rvv::XYZMembers<PointT>::offsets[1],
                                   pcl::rvv::XYZMembers<PointT>::offsets[2]> (chunk, vl, vx, vy, vz);
```

整云的 `n` 是云点数。以 257 点为例，第二批从 `i=16` 开始读取点 16 至 31。该构建的 PointXYZ 步长为 16 字节，坐标偏移为 0、4、8。相邻 XYZ 由 `vlsseg3e32.v` 一次跨步分段加载到 `vx`、`vy`、`vz`，第二批位置 1 对应原点号 17，从相对 `base` 的 272、276、280 字节处读取 `(2, 1, 0)`。[^hotspot]

逐字段读取的实现直接调用 `strided_load3_fields_f32m2`，每批分三次读。按布局读取的整云实现调用 `strided_load3_f32m2`，由公共助手在编译期判断 XYZ 是否相邻。坐标偏移为 4、8、12 字节的点型从 x 起合读，偏移为 4、12、20 字节时分别读三字段。[^layout]

### 显式索引的收集加载

子集的 `n` 是列表长度。PCL 原生长索引用例在 65 点云上将 `{64, 2, 1, 64}` 重复 33 次，形成 132 项。平面系数为 `(1, 0, 0, 0)`，点 1 位于平面上，点 64 位于正侧，点 2 位于负侧。[^native]

```cpp
const vint32m2_t source = __riscv_vle32_v_i32m2 (source_indices + i, vl);
const vuint32m2_t offsets = pcl::rvv::byte_offsets_u32m2<PointT> (
    __riscv_vreinterpret_v_i32m2_u32m2 (source), vl);
```

前四个列表位置的原下标分别是 64、2、1、64，记录偏移分别为 1024、32、16、1024 字节。`indexed_load3_f32m2` 采用 `XYZMembers<PointT>::offsets`，以这些偏移从云数组中加载 XYZ。该助手在坐标相邻时使用 `vluxseg3ei32.v`，有间隔时按三字段的实际偏移分别索引加载。两次访问点 64 都进入各自的向量位置。[^layout]<sup>,</sup>[^current]

### 同一判据形成保留掩码

```cpp
vfloat32m2_t distance = __riscv_vfmul_vf_f32m2 (vy, b, vl);
distance = __riscv_vfmacc_vf_f32m2 (distance, a, vx, vl);
distance = __riscv_vfmacc_vf_f32m2 (distance, c, vz, vl);
const vbool16_t keep = __riscv_vmfge_vf_f32m2_b16 (distance, neg_d, vl);
```

先算 `b*y`，再用两次融合乘加依次加入 `a*x` 和 `c*z`。对整云例的点 17，累加值依次为 −1、3、3，末句与 `neg_d=3` 做包含等号的比较，所以保留该点。目标 Release 的普通判据也按同样的顺序生成机器指令。[^current]<sup>,</sup>[^hotspot]

顺序会影响接近阈值的点。消去算例令 `a*x` 的精确乘积为 $1-2^{-46}$，令 `b*y=-1` 并取零阈值。先舍入 `a*x` 后与 −1 相加得到零，点被保留。先算 `b*y` 并融合加入 `a*x` 得到 $-2^{-46}$，点被排除。统一实际 Release 的融合次序后，整云及长度跨过 64 项门槛的子集均按相同的临界判据裁剪。[消去和边界用例](../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/test-command.md#平面与切换边界)

## 由掩码追加原下标

整云路径生成原云中的顺序点号。

```cpp
const vuint32m2_t local = __riscv_vid_v_u32m2 (vl);
const vuint32m2_t source = __riscv_vadd_vx_u32m2 (local, static_cast<std::uint32_t> (i), vl);
const vint32m2_t source_i32 = __riscv_vreinterpret_v_u32m2_i32m2 (source);
const vint32m2_t compact = __riscv_vcompress_vm_i32m2 (source_i32, keep, vl);
const std::size_t count = __riscv_vcpop_m_b16 (keep, vl);
__riscv_vse32_v_i32m2 (out + kept, compact, count);
```

`vid` 生成批内的 `0, 1, …, 15`，整云第二批加上 `i=16` 得到原点号 16 至 31。保留掩码压紧到 `17, 31`，`vcpop` 数到 2，将两项接到已有前缀 `{101, 17}` 之后，重复的 17 依旧保留。

子集路径直接压紧已经读取的原点号 `source`。

```cpp
const vint32m2_t compact = __riscv_vcompress_vm_i32m2 (source, keep, vl);
const std::size_t count = __riscv_vcpop_m_b16 (keep, vl);
__riscv_vse32_v_i32m2 (out + kept, compact, count);
```

长索引用例的四个列表元素 `{64, 2, 1, 64}` 形成保留掩码 `{true, false, true, true}`，压紧后得到 `{64, 1, 64}`。33 次重复访问共追加 99 个原点号，原有前缀 `{7, 1, 64}` 之后的完整输出长度为 102。指针 `out + kept` 由前几批真实命中数量推进，`i += vl` 由本批实际访问数推进，循环结束后缩减输出长度到 `old_size + kept`。[^current]<sup>,</sup>[^native]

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

第一个断言检查整云的旧前缀、跨批顺序和云末尾，第二个断言为短显式子集的普通回退。PCL 原生 `AppendsLongRepeatedSubset` 用 132 项子集检查向量分批和输入输出别名，`HonorsDerivedPointPredicate` 用 129 项列表验证派生类继续按 `y > 0` 判定。工作台专项补测 63、64、65、129、513 项列表及不同 XYZ 布局，逐项比较结果的长度、点号及其顺序。[^native] · [单项测试](../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/test-command.md) · [实板报告](report.md)

## 参考资料

[^api]: [PCL PlaneClipper3D 公开接口及源码](https://pointclouds.org/documentation/classpcl_1_1_plane_clipper3_d.html)
[^layout]: [点字段加载与点内布局](../../../common/rvv-point-kernel/tutorial.md#按地址关系选指令)
[^current]: [整云与索引子集分流、Standard 回退的补丁清单](../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/patch/README.md)
[^packed-test]: [未对齐点型的整云和显式子集用例](../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/test/src/case/test_packed_point_layout.cpp)
[^append-test]: [整云与显式子集追加用例](../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/test/src/case/test_append_order.cpp)
[^native]: [PCL 原生整云和长子集测试入口](../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/test-command.md#原生整云和子集追加)
[^hotspot]: [热点指令检查入口](../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/run-command.md#核对性能程序)
