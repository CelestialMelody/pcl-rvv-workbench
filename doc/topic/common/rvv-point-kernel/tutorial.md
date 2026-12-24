# 点字段读写的实现

- PCL 常用结构体数组（AoS）保存点云。`vector` 中相邻的是整条点记录，例如 `{x0,y0,z0,…}` 后面接 `{x1,y1,z1,…}`。点字段特征（traits）描述每个字段的类型及它在记录内的字节偏移。RVV 读出多个点后，将同一字段放到一个向量里。
- 本主题用同一批点比较逐字段和分段两种读写方法，并把它们封装为可以单独选择的辅助函数。选择时先看调用方怎样给出点地址，再看点内字段是否相邻。读写原语的测试和计时可作为调用方选择的依据。
- 执行入口见[主题命令](../../../../topic/common/rvv-point-kernel/doc/run-command.md)。四项读写基准见[成果报告](report.md#4-结果)。比较直接顺序、恒等与乱序索引时，可查[七型耗时图和比值图](report.md#直接顺序的七种点型)。

## 选点方式与字段读写

- 加载（load）从点数组提取坐标，写到三个连续的 x、y、z 数组。写回（store）从三个数组取坐标，写到点数组。测量任务 `BENCH` 同时指定读写方向和选点方式，例如 `strided_xyz_load` 是跨步加载，`indexed_xyz_load` 是索引加载。

### 跨步与索引怎样选点

- 以三个 `PointXYZI` 点为例。令 `S = sizeof(PointXYZI)`，一个向量块有三个活动通道，每个通道对应一个点。下表里的字节偏移从点数组基址开始算。

| 选点方式 | 三个通道的字节偏移 | 通道 0、1、2 对应的点 | 读到的 x 向量 |
| --- | --- | --- | --- |
| 跨步（strided） | `[0, S, 2S]` | 点 0、点 1、点 2 | `[x0, x1, x2]` |
| 索引（indexed） | `[2S, 0, S]` | 点 2、点 0、点 1 | `[x2, x0, x1]` |

- 跨步加载的点首地址相隔固定的 `S` 字节。本工作台用它遍历连续排列的点。索引加载从偏移数组读取每个通道要访问的地址增量，可以按指定顺序取点。表中用 `[2, 0, 1]` 示范重排。实际索引测量用预生成的排列遍历所有点[^bench-data]<sup>,</sup>[^indexed-load-bench]。

### 逐字段与分段怎样处理 xyz

- **逐字段（field-wise）。** 对同一批选中的点，先用一条 RVV 指令读出所有通道的 x，再分别读取 y、z。以跨步加载为例，三个字段各用一条 `vlse32`，从各自的字段地址按 `S` 跨步。
- **分段（segment）。** 一个段是同一个点内相邻的 x、y、z。以跨步加载为例，`vlsseg3e32` 从每个选中点的 x 地址同时加载三个字段，直接得到由 x、y、z 三个向量组成的元组。字段连续时两种方法得到的各向量相同[^strided-bench]。
- 上表的索引顺序同样可用逐字段或分段加载。两种实现共用 `[2S, 0, S]`，都得到 `[x2, x0, x1]` 及同顺序的 y、z 向量。写回时对应地分别写三个字段，或把三个向量合成元组后分段写入[^indexed-load-bench]<sup>,</sup>[^indexed-store-bench]。

### 按地址关系选指令

| 已知布局和访问 | 可用的加载指令 |
| --- | --- |
| 相邻点的 XYZ 紧挨着，每点恰好是 3 个 `float` | 单位步长分段 `vlseg3e32.v` |
| 相邻点按固定字节步长排列，XYZ 在各点内部相邻 | 跨步分段 `vlsseg3e32.v`，也可用三条 `vlse32.v` |
| 点号来自任意索引列表，XYZ 在各点内部相邻 | 索引分段 `vluxseg3ei32.v`，也可用三条 `vluxei32.v` |
| XYZ 分别存放在三个连续数组中 | 三条普通连续加载 `vle32.v` |

- `vlseg`、`vlsseg` 和 `vluxseg` 要求同一段内要读的字段相邻。逐字段方式可为每个字段指定基址，所以也能处理点内有间隔的字段。`vget` 从已读取的元组取出各字段向量。索引指令接收的是 **字节偏移**，传入点号前要乘记录大小。点号即使递增，有不等长的间隔也要按索引计算地址。[^rvv-memory]。
- 索引加载还有 `vloxei32.v` 和 `vloxseg3ei32.v`，它们按向量通道顺序发起内存访问。读取普通点云时，`vlux*` 也会把数据放回各自索引对应的通道，后续可按原索引次序处理。若调用方已经知道索引的步长固定，可直接用跨步加载。[^rvv-memory]。
- 还可一次多读几个字段。例如每条记录恰好由四个可读取的 32 位字段组成时，可用 `vlseg4e32.v` 再取前三个坐标。记录更宽时，可以用跨步分段读取其中相邻的字段。另一种办法是用 `vle32.v` 连读可安全访问的一批数据，再以 `vrgather.vv` 在寄存器内取出所需位置。普通 C++ 的跨步基线中也观测到编译器生成 `vlseg8e32.v`。本主题的独立对照集中在三次逐字段访问与一次分段访问。[^rvv-memory]。[反汇编与实板结果](report.md#2-实现与验证方法)

## 本地用例与被测实现

- 主题 Makefile 将 `test/src/case/` 下的具名用例和独立的 `compile_api.cpp` 编入测试驱动 `test_point_kernel`。用例共享 `point_data.hpp` 的数据和读回函数，被测原语通过补丁生成在 `pcl-overlay/common/include/pcl/`。安装的 PCL 提供生成配置，GoogleTest 提供驱动入口[^topic-make]<sup>,</sup>[^point-data]。[点字段候选补丁](../../../../topic/common/rvv-point-kernel/patch/README.md)
- 两个构建侧分别取消定义或启用 `__RVV10__`。测试筛选决定 QEMU（指令集模拟器）实际运行的用例。构建条件与指令归属可从编译记录和二进制反汇编回查[^topic-make]<sup>,</sup>[^testing-policy]。

## 点字段特征的命名与选用

用点号取一行记录，再从这一行取字段。第二步要先看普通代码读的是注册字段、成员、数组还是访问函数。下面的类型来自 PCL 的 [rvv_point_traits.h](../../../../topic/common/rvv-point-kernel/patch/v1/rvv_point_traits.h.patch)。关闭项目宏也能检查布局。

### 从标签到成员

`Fields<PointT, Tags...>` 按标签顺序给出字节偏移。`XYZFields` 和 `NormalFields` 省去常用的标签列表。以下代码使用同一套接口检查坐标、独立法线云和缺字段的点型。

```cpp
using T = pcl::PointXYZI;
using A = pcl::rvv::Fields<T, pcl::fields::x, pcl::fields::y, pcl::fields::z>;
using B = pcl::rvv::XYZFields<T>;
static_assert(std::is_same_v<A, B>);
static_assert(B::alignedF32 && B::consecutiveF32);
static_assert(pcl::rvv::NormalFields<pcl::Normal>::alignedF32);
static_assert(!pcl::rvv::XYZFields<pcl::PointXY>::alignedF32);
```

| 要核对的问题 | 编译期结果 |
| --- | --- |
| 每个标签都注册为一个单精度分量吗 | `allF32` |
| 每项在记录内的字节位置是多少 | `offsets[0]`、`offsets[1]` 等 |
| 记录和字段满足对齐及布局条件吗 | `alignedF32` |
| 单精度字段按请求顺序依次相邻吗 | `consecutiveF32` |

对已有注册的点型，先查标签是否齐全。缺少任意标签时，布尔判断为假，没有可用的偏移数组。`alignedF32` 检查底层注册类型（POD）是否具有标准布局、与实际记录是否等大，以及实际记录的标准布局、对齐、步长和字段偏移。`podAlignedF32` 保留底层布局与对齐要求，允许整云跨步 LLS 沿用等大的非标准布局包装类型。索引读写要求实际记录也满足标准布局。

[紧凑记录](../../../../topic/common/rvv-point-kernel/test/src/compile_api.cpp)的三个单精度坐标位于 1、5、9 字节，步长 13 字节。`consecutiveF32` 为真，`alignedF32` 为假。逐字段读取也要求合法对齐。对于偏移 0、8、12 的对齐记录，两个判断正好相反，逐字段读取可跳过空隙。

[注册别名用例](../../../../topic/sample_consensus/plane/count-within-distance/test/src/case/test_member_offsets.cpp)把另一个成员 `registered_x` 注册为标签 `pcl::fields::x`。直接成员通过 `pcl::rvv::XYZMembers<T>` 取得类型和偏移，这条路径不查询注册表。

```text
记录内偏移       0     4     8    12     16
实际存储        [x]   [y]   [z]   [w]   [registered_x]
普通代码 p.x     ↑                          ↑
注册标签 fields::x ─────────────────────────┘

XYZMembers<T>::offsets    [ 0, 4, 8]    对齐，依次相邻
XYZFields<T>::offsets     [16, 4, 8]    对齐，顺序不同
```

取 `x = 0.125`、`registered_x = 100`，平面为 x = 0，阈值为 0.25。普通平面用成员值会把该点计为内点，按注册标签取值则会漏掉它。换成三次逐字段读取仍然会读错。普通平面在进入向量分支前逐项核对两组偏移。裁剪只用成员，未注册点型也能使用。

```text
普通入口怎样读点
├─ 注册标签 → Fields 取注册类型和偏移 ─┐
├─ 具名成员 → XYZMembers 取成员和偏移 ─┴→ 检查对齐 → 判断连续性 → 选择指令
└─ 数组或函数 → 保留原取值约定，单独核对等价条件
```

整云变换直接操作 `data[0..3]`。球模型的 `getVector3fMap()` 与注册坐标须表示同一个点。布局检查无法验证自定义访问函数的返回值。[自定义点型的约定](../../../../.agents/skills/pcl-workbench-implementation/references/point-access.md#从普通实现确定取值)

### 点号与字节偏移

本次目标配置的 `PointXYZI` 占 32 字节。有效点号为 `[3,0,2,3]` 时，点 3 出现两次。每个活动通道都要保留相应的结果。

```text
点号                     0          1          2          3
记录起点（字节）         0         32         64         96
点数组                [记录 0]   [记录 1]   [记录 2]   [记录 3]
                                                        x    y    z
相对数组起点                                           96  100  104

点号向量                   [  3, 0,  2,   3]
乘 sizeof(PointXYZI)       × 32
记录起点偏移               [ 96, 0, 64,  96]
加 y 的字段偏移            + 4
y 相对数组起点             [100, 4, 68, 100]
```

`pcl::rvv::byte_offsets_u32m2<T>(ids, vl)` 只把本批 `vl` 个有效点号换算为记录起点偏移。`u32` 表示每个偏移用 32 位无符号数保存，`m2` 表示向量寄存器分组。字段偏移可以加在基址上。两片云即便共用点号，也要按各自的记录大小换算。[法线平面计数](../../sample_consensus/normal-plane/count-within-distance/tutorial.md#共用索引分别算字节偏移)

下面的函数演示一个批次。调用方已保证点号合法，`vl` 由 `__riscv_vsetvl_e32m2` 确定。实际循环把整云范围检查放在循环前，只有返回真时才使用输出向量。

```cpp
#include <pcl/rvv_point_load.h>
#ifdef __RVV10__
template <typename T>
bool readXYZ(const T* base, std::size_t count, vuint32m2_t ids, std::size_t vl,
             vfloat32m2_t& x, vfloat32m2_t& y, vfloat32m2_t& z)
{
  using F = pcl::rvv::XYZFields<T>;
  static_assert(F::alignedF32);
  if (!pcl::rvv::offsetsFitU32<T>(count))
    return false;
  const auto bytes = pcl::rvv::byte_offsets_u32m2<T>(ids, vl);
  pcl::rvv_load::indexed_load3_f32m2<T, F::offsets[0], F::offsets[1], F::offsets[2]>(
      reinterpret_cast<const std::uint8_t*>(base), bytes, vl, x, y, z);
  return true;
}
#endif
```

### 合法点号也可能溢出

[宽记录用例](../../../../topic/sample_consensus/plane/count-within-distance/test/src/case/test_offset_limit.cpp)让每条记录占 1 MiB。原云共 4,097 点，点号 4,096 合法。

```text
4,096 × 1,048,576 = 4,294,967,296 = 2^32 字节
                    ├─ 32 位乘法保留低 32 位 → 0 → 错读第 0 点
                    └─ 先扩宽再乘 → 4,294,967,296 → 末点
```

第 0 点的 z 是 0.5，末点是 0.125。对平面 z = 0、阈值 0.25，列表 `[4096,0,4096,4096]` 应计入三项。偏移回绕会得到零项。乘完再扩宽无法找回丢失的高位。

`offsetsFitU32<T>(cloud.size())` 以原云点数不超过 `UINT32_MAX / sizeof(T)` 为条件。这里上限是 4,095 点。4,096 点的最后一个起点仍可表示，保守判断会提前回退。仅检查四项列表的长度无法保护大点号。该判断不校验单个点号，也不扫描列表寻找最大值。

```text
每一侧如何定位记录
├─ 点号索引 → 检查原云点数 → 超限走普通实现
│                           → 通过后换算 U32 字节偏移
└─ 连续跨步 → 用 size_t 定位批次起点 → 按记录大小前进
```

点到平面 LLS 的整云重载两侧都跨步。源侧索引重载只检查源云，对应表和双侧索引分别检查两云。普通平面仍保留入口的原云范围保护。改变偏移位宽或额外扫描索引会改变完整调用的成本，需单独测量。[四个重载的取数](../../registration/point-to-plane-lls/estimate-rigid-transformation/tutorial.md#按字段加载并形成一批行)

## 可区分字段的点数组

- `makePoints()` 用点编号决定整数部分，用不同的小数偏移区分字段。若读错字段或相邻点，输出值会改变[^point-data]。

~~~cpp
  for (std::size_t i = 0; i < count; ++i) {
    points[i].x = static_cast<float>(i);
    points[i].y = static_cast<float>(i) + 0.25f;
    points[i].z = static_cast<float>(i) + 0.5f;
    points[i].intensity = static_cast<float>(i) + 0.75f;
  }
~~~

- 下标为 3 的点依次含有 3、3.25、3.5 和 3.75。读回向量时，`readVector()` 用基础存储指令生成普通数组，测试再同原始成员或独立公式比较[^point-data]。

## 跨步加载与动态向量长度

- 点云采用 AoS（结构体数组）。相邻点的同一字段相隔 `sizeof(PointXYZI)` 字节，字段在点内的位置由 `offsetof` 给出。以下摘录三字段跨步加载循环的取数部分，其中 `i` 为块起点[^strided-load]。

~~~cpp
  for (std::size_t i = 0; i < count;) {
    const std::size_t vl = __riscv_vsetvl_e32m2(count - i);
    vfloat32m2_t vx, vy, vz;
    pcl::rvv_load::strided_load3_f32m2<sizeof(pcl::PointXYZI), kX, kY, kZ>(
        base + i * sizeof(pcl::PointXYZI), vl, vx, vy, vz);
~~~

- 通道 `lane` 对应 `points[i + lane]`。首块的通道 3 应读出同一个点的 3、3.25 和 3.5。用例读回并比较三个向量，再按实际返回的 `vl` 递增 `i`[^strided-load]。
- 补丁生成的 `common/include/pcl/impl/rvv_point_load.hpp` 中，`strided_load3_f32m2()` 先检查三个偏移按 `float` 对齐。相邻字段各差一个 `sizeof(float)` 时从 x 地址调用分段加载，其余布局分别从 `base + kX`、`base + kY`、`base + kZ` 跨步读取。[生成规则](../../../mirror/mk/pcl-overlay.mk.md)
- 以下摘录分段帮助函数 `strided_load3_seg_f32m2()` 的取数部分。用点大小作为段间步长。元组的第 0、1、2 项分别给出所有活动通道的 x、y、z。

~~~cpp
  const vfloat32m2x3_t v_xyz =
      __riscv_vlsseg3e32_v_f32m2x3(seg_base, static_cast<ptrdiff_t>(kStrideBytes), vl);
  vx = __riscv_vget_v_f32m2x3_f32m2(v_xyz, 0);
  vy = __riscv_vget_v_f32m2x3_f32m2(v_xyz, 1);
  vz = __riscv_vget_v_f32m2x3_f32m2(v_xyz, 2);
~~~

- 默认模拟器配置的向量寄存器位宽为 256 位。`e32m2` 用两个寄存器组成一组，每个元素 32 位，最多容纳 16 个元素。64 点的加载用例跨多个满块，37 点的索引用例覆盖部分长度块[^topic-defaults]<sup>,</sup>[^indexed-store]。

### 按后续计算选择 m1 或 m2

点到平面最小二乘用单精度建行，再把每个通道的贡献加进双精度累加器。在 256 位向量配置下，`e32,m1` 一次最多放 8 个坐标，扩宽后的 `e64,m2` 刚好也放 8 个数。两边通道一一对应，所以源点和目标点调用 `strided_load3_f32m1`，批长取自 `__riscv_vsetvl_e32m1`。[整云调用](../../registration/point-to-plane-lls/estimate-rigid-transformation/tutorial.md#按字段加载并形成一批行)

两个跨步入口都接收本批第一条记录的地址。假设步长为 20 字节，偏移为 4、8、12，分段指令从基址加 4 开始。若请求 4、12、16 或 12、8、4，函数按给定顺序分别取三列。即使三个字段在内存中相邻，倒序请求也要逐字段读取。[m1 的三组断言](../../../mirror/topic/common/rvv-point-kernel/test/src/case/test_strided_load3_m1.cpp.md)

## 索引加载的字节偏移

索引向量决定每个通道从哪条点记录读取，模板中的三个偏移决定取这条记录的哪些字段。点号可以跳跃或重复。只要同一条记录中的三个字段按请求顺序紧挨着，就可以用一条分段指令取出它们。

| 入口 | 选择条件 | 典型指令 |
| --- | --- | --- |
| `indexed_load3_f32m2` | 编译期比较三项字节偏移，连续时选分段，其余选逐字段 | 下列两种之一 |
| `indexed_load3_seg_f32m2` | 调用方已保证连续，传入首字段地址 | 一条 `vluxseg3ei32.v` |
| `indexed_load3_fields_f32m2` | 固定逐字段，传入记录基址和三个偏移 | 三条 `vluxei32.v` |

例如，记录前有一个四字节标签时，偏移 4、8、12 仍然连续。分段基址要加 4，否则第一列会读到标签。若偏移是 4、12、16，则需跳过偏移 8 处的字段。同样的判断适用于法线。通用入口和跨步入口都使用编译期条件，不按点数或索引顺序在循环内切换。[加载实现](../../../../topic/common/rvv-point-kernel/patch/v1/rvv_point_load.hpp.patch)

~~~cpp
if constexpr (pcl::rvv::detail::consecutive(
                  std::array{kXOff, kYOff, kZOff})) {
  const auto* seg_base = reinterpret_cast<const float*>(base_u8 + kXOff);
  indexed_load3_seg_f32m2(seg_base, v_off_bytes, vl, vx, vy, vz);
}
else {
  indexed_load3_fields_f32m2<T, kXOff, kYOff, kZOff>(
      base_u8, v_off_bytes, vl, vx, vy, vz);
}
~~~

逐字段入口中的三个 `gather_load_f32m2()` 共享同一偏移向量，各自加上字段偏移。

~~~cpp
  vx = gather_load_f32m2<T, kXOff>(base_u8, v_off_bytes, vl);
  vy = gather_load_f32m2<T, kYOff>(base_u8, v_off_bytes, vl);
  vz = gather_load_f32m2<T, kZOff>(base_u8, v_off_bytes, vl);
~~~

- 设 $B$ 为点数组基址，$O_j$ 为 `v_off_bytes` 的第 $j$ 项，$F$ 为字段在这条点记录内的偏移。三者都按字节计，读取地址为 $B+O_j+F$。例如 $O_j=3\times\operatorname{sizeof}(\texttt{PointXYZI})$ 时，加上 `kXOff`、`kYOff`、`kZOff` 分别读到点 3 的三个坐标。索引加载测试把块内的点按反序交给通用入口，再逐通道检查结果[^indexed-load]。
- `bench_indexed_xyz_load.cpp` 的两个显式版本先读取同一组偏移。`extract_xyz<false>()` 调逐字段帮助函数，`extract_xyz<true>()` 直接调 `indexed_load3_seg_f32m2()`，用 `vluxseg3ei32` 取三字段元组。随后两者用相同的三次连续写出保存结果[^indexed-load-bench]。

### 按字段标签选择读取指令

[按标签加载用例](../../../../topic/common/rvv-point-kernel/test/src/case/test_indexed_load3.cpp)用 `Fields` 将三个字段标签转换为按请求顺序排列的偏移。`alignedF32` 确认记录和字段可按单精度读取，`pcl::rvv_load::indexed_load3_f32m2` 再按实际间距选取指令。只读取坐标时，可以像[给定角度的法线平面计数](../../../../topic/sample_consensus/normal-plane/count-within-distance/perf/src/bench_precomputed_angle.cpp)一样用 `XYZFields` 取得同一组偏移。[字段组检查](../../../../topic/common/rvv-point-kernel/patch/README.md#字段特征与读写入口)

```cpp
  using Layout = pcl::rvv::Fields<PointT, Field0, Field1, Field2>;
  static_assert(Layout::alignedF32);
  pcl::rvv_load::indexed_load3_f32m2<
      PointT, Layout::offsets[0], Layout::offsets[1], Layout::offsets[2]>(
      reinterpret_cast<const std::uint8_t*>(points), offsets, vl, v0, v1, v2);
```

- 用 `[1,0,1]` 读取点型 `{x,gap,y,z}` 时，每个通道按点内偏移 0、8、12 读出 XYZ，跳过中间的填充值。相同的索引读 `pcl::Normal` 的三个连续法线字段时，编译器选用分段加载。两次都逐通道核对返回值。[单项命令](../../../../topic/common/rvv-point-kernel/doc/test-command.md#三字段加载与写回)

### 连续字段何时仍可选逐字段加载

Jupiter 上的独立测试中，跨步加载有 11/11 档分段更快，索引加载有 7/11 档分段更快。索引加载在 131,072 到 1,048,576 点的四档由逐字段胜出。这四档的结论只适用于已测的点型、索引分布和循环。[独立加载对照](report.md#5-讨论与结论) · [公共入口复核](report.md#五处调用改用公共入口后的复核)

布局只决定分段访问是否可行。算法还要保留哪些中间量，会影响连续寄存器组的分配。法线平面计数曾在只改法线加载时多出三次向量寄存器组的栈保存和三次读回。用标量平面系数做点积后，这组栈访问消失。[完整计数对照](../../sample_consensus/normal-plane/count-within-distance/report.md#字段读取方式的选择)

新调用可先用通用入口。若准备固定使用逐字段加载，先用相同点型和索引替换为显式入口，检查最终循环的加载指令和栈访问，再在同一块板上按轮比较完整函数。测量程序保留两个显式入口，便于独立复验。

## 跨步写回与三字段元组

- 跨步写回使用副本中的 `common/include/pcl/impl/rvv_point_store.hpp`。`strided_store3_f32m2()` 根据相邻字段偏移在编译期选择分段或逐字段存储。三、四字段跨步写回都接收 `std::uint8_t*`，传入只读基址会在编译期报错。两种写回和加载共用按请求顺序检查连续性的函数。
- 以下是 `strided_store3_seg_f32m2()` 的写出部分。与从元组拆出三个列向量的加载过程对应，写回先把三个输入向量放入元组，再以点大小为步长写入各点连续的 x、y、z。

~~~cpp
  vfloat32m2x3_t vt = __riscv_vset_v_f32m2_f32m2x3(__riscv_vundefined_f32m2x3(), 0, vx);
  vt = __riscv_vset_v_f32m2_f32m2x3(vt, 1, vy);
  vt = __riscv_vset_v_f32m2_f32m2x3(vt, 2, vz);
  __riscv_vssseg3e32_v_f32m2x3(seg_base, static_cast<ptrdiff_t>(kStrideBytes), vt, vl);
~~~

- 字段间有间隔的布局用 `strided_store3_fields_f32m2()`，先取得三个字段起始地址，再分别按点大小跨步写入。跨步存储用例给三个向量设置 1000、2000、3000，逐点检查。回到点 3，三个坐标应为这些新值，强度仍为 3.75[^strided-store]。

## 索引写回的逐通道映射

- `test_indexed_store3.cpp` 把目标点编号设为 `i + vl - 1 - lane`。读写共用的 `pcl::rvv::byte_offsets_u32m2()` 用下列语句把点编号转为字节偏移。首块 `i=0`、`vl=16` 时，通道 0 写点 15，通道 15 写点 0[^indexed-store]。

~~~cpp
  return __riscv_vmul_vx_u32m2(ids, sizeof(PointT), vl);
~~~

- `scatter_store3_f32m2()` 同样按字段是否连续分流。分段路径把三个向量装入元组，用 `vsuxseg3ei32` 按字节偏移写各点。逐字段路径共用这组偏移，三个字段各走一次 `vsuxei32`。用例和性能程序均采用互异的目标编号，从而每个目标点在一次遍历中由一个输入位置写入[^indexed-store]<sup>,</sup>[^bench-data]。
- 以下是该用例写回后的断言。首块通道 0 应把 x=1000 写到点 15，该点的强度仍应为 15.75。x、y、z 的不同基值能发现通道或字段混淆[^indexed-store]。

~~~cpp
    for (std::size_t lane = 0; lane < vl; ++lane) {
      const std::size_t point = i + vl - 1 - lane;
      EXPECT_FLOAT_EQ(points[point].x, 1000.0f + static_cast<float>(i + lane));
      EXPECT_FLOAT_EQ(points[point].y, 2000.0f + static_cast<float>(i + lane));
      EXPECT_FLOAT_EQ(points[point].z, 3000.0f + static_cast<float>(i + lane));
      EXPECT_FLOAT_EQ(points[point].intensity, static_cast<float>(point) + 0.75f);
    }
~~~

## 运行范围与编译合同

- 两项字段特征测试检查点内字段偏移和原云点数的 U32 保守上限，由两种构建执行。显式侧另外验证三、四字段读写、字段标签、法线、连续数组和掩码。掩码用例选中块内奇数通道，检查写入值和其余位置的原值[^topic-make]<sup>,</sup>[^masked-store]。
- `compile_api.cpp` 的 19 项 `static_assert` 随两个模式检查代表类型的字段和布局，包括字段已注册但偏移未对齐的紧凑点型。启用 RVV 时还实例化字段、加载及存储模板[^compile-api]。[按行为查测试及筛选](../../../../topic/common/rvv-point-kernel/doc/test-command.md) · [逐源编译与日志](../../topic-make/build.md)

## 性能程序的三种方法

- 每个 `BENCH` 选择下表的一行。该任务内比较允许编译器自动向量化的普通 C++ 基线、显式逐字段和显式分段，三种方法使用同一输入和结果判定[^bench-data]<sup>,</sup>[^bench-entry]。
- 四个程序共用计时驱动和数据构造。索引程序在计时区间内读取预生成的 32 位字节偏移。生成点号时用与点数互素的步长取模，使一次遍历访问每个点一遍[^bench-data]。

| 测量任务（`BENCH`） | 访问方式 | RVV 逐字段 | RVV 分段 |
| --- | --- | --- | --- |
| `strided_xyz_load` | 跨步加载 | `vlse32` | `vlsseg3e32` |
| `indexed_xyz_load` | 索引加载 | `vluxei32` | `vluxseg3ei32` |
| `strided_xyz_store` | 跨步写回 | `vsse32` | `vssseg3e32` |
| `indexed_xyz_store` | 索引写回 | `vsuxei32` | `vsuxseg3ei32` |

- 跨步加载程序的三个被测函数为 `load_xyz_auto`、`load_xyz_fields` 和 `load_xyz_segment`。两个显式函数调用同一个 `extract_xyz()`，由模板参数选择逐字段或分段指令。下面是两条路径共用的写出步骤[^strided-bench]。

~~~cpp
    __riscv_vse32_v_f32m2(x + i, vx, vl);
    __riscv_vse32_v_f32m2(y + i, vy, vl);
    __riscv_vse32_v_f32m2(z + i, vz, vl);
    i += vl;
~~~

- 跨步存储的两个显式方法在 `write_xyz()` 中连续读取相同的 x、y、z 三个数组，再分别调用 PCL 的逐字段或分段写帮助函数。索引存储增加偏移向量的读取，点号与写入值的对应关系由同一组输入确定[^strided-store-bench]<sup>,</sup>[^indexed-store-bench]。
- 性能输入的点 3 含有 3.25、−3.5、3.75，跨步加载应把三者写到对应数组的下标 3。加载检查坐标和数组首尾的哨兵值。存储还核对强度和齐次坐标，以发现目标字段之外的写入[^bench-data]。

## 从样本到图

1. 主机用 `perf/config/sampling.mk` 和当次参数写入采样计划。板端绑定到同一核心执行方法，轮换每轮的先后次序。实际向量位宽来自板端程序对 `vlenb` 的读数[^board-workflow]<sup>,</sup>[^board-worker]。
2. `measure()` 准备输入、预热、检查并重置输出后计时。下列语句包住 `iterations` 次调用，范围包括热函数调用、取数、地址计算和写出。计时后检查输出，成功才返回包含总纳秒数的一行样本[^bench-entry]。

   ~~~cpp
   const auto elapsed = timer.elapsed_ns(iterations, [&] { data.run(method.kernel); });
   ~~~

3. 主机校验并追加到 `sample.jsonl`。汇总按规模和遍数分组，再按轮号配对。覆盖完整计划后，主机保存 `summary.json`、`report.txt`，将 `context.json` 标记为 `complete`[^board-workflow]<sup>,</sup>[^sample-format]。
4. 离线入口从原始样本复算并核对保存的汇总。终端使用当前报告文案重印。绘图按当前图配置换算耗时单位和误差棒，从同一组点值生成论文版和详版[^board-workflow]<sup>,</sup>[^plot-code]。[图配置与统计](../../../config/benchmark-plot.md#图版与统计) · [报告与重绘](../../../../topic/common/rvv-point-kernel/doc/run-command.md#板卡测量报告与图)

## 参考资料

[^point-data]: [测试点数据与向量读回函数](../../../../topic/common/rvv-point-kernel/test/include/point_data.hpp)
[^strided-load]: [三字段跨步加载用例及逐字段断言](../../../../topic/common/rvv-point-kernel/test/src/case/test_strided_load3.cpp)
[^indexed-load]: [三字段索引加载用例与反向点号](../../../../topic/common/rvv-point-kernel/test/src/case/test_indexed_load3.cpp)
[^strided-store]: [三字段跨步写回和强度检查](../../../../topic/common/rvv-point-kernel/test/src/case/test_strided_store3.cpp)
[^indexed-store]: [反向索引写回和非目标字段检查](../../../../topic/common/rvv-point-kernel/test/src/case/test_indexed_store3.cpp)
[^topic-make]: [主题构建模式、测试驱动和筛选](../../../../topic/common/rvv-point-kernel/Makefile)
[^compile-api]: [编译期字段合同和模板实例化](../../../../topic/common/rvv-point-kernel/test/src/compile_api.cpp)
[^testing-policy]: [主题构建模式与基线](../../../../.agents/skills/pcl-workbench-validation/SKILL.md#编译模式与基线)
[^topic-defaults]: [模拟器默认向量位宽](../../../../config/default.mk)
[^masked-store]: [掩码写回与未选择位置检查](../../../../topic/common/rvv-point-kernel/test/src/case/test_masked_store.cpp)
[^bench-data]: [性能输入、偏移、写回和哨兵校验](../../../../topic/common/rvv-point-kernel/perf/include/xyz_data.hpp)
[^strided-bench]: [跨步加载的普通、逐字段和分段函数](../../../../topic/common/rvv-point-kernel/perf/src/bench_strided_xyz_load.cpp)
[^indexed-load-bench]: [索引加载的字节偏移和两个显式路径](../../../../topic/common/rvv-point-kernel/perf/src/bench_indexed_xyz_load.cpp)
[^strided-store-bench]: [跨步存储的读入与写出](../../../../topic/common/rvv-point-kernel/perf/src/bench_strided_xyz_store.cpp)
[^indexed-store-bench]: [索引存储的偏移向量与离散写回](../../../../topic/common/rvv-point-kernel/perf/src/bench_indexed_xyz_store.cpp)
[^bench-entry]: [预热、计时和逐样本检查](../../../../topic/common/rvv-point-kernel/perf/include/xyz_bench.hpp)
[^board-workflow]: [主机采样计划、数据保存和离线复核](../../../../topic/common/rvv-point-kernel/perf/util/workflow.py)
[^board-worker]: [核心绑定、方法执行和向量位宽读取](../../../../util/lib/python/perf/board_worker.py)
[^sample-format]: [每点耗时和同轮配对统计](../../../output/perf.md)
[^plot-code]: [点字段图的指标换算和共用绘图入口](../../../mirror/topic/common/rvv-point-kernel/perf/util/presentation.py.md)
[^rvv-memory]: [RISC-V 向量加载的寻址方式、索引顺序与分段加载](https://docs.riscv.org/reference/isa/v20240411/unpriv/v-st-ext.html)
