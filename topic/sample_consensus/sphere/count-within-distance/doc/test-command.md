# 球模型计数单项测试

- 在工作台根目录运行本页命令。
- 默认实现会在向量取数前检查点型和字节偏移范围。[补丁清单](../patch/README.md)
- 除专门标明的 RISC-V 向量扩展（RVV）用例外，单项命令在普通和 RVV 模式各运行一项。
- 当前实现完整验证应通过普通模式 14 项和 RVV 模式 15 项。[运行命令](run-command.md#配置与验证)
- 在单项命令中加 `TOPIC_VERSION=pcl` 可[直接复验 PCL 源码](run-command.md#直接复验-pcl-源码)。
- 下列四项原生测试来自 `PCL_SOURCE` 下的 `test/sample_consensus/test_sample_consensus_quadric_models.cpp`，其中最后一项只在 RVV 构建中定义。
- 工作台另有 11 项，覆盖公开计数、数值边界和点型布局。
- 失败详情见 Make 输出所指向的 `verify-<模式>-sphere-count.log`。

```bash
sphere_topic=sample_consensus/sphere/count-within-distance
```

## 原生调用与计数

- RANSAC（随机抽样一致性）的原生用例用十个点检查抽样、拟合和最终九个内点。

```bash
make verify TOPIC="$sphere_topic" TEST_FILTER=SampleConsensusModelSphere.RANSAC
```

- 原生 `SIMD_countWithinDistance` 在该 RISC-V 构建中只计算普通参考值。
- 其中对比计数的断言只在启用对应 x86 指令集的构建中执行。
- 要确认 RVV 公开计数的输出，运行下面的专项用例，再用 [`perf-asm`](run-command.md#核对构建来源)核对实际指令。

```bash
make verify TOPIC="$sphere_topic" TEST_FILTER=SampleConsensusModelSphere.SIMD_countWithinDistance
```

- `CountWithinDistanceIndexedSubset` 从 22 个点中按给定的 17 项索引计数。
- 偶数下标的点在球面上，奇数下标的点在球心。
- 索引 18 和 20 各出现两次，普通和 RVV 都应返回 4。
- 如果误去重，结果为 2，漏掉最后一项则为 3。

```bash
make verify TOPIC="$sphere_topic" TOPIC_VERSION=pcl TEST_FILTER=SampleConsensusModelSphere.CountWithinDistanceIndexedSubset
```

- `RVVCountMatchesStandardNearOuterBoundary` 仅在 RVV 模式运行一项。
- 该用例在同一程序里调用普通计数和公开计数，比较下节的零阈值、正阈值及正阈值两侧的结果。
- 按 z、y、x 累加的两种补丁和当前 PCL 的默认验证都运行这项断言。
- 从 x 平方开始累加的三种实现（`v1` 至 `v3`）的默认验证用工作台用例复现历史差异，单独指定这条新断言可检出旧错误。

```bash
make verify TOPIC="$sphere_topic" TOPIC_VERSION=pcl TEST_FILTER=SampleConsensusModelSphere.RVVCountMatchesStandardNearOuterBoundary
```

## 阈值和计算次序

- `DoubleThresholdBounds` 在内界和外界各用一个轴向点。
- 阈值为 1.5 时，两组用例均返回 1。
- 阈值减去 `0x1.4p-25` 后，普通实现和默认 RVV 实现都用双精度计算球壳界限，两组均返回 0。

```bash
make verify TOPIC="$sphere_topic" TEST_FILTER=SphereCount.DoubleThresholdBounds
```

- 要复现先把阈值转为单精度的行为，用以下命令选择[单精度界限补丁](../patch/README.md)。
- 此时阈值会舍入回 1.5，使用 32 位索引的 RVV 模式在两组中均返回 1。

```bash
make verify TOPIC="$sphere_topic" TOPIC_VERSION=v1 TEST_FILTER=SphereCount.DoubleThresholdBounds
```

- `SquaredDistanceOrder` 用零阈值和坐标 `(1, 2^-12, 2^-12)` 隔离平方距离的累加次序。
- 两种模式都应得到大于 1 的平方距离，返回 0。

```bash
make verify TOPIC="$sphere_topic" TEST_FILTER=SphereCount.SquaredDistanceOrder
```

- `PositiveThresholdSquaredDistanceOrder` 对同一点取半径 0.75 和阈值 0.25。
- 平方外界仍为 1，普通和默认 RVV 模式都应返回 0。
- 将阈值分别减去和加上 `2^-24` 时，两种模式都应依次返回 0 和 1。[验收口径](../../../../../doc/topic/sample_consensus/sphere/count-within-distance/report.md#相同界限下的平方距离求和次序)

```bash
make verify TOPIC="$sphere_topic" TEST_FILTER=SphereCount.PositiveThresholdSquaredDistanceOrder
```

- 要复现从 x 平方开始累加的历史结果，用[检查点型后按 x、y、z 累加的补丁](../patch/README.md)运行这两项用例。
- 在上述两个原始阈值处，普通路径各返回 0，历史 RVV 路径在 32 位索引构建中各返回 1。

```bash
make verify TOPIC="$sphere_topic" TOPIC_VERSION=v3 TEST_FILTER='SphereCount.*SquaredDistanceOrder'
```

- 阈值构造与求和次序的推导见[源码教程的球壳边界](../../../../../doc/topic/sample_consensus/sphere/count-within-distance/tutorial.md#球壳边界)。

## 索引和回退

- `IndexedSubsetAndTail` 验证 33 个非连续索引在有序和乱序时各返回 17。
- 球壳内外界的等号点计入结果。
- 云中未被索引选中的内点用来检出错误的整云读取。
- 重复追加一个内点索引后应返回 18。
- `PointXYZ` 和 `PointXYZI` 都执行这组断言。

```bash
make verify TOPIC="$sphere_topic" TEST_FILTER=SphereCount.IndexedSubsetAndTail
```

- `RegisteredCoordinateOffsets` 对两种带前置字段的点型各运行一次公开计数。
- 一种点型的 XYZ 紧挨着，另一种在坐标之间插入值为 100 的字段。
- 六个点中，点 0 在球心，点 1、2、3 在球面。
- 索引 `[3, 0, 2, 1, 3]` 应计入四项，两种模式下都要得到 4。

```bash
make verify TOPIC="$sphere_topic" TEST_FILTER=SphereCount.RegisteredCoordinateOffsets
```

- `FallbackLayout` 使用提供坐标映射、仅注册强度字段的自定义点。
- 窄阈值下的预期计数在两种模式均为 0。

```bash
make verify TOPIC="$sphere_topic" TEST_FILTER=SphereCount.FallbackLayout
```

- `RegisteredNonStandardPointFallsBack` 用已注册 XYZ 的非标准布局点型显式实例化模型。
- 单位球和零阈值下应只计入两个点中的一个。
- 显式实例化整个模型类时，该点型也应能通过编译。

```bash
make verify TOPIC="$sphere_topic" TEST_FILTER=SphereCount.RegisteredNonStandardPointFallsBack
```

- `RegisteredUnalignedPointFallsBack` 使用 x 字段偏移为 1 的标准布局点型。
- 普通坐标访问逐值复制打包字段。
- 该模型应能编译并返回一个内点。
- 两项已注册点型的回退用例都可用默认实现或普通 PCL 基线复跑。[构建选择](run-command.md#核对构建来源)

```bash
make verify TOPIC="$sphere_topic" TEST_FILTER=SphereCount.RegisteredUnalignedPointFallsBack
```

- `EmptyIndices` 确认显式清空已建模型的索引后返回 0。

```bash
make verify TOPIC="$sphere_topic" TEST_FILTER=SphereCount.EmptyIndices
```

- `InvalidModel` 确认同一精确内点的计数在半径超出用户限值时从 1 变为 0。

```bash
make verify TOPIC="$sphere_topic" TEST_FILTER=SphereCount.InvalidModel
```

- `NonFinitePoints` 确认加入非数和无穷坐标的非稠密点云仍只计入原有限内点。

```bash
make verify TOPIC="$sphere_topic" TEST_FILTER=SphereCount.NonFinitePoints
```

- 大字节偏移的独立诊断见[成果报告](../../../../../doc/topic/sample_consensus/sphere/count-within-distance/report.md#正确性)。

## 分组变体

从根目录运行以下命令。两组各自的普通与 RVV 模式都应通过 `IndexedSubsetAndTail`。新增的 7、8、9、15、16、17 项序列中，前面重复点号 4，距离为 1.5，末项改为点号 0，距离等于内界 1.75。每次应只命中末项。间隔布局与未对齐分别用上面的 `RegisteredCoordinateOffsets` 和 `RegisteredUnalignedPointFallsBack` 检查。

```bash
sphere_topic=sample_consensus/sphere/count-within-distance
for group in m2 m1; do
  make verify TOPIC="$sphere_topic" SPHERE_LMUL="$group" TEST_FILTER=SphereCount.IndexedSubsetAndTail
done
python3 -B "topic/$sphere_topic/perf/util/test_lmul.py"
```

[选择与归属测试](../perf/util/test_lmul.py)检查原版本入口、非法组合、分组归档的 9 组和读法归档的 684 轮和合成记录中的漏项、重复、错组及跨批混入，不要求任何固定性能增益。[完整复跑步骤](run-command.md#v5-分组对照)
