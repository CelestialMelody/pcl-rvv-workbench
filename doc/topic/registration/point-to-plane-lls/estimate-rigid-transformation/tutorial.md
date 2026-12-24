# 整云与索引配对的点到平面最小二乘

## 两次扫描怎样对齐

假设从两个位置扫描同一件物体，已经找出了两次扫描中相互对应的点。现在希望把第一片点云整体移动、转动，让它尽量贴合第二片点云的表面。这个函数估计的就是从源点云到目标点云的变换。

想象目标点在桌面上。沿桌面移动一点，点到桌面的距离仍为零。沿垂直桌面的方向移动，距离才会变化。这个垂直方向叫作法线。每个目标点和它的法线定义一个局部平面，函数关心的是变换后的源点沿法线方向还差多少。

仅靠桌面难以确定沿桌面的平移。利用朝向和位置不同的多组点对，才有机会同时确定三个转角和三个平移量。点到平面线性最小二乘（LLS）在转角较小时，把每对点的要求近似成一行线性方程，求出让各行误差的平方和尽量小的变换。

下面用同一组输入跟踪四步。第一对点的源坐标是 `(0,1,0)`，目标坐标是 `(0,1,1/4)`，目标法线沿 z 轴。完整用例的预期结果是沿 z 轴平移 `1/4`，旋转为零[^six-pairs]。

1. **配对和过滤。** 读取同一下标的源点、目标点和目标法线，跳过参与计算的字段含非有限值的点对。
2. **建行。** 把每对点沿法线的偏差写成一行约束，第一对要求绕 x 的小转角与 z 平移之和为 `1/4`。
3. **累加。** 把所有有效行的贡献汇入一个六行六列的矩阵和一个六项向量。
4. **求解。** 求出三个转角与三个平移量，再组装为调用者收到的变换矩阵。

建行决定每一对点提供什么数，累加决定怎样把这些数加到一起。这两步可以分别选择精度。如果建行时已把一个非零的偏差舍入成零，后续用双精度累加也无法恢复它。[单精度建行与双精度累加的取舍](deferred/row-precision.md)

## 从普通整云入口读起

调用 `estimateRigidTransformation(source, target, matrix)` 时，源云和目标云已经配对。下标 $i$ 的源点 $p$ 对应同下标的目标点 $q$，目标法线 $n$ 给出目标点处平面的方向。输出是把源坐标变换到目标坐标系的 $4\times4$ 矩阵。公开入口先比较两片云的点数。尺寸相等时，以下两个迭代器从各自第一个点开始同步前进。尺寸不等时，入口报错并保留调用者给的矩阵[^pcl-api]<sup>,</sup>[^ordinary]。

```cpp
ConstCloudIterator<PointSource> source_it(cloud_src);
ConstCloudIterator<PointTarget> target_it(cloud_tgt);
estimateRigidTransformation(source_it, target_it, transformation_matrix);
```

普通循环调用 `accumulatePointToPlaneLLSPair`，逐对检查两侧的三个坐标和目标的三个法线分量。任一字段非有限时，助手直接返回，外层循环把两个迭代器都推进一位。这样，即使某个源点先遇到 NaN（非数），随后的源点依然与它原有的目标点配对。点云的 `is_dense` 标记不改变这九项检查[^ordinary]。

```cpp
if (!std::isfinite(source_it->x) || !std::isfinite(source_it->y) ||
    !std::isfinite(source_it->z) || !std::isfinite(target_it->x) ||
    !std::isfinite(target_it->y) || !std::isfinite(target_it->z) ||
    !std::isfinite(target_it->normal_x) || !std::isfinite(target_it->normal_y) ||
    !std::isfinite(target_it->normal_z))
  return;
```

## 六条约束如何得到矩阵

把转角近似为小量 $\omega=(\alpha,\beta,\gamma)$，把平移记作 $t$。一阶近似下，源点变到 $p+\omega\times p+t$。沿目标法线投影后，希望它与 $q$ 的距离接近零。于是得到一条线性方程

$$(p\times n)\cdot\omega+n\cdot t=n\cdot(q-p).$$

记 $r=(a,b,c,n_x,n_y,n_z)^\mathsf{T}$，前三项是 $p\times n$，右侧标量记作 $d$。$A$ 的每行是 $r^\mathsf{T}$，右端数据 $b_\mathrm{rhs}$ 的对应项是 $d$。普通循环逐对给系数矩阵 $H=A^\mathsf{T}A$ 加 $rr^\mathsf{T}$，给右端向量 $g=A^\mathsf{T}b_\mathrm{rhs}$ 加 $rd$。

沿用这一对点来代入。取 $p=(0,1,0)$、$q=(0,1,1/4)$、$n=(0,0,1)$。得到 $r=(1,0,0,0,0,1)^\mathsf{T}$，$d=1/4$。普通源码中 `a` 是 `nz * sy - ny * sz`，结果为 1。以下六行把第一列的外积项存入下三角。以从 0 开始的行列编号计，`coeffRef(0)` 对应 $H_{00}$，`coeffRef(5)` 对应 $H_{50}$，本对点分别给它们加 1。法线项 $H_{55}$ 也加 1。右端的 $g_0$ 和 $g_5$ 各加 $1/4$[^ordinary]。

```cpp
ATA.coeffRef(0) += a * a;
ATA.coeffRef(1) += a * b;
ATA.coeffRef(2) += a * c;
ATA.coeffRef(3) += a * nx;
ATA.coeffRef(4) += a * ny;
ATA.coeffRef(5) += a * nz;
```

六约束用例把目标点设为 $q=p+(0,0,1/4)$，按下表补齐其他五对。每两条相邻约束的交叉项相互抵消，六条约束合起来给六个未知量各提供一个独立方向的约束[^six-pairs]。

| 源坐标 $p$ | 目标法线 $n$ | $r^\mathsf{T}$ | $d$ |
| --- | --- | --- | ---: |
| $(0,1,0)$ | $(0,0,1)$ | $(1,0,0,0,0,1)$ | $1/4$ |
| $(0,-1,0)$ | $(0,0,1)$ | $(-1,0,0,0,0,1)$ | $1/4$ |
| $(0,0,1)$ | $(1,0,0)$ | $(0,1,0,1,0,0)$ | $0$ |
| $(0,0,-1)$ | $(1,0,0)$ | $(0,-1,0,1,0,0)$ | $0$ |
| $(1,0,0)$ | $(0,1,0)$ | $(0,0,1,0,1,0)$ | $0$ |
| $(-1,0,0)$ | $(0,1,0)$ | $(0,0,-1,0,1,0)$ | $0$ |

一组有 $H=2I_6$、$g=(0,0,0,0,0,1/2)^\mathsf{T}$。用例重复 11 组，并在第一对后插入一对 `source[1].y = NaN`，所以公开入口收到 67 对，有效数为 66。最终 $H=22I_6$，$g$ 的最后一项是 $5.5$。解 $H^{-1}g$ 得到三个零转角、两个零平移和 $t_z=5.5/22=1/4$。普通实现先补齐对称矩阵，再按 $R_zR_yR_x$ 与平移组装结果[^ordinary]<sup>,</sup>[^six-pairs]。

## 从算式推导分块向量化

每对点的行系数和外积独立，只要把属于同一个方程元素的贡献相加。RISC-V 向量扩展（RVV）可以让一个通道处理一对点，用掩码把无效通道的系数清零，再按元素归约。$H$ 的 21 项与 $g$ 的 6 项共需 27 个部分和。如果同时保存它们，还需为坐标、法线、行系数和掩码留出寄存器。每块先按配对关系取点、过滤并生成七列。四组累加分别读取这些列，避免重新取点和建行。叉积和投影以单精度计算，再用扩宽乘加将外积和右端贡献加到双精度累加器，块末再用双精度归约[^ordinary]。

## 在公开入口分流

尺寸检查之后，`__RVV10__`（工作台显式 RVV 构建宏）让整云公开重载先尝试向量实现。编译时检查输出标量为 `float`，源点型有对齐且注册的单精度坐标，目标点型还须有符合布局的法线。运行时要求至少 64 对、每个单精度向量至多 64 个通道。整云重载用 `podAlignedF32` 核对源坐标、目标坐标和法线。两侧以 `std::size_t` 定位批次起点，按记录大小跨步加载。有效行计数也用 `std::size_t`。求解使用固定大小的正规方程，失败时普通迭代器直接遍历记录。整条路径都不使用 U32 索引字节偏移。这个 67 对用例在 256 位向量配置下满足这些条件[^ordinary]。

```cpp
if (detail::estimatePointToPlaneLLSFullCloudRVV<PointSource, PointTarget, Scalar>(
        cloud_src, cloud_tgt, transformation_matrix))
  return;
```

向量函数成功写出矩阵时，公开入口在这里返回。类型、尺寸或方程检查返回 `false` 时，继续执行同一入口中的两个普通整云迭代器。

### 三个索引入口如何找到同一对点

带法线的迭代最近点配准（ICP）默认关闭对称目标。在 `registration/include/pcl/registration/impl/icp.hpp` 中，估计器接收过滤后的对应关系表。普通迭代器先提取两列点号，各复制到自己的索引数组。向量入口按对应记录的步长读两列，距离字段不参与估计。

| 入口 | 源点号 | 目标点及法线点号 |
| --- | --- | --- |
| 整云 | `i` | `i` |
| 对应表 | `corrs[i].index_query` | `corrs[i].index_match` |
| 源侧索引 | `indices_src[i]` | `i` |
| 双侧索引 | `indices_src[i]` | `indices_tgt[i]` |

把前面的第一对点分别存到源云下标 5、目标云下标 2。两侧均用本次构建的 `PointNormal` 时，每条记录 48 字节，源起始偏移为 $5×48=240$ 字节，目标为 $2×48=96$ 字节。目标法线从偏移 112 字节读起。若相邻两条匹配的目标号都是 2，两个通道各自使用这条法线，分别贡献一行。

`loadPointToPlaneLLSPairIndices` 读取对应表时使用两条跨步加载指令，读取独立的索引列时使用连续加载。`byte_offsets_u32m2` 将点号乘以相应的记录大小。`indexed_load3_f32m2` 对相邻字段分段收集，字段有间隔时逐个收集。它只激活当前单倍寄存器组能处理的通道数，取低寄存器进入建行。仅源侧有索引时，目标六个字段分为两组三字段，按连续记录步长读入。

调用者提供合法下标。源索引数与连续目标点数不等，或两列索引长度不等时，公开入口先报错并保留矩阵。三个索引重载另要求 32 位索引、实际点型为标准布局且满足浮点对齐。对应表和双侧索引对两片原云分别调用 `offsetsFitU32`。仅有源侧索引时，目标按记录跨步加载，只检查源云偏移范围。启用调试损失日志时沿用普通迭代器。[索引重载单项测试](../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/test-command.md#索引配对重载)

### 哪些点型可以使用向量路径

选择依据是注册字段和内存布局。源点要提供单精度 XYZ，目标点还要提供单精度法线。坐标可以有间隔，实际字段偏移须符合浮点对齐要求。索引路径另查实际点型是否符合标准布局和对齐，要求 32 位点号。两侧点型可以不同，强度、颜色等额外字段不参与方程。普通估计器对目标点还要求具名法线和 `normal[0..2]` 含义一致。

以 131 对输入验证了 `PointXYZI → PointXYZRGBNormal`、`PointXYZRGB → PointXYZINormal`、`PointXYZRGBA → PointNormal` 的四个公开入口。性能图的点型标识对应当次测量样本。对自定义点，先依据 [字段布局测试](../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/test-command.md#字段偏移)核对登记的类型和偏移，再结合实际规模、输出标量、方程和调试条件判断分流。

## 按字段加载并形成一批行

普通入口用 `normal_x/y/z` 检查法线是否有限，建行时使用 `normal[0..2]`。向量入口按 `XYZFields<PointSource>`、`XYZFields<PointTarget>` 和 `NormalFields<PointTarget>` 给出的注册偏移读取源坐标、目标坐标和目标法线。自定义目标点若把法线数组和具名分量分开存放，点型作者应保证读到同一方向。

例如，沿 x 轴平移 0.25 时，若数组中的法线为 (1, 0, 0)，该位移在法线上的投影为 0.25。若注册分量却为 (0, 0, 1)，投影就变成 0。两份法线都能通过有限值检查，建行得到的约束却不同。[自定义点型的约定](../../../../../.agents/skills/pcl-workbench-implementation/references/point-access.md#从普通实现确定取值)

在当前 RISC-V 构建中，`PointXYZ` 占 16 字节，`PointNormal` 占 48 字节。二者的 XYZ 偏移都是 0、4、8，后者的法线偏移是 16、20、24。普通循环访问下标 2 时，源 XYZ 相对源数组起点位于 32、36、40 字节，目标 XYZ 相对目标数组起点位于 96、100、104 字节，目标法线位于 112、116、120 字节。这里的字节数取自这两个点型的实际布局[^layout]。

按布局读取坐标时，整云实现把源点和目标点的首地址、记录大小与坐标偏移分别交给 `pcl::rvv_load::strided_load3_f32m1`。两次调用传入相同的活动通道数 `vl`，所以通道 2 读到的仍是同一对点。传入的地址从第 $i$ 条记录开始，首字段偏移由公共函数加一次[^ordinary]。

```cpp
  vfloat32m1_t sx, sy, sz;
  pcl::rvv_load::strided_load3_f32m1<sizeof(PointSource),
                                     SrcLayout::offsets[0],
                                     SrcLayout::offsets[1],
                                     SrcLayout::offsets[2]>(
      source_base + i * sizeof(PointSource), vl, sx, sy, sz);

  vfloat32m1_t dx, dy, dz;
  pcl::rvv_load::strided_load3_f32m1<sizeof(PointTarget),
                                     TgtLayout::offsets[0],
                                     TgtLayout::offsets[1],
                                     TgtLayout::offsets[2]>(
      target_base + i * sizeof(PointTarget), vl, dx, dy, dz);
```

`rvv_point_traits.h` 提供布局和偏移，`rvv_point_load.h` 声明的公共函数按偏移选择读法。三个坐标按顺序相邻时，函数从 x 开始分段读取。自定义点型若在 x 和 y 之间插入一个字段，函数会按三个偏移分别读取该侧坐标。另一侧仍按自己的布局选择。整云目标法线按三个注册偏移分开读。[字段偏移测试](../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/test-command.md#字段偏移)

这里选单倍寄存器组 `m1`，因为 256 位寄存器可以装 8 个单精度数，后续扩宽乘加使用两倍寄存器组 `m2`，也能装下同一批的 8 个双精度数。最后一批只处理剩余的点对。[公共加载的布局选择](../../../common/rvv-point-kernel/tutorial.md#按后续计算选择-m1-或-m2)

对九个输入分量逐项取绝对值，与最大的有限 `float` 比较，结果按位与并入 `keep`。首批通道 1 的源点 y 为 NaN，其他七个通道有效。先用单精度乘法和融合乘减计算叉积，再用法线投影目标点，按 x、y、z 顺序减去源点的贡献。通道 0 的 $a=1$、$d=1/4$。参与累加前，`vmerge` 将无效通道的行系数置零[^ordinary]。

```cpp
a = __riscv_vfmul_vv_f32m1(ny, sz, vl);
a = __riscv_vfmsac_vv_f32m1(a, nz, sy, vl);
```

```cpp
d = __riscv_vfmul_vv_f32m1(ny, dy, vl);
d = __riscv_vfmacc_vv_f32m1(d, nx, dx, vl);
d = __riscv_vfmacc_vv_f32m1(d, nz, dz, vl);
d = __riscv_vfnmsac_vv_f32m1(d, nx, sx, vl);
d = __riscv_vfnmsac_vv_f32m1(d, ny, sy, vl);
d = __riscv_vfnmsac_vv_f32m1(d, nz, sz, vl);
```

### 为什么先投影再相减

另取 $p=(1,0,0)$、$q=(2^{25},-2^{25},0)$ 和 $n=(h,h,0)$，其中 $h$ 是用单精度表示的 $1/\sqrt{2}$。目标点沿切平面移动，$q$ 的法线投影为零，因此 $d=-h$。若先用单精度计算 $q_x-p_x$，$2^{25}-1$ 会舍入回 $2^{25}$，得到的 $d$ 为零。这个偏差先进入右端向量，最后改变 x、y 平移和绕 z 的旋转。[68 对点复现](../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/test-command.md#切向位移与投影精度)

在本次 GCC 16.1.1 的 RISC-V 构建中，普通迭代器先把 y 项乘积舍入到单精度，再融合 x 和 z 项。上面的向量指令按同一次序构造目标投影，随后逐项减去源点的贡献。在原来的 68 对点中，目标侧两项恰好相消，再减去源点投影，得到 $-h$。

把 $2^{25}$ 换成相邻的 $2^{25}+4$，第一个乘积的舍入会留下残差。两条路径都得到约 $-0.953137$ 的 x 平移，与已知的 $-1$ 有差距。测试分别核对与普通迭代器的兼容性和几何误差。若需要在这种尺度恢复微小运动，可以把建行也扩宽到双精度。[建行精度取舍](deferred/row-precision.md)

## 一块点对的计算结果存在哪里

`PointToPlaneLLSRowBlock` 用七个数组保存本块的行系数。同一个下标对应同一对点。前三列 `a, b, c` 保存叉积，`d` 保存投影残差，`nx, ny, nz` 保存目标法线。每列最多 64 个单精度数，共 $64 × 7 × 4 = 1,792$ 字节[^ordinary]。

```cpp
struct PointToPlaneLLSRowBlock {
  static constexpr std::size_t max_rows = 64;
  float a[max_rows], b[max_rows], c[max_rows], d[max_rows];
  float nx[max_rows], ny[max_rows], nz[max_rows];
};
```

`accumulatePointToPlaneLLSBlocks` 在外层循环之前声明局部变量 `PointToPlaneLLSRowBlock rows;`。下面的 `load_rows` 从第 `begin + i` 对开始取点、建行并清零无效通道。`vcpop` 统计本批有效点对。七条 `vse32` 指令把向量中的值写入各列，再将块内位置 `i` 推进本批实际处理的点对数 `vl`。

```cpp
load_rows(begin + i, vl, a, b, c, d, nx, ny, nz, keep);
eq.accepted_points += __riscv_vcpop_m_b32(keep, vl);
__riscv_vse32_v_f32m1(rows.a + i, a, vl);
__riscv_vse32_v_f32m1(rows.b + i, b, vl);
__riscv_vse32_v_f32m1(rows.c + i, c, vl);
__riscv_vse32_v_f32m1(rows.d + i, d, vl);
__riscv_vse32_v_f32m1(rows.nx + i, nx, vl);
__riscv_vse32_v_f32m1(rows.ny + i, ny, vl);
__riscv_vse32_v_f32m1(rows.nz + i, nz, vl);
i += vl;
```

以第一对点为例，`rows.a[0]` 为 1，`rows.d[0]` 为 1/4，`rows.nz[0]` 为 1。若本批处理 8 对，`rows.a + i` 在首批指向第 0 项，写入第 0–7 项。下一批从第 8 项开始写。第一块的四组累加全部完成后，下一块从数组下标 0 开始复用空间。67 对输入的第二块只写、只读前 3 项。

## 四组怎样累计这条点对

四个函数依次接收同一个 `rows` 和本块实际行数 `count`。各组从数组加载需要的列，省去了再次读取原云和重复计算叉积、投影的工作。

```cpp
accumulatePointToPlaneLLSBlockGroupA(rows, count, eq);
accumulatePointToPlaneLLSBlockGroupB(rows, count, eq);
accumulatePointToPlaneLLSBlockGroupC(rows, count, eq);
accumulatePointToPlaneLLSBlockGroupN(rows, count, eq);
```

在 `accumulatePointToPlaneLLSBlockGroupA` 中，`const auto a = __riscv_vle32_v_f32m1(rows.a + i, vl);` 把刚才存下的叉积第一列读回向量。以第一对为例，A 组在 `aa`、`anz` 和 `ad` 中分别保留 1、1、$1/4$ 的贡献。N 组的 `nznz` 与 `nzd` 分别获得 1 和 $1/4$。这正是普通循环更新的方程元素[^ordinary]。

| 累加组 | 系数矩阵 $H$ 的项 | 右端向量 $g$ 的项 |
| --- | --- | --- |
| A | `aa, ab, ac, anx, any, anz`，对应第 0 列的六项 | `ad` → $g_0$ |
| B | `bb, bc, bnx, bny, bnz`，对应第 1 列的五项 | `bd` → $g_1$ |
| C | `cc, cnx, cny, cnz`，对应第 2 列的四项 | `cd` → $g_2$ |
| N | 三个法线分量相乘得到第 3–5 列的六项 | `nxd, nyd, nzd` → $g_3,g_4,g_5$ |

```cpp
aa = __riscv_vfwmacc_vv_f64m2_tu(aa, a, a, vl);
ab = __riscv_vfwmacc_vv_f64m2_tu(ab, a, b, vl);
ac = __riscv_vfwmacc_vv_f64m2_tu(ac, a, c, vl);
```

`aa` 在首批累加后为 `[1,0,1,0,0,0,0,1]`。第二项对应被排除的点对。每批用当前的 `vl`（有效向量长度）推进 $i$。`vfwmacc` 把单精度行系数的乘积直接累加到双精度通道，`_tu` 保留本批有效长度之外的部分和。双精度累加器占用两倍寄存器以保持相同通道数。一个块最多包含 64 对。在 256 位配置中每批最多 8 对，67 对分为 64 和 3 两块。每组末尾用 `vfredosum` 按通道顺序归约出双精度块和。第一块已有所有产生非零 `aa` 的行，`eq.ata.coeffRef(0)` 得到 22。第二块补齐其余法线方向的贡献[^ordinary]<sup>,</sup>[^six-pairs]。

```cpp
eq.ata.coeffRef(0) += reducePointToPlaneLLSSumF64M2(aa, vlmax);
eq.ata.coeffRef(1) += reducePointToPlaneLLSSumF64M2(ab, vlmax);
eq.ata.coeffRef(2) += reducePointToPlaneLLSSumF64M2(ac, vlmax);
```

## 检查方程并写出矩阵

四组完成后，向量实现首先检查方程中有没有非有限项。发现这类项时，向量函数返回 `false`，由普通迭代器从头重算整云[^ordinary]。

```cpp
if (!eq.ata.allFinite() || !eq.atb.allFinite())
  return false;
return trySolvePointToPlaneLLSNormalEquation(eq, transformation_matrix);
```

方程各项有限时，先检查对角线是否为正，再补齐对称半边。令 $D_{ii}=1/\sqrt{H_{ii}}$，用 $DHD$ 把旋转和平移对应的设计列都缩放到单位范数。这样可以在各列单位不同的情况下观察约束之间的相关程度。将 $x=Dy$ 代回普通方程 $Hx=g$，得到 $(DHD)y=Dg$。代码以双精度 Cholesky 分解求解这个缩放后的方程[^ordinary]。

```cpp
const Matrix6d scaled_ata = scaling * eq.ata * scaling;
const Eigen::LLT<Matrix6d> factor(scaled_ata);
```

分解必须成功，且 `rcond()` 给出的倒条件数估计须大于 $80\epsilon_{\mathrm{float}}$，约为 $9.54\times10^{-6}$。这一阈值用于筛出可能放大输入舍入误差的方程。通过后，求解 `factor.solve(scaled_atb)` 得到 $y$，再乘 `scaling` 得到 $x$。组装后的矩阵须全部有限，随后才写入调用者的输出[^ordinary]。

在六约束用例中，$H=22I_6$，所以 $DHD=I_6$。右端最后一项被缩放到 $5.5/\sqrt{22}$，解再乘 $1/\sqrt{22}$ 后恢复 $t_z=1/4$。近退化用例的 $1\pm2^{-13}$ 则让绕 x 转动与沿 z 平移对应的两列近乎重合，条件检查拒绝该方程，由普通路径恢复单位矩阵[^six-pairs]。[近退化复现](../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/test-command.md#近退化与累加精度)

可以沿第一条配对核对这条数据流。

```text
p=(0,1,0), q=(0,1,1/4), n=(0,0,1)
    │ 同下标跨步加载，通道 0 通过九项检查
    ▼
r=(1,0,0,0,0,1)ᵀ，d=1/4
    ├─ A 组 aa → H₀₀，anz → H₅₀，ad → g₀
    └─ N 组 nznz → H₅₅，nzd → g₅
    │ 双精度乘加及有序归约，累加到 H 和 g
    ▼
检查有限性 → 缩放并检查方程条件 → 求解 → 写出沿 z 轴平移 1/4 的矩阵
```

## 索引求解被拒绝时怎样重算

三个索引重载会先尝试建立向量方程。若方程有限，但对角线、分解、条件数或候选矩阵没有通过检查，`estimatePointToPlaneLLSIndexedRVV` 会从第一对开始重算。函数返回 `true` 表示矩阵已经写出，包括成功的向量求解和直接重算两条路径。

```cpp
if (!trySolvePointToPlaneLLSNormalEquation(eq, transformation_matrix))
  retryPointToPlaneLLSIndexed<IndexedTarget>(
      cloud_src, cloud_tgt, pairs, indices_tgt, transformation_matrix);
return true;
```

例如，配对表中的第一条为 `(5, 2)`，第二条为 `(1, 2)`。直接重算使用新的零方程，依次将源点 5、1 和目标点 2 配对。两次读取都会检查九个字段。两个点对分别累加，目标点 2 重复贡献。用普通迭代器时需要先提取和复制点号列，直接重算从原记录取得两个点的地址。两条路径共用 `accumulatePointToPlaneLLSPair` 和 `solvePointToPlaneLLSOrdinary`，保持普通表达式、累加次序和求逆方式。

若连向量建方程的条件都不满足，例如矩阵标量为 `double`、索引宽度不符、方程含非有限项或调试损失日志开启，公开索引重载仍调用普通迭代器。整云也保留原有迭代器回退。近退化保护的阈值和放宽它的风险见[斜法线反例](deferred/relax-conditioning.md)。

## 从运行用例复核

`SolvesSixIndependentConstraints` 逐项断言 66 个有效点、$22I_6$、右端末项 $5.5$ 和公开矩阵。含九类非有限字段的用例再核对混合输入的有效点数。向量累加用例以独立双精度行外积核对 27 项，矩阵用例则用已知小转角和平移以及 PCL 实际扫描检查公开结果。另有用例核对小尺度乘积、两个近退化方程和相反大坐标下的公开矩阵。[六条约束](../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/test-command.md#六条独立约束) · [有效点对](../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/test-command.md#有效点对) · [正规方程累加](../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/test-command.md#正规方程累加) · [刚体变换矩阵](../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/test-command.md#刚体变换矩阵) · [方程溢出回退](../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/test-command.md#方程溢出回退)

性能程序用已配对的椭球点和已知平移。一次计时调用从选定公开入口开始，包含取对、过滤、建行、累加、求解及需要时的完整重算。点云生成和输出检查在计时区间外。[性能命令](../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/run-command.md#检查性能程序) · [成果报告](report.md)

## 参考资料

[^pcl-api]: [PCL 公开重载与参数](https://pointclouds.org/documentation/classpcl_1_1registration_1_1_transformation_estimation_point_to_plane_l_l_s.html)

[^ordinary]: [普通实现的源码位置与当前四个向量入口](../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/patch/README.md)

[^six-pairs]: [六条可手算约束的真实用例](../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/test/src/case/test_six_constraints.cpp)

[^layout]: [点记录大小与字段偏移](../../../common/rvv-point-kernel/tutorial.md)
