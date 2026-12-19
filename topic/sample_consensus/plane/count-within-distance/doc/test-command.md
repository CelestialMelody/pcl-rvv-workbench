# 普通平面计数单项测试

V1、V2、V3 使用相同的 16 项回归，不降低精度要求。V1 逐批扩宽残差后与原 double 阈值比较，V2 和 V3 在入口向上转换阈值。三者都先累加 XYZ，再加常数项。

从工作台根运行 `make verify TOPIC=sample_consensus/plane/count-within-distance TOPIC_VERSION=v3`。普通和显式 RVV 构建各通过 16 项。`TOPIC_VERSION=pcl` 可直接复验已接入的源码，测试数量相同。单项以 `TEST_FILTER=PlaneCount.<用例名>` 选择，两个构建各执行一项。日志位于 `log/topic/sample_consensus/plane/count-within-distance/<run_id>/<version>/verify-<mode>-plane-count.log`。

| 用例 | 输入与判定 |
| --- | --- |
| `DoubleThreshold` | 1、15、16、17、33、65、97 项，末点残差 0.125，严格等于阈值计 0，右侧相邻 double 计 1。 |
| `SpecialThresholds` | ±0、次正规数、有限最大值、NaN/无穷；精确核对合法的严格比较。 |
| `DotOrder` | 两组大小为 2²⁴ 的项抵消，阈值 0.5，验证先累加 XYZ 修正两种方向的计数错误。 |
| `FusedBoundary` | 两乘积抵消后约 2⁻⁴⁷ 的余项，在固定相邻阈值上比较显式融合表达式，记录与 Standard 的舍入差异。 |
| `PerPointAndBatchBoundaries` | 12 轮、每轮 67 点，单点、恒等和含重复乱序列表，围绕工作台普通残差的相邻 double 检查结果及舍入界。 |
| `MixedMagnitudeAndNonfinite` | 极小/极大坐标、非有限输入，按已选 float 融合表达式逐点核对和总计数。 |
| `IndicesAndTail` | 恒等、首尾相同中间变序、乱序重复及 1 到 97 项，另核对非零起点。 |
| `EmptyAndInvalidModel` | 显式空列表、错误系数数量和自定义模型拒绝。 |
| `MixedIdentityChunks` | 97 项索引，位置 35–37 换序及重复，期望整数计数 26。 |
| `BoundaryMixedAcrossBatches` | 97 项恒等索引，第 35、63 项为 float 临界残差，返回 25、26、27。 |
| `RegularIndexStrides` | 非零起点、步长 1、2、3、-1、-2、零及内部混合索引，各项正确计数。 |
| `RegisteredOffsets` | 有前缀与间隔的注册字段，验证实际字段及索引次序。 |
| `LayoutFallback` | 未注册 XYZ 与紧凑未对齐点型，按普通有效坐标计数。 |
| `BuiltInPointTypes` | 五个内置点型的多个索引模式。 |
| `OffsetLimitFallback` | 1 MiB 宽记录的 4095、4096、4097 点云。偏移 2³² 的重复内点返回 3。 |
| `RegisteredAliasFallback` | 注册字段与直接 x 成员位置不同，普通读取实际 x。 |

```bash
make verify TOPIC=sample_consensus/plane/count-within-distance TOPIC_VERSION=v3 TEST_FILTER=PlaneCount.DoubleThreshold
make verify TOPIC=sample_consensus/plane/count-within-distance TOPIC_VERSION=v3 TEST_FILTER=PlaneCount.SpecialThresholds
make verify TOPIC=sample_consensus/plane/count-within-distance TOPIC_VERSION=v3 TEST_FILTER=PlaneCount.DotOrder
make verify TOPIC=sample_consensus/plane/count-within-distance TOPIC_VERSION=v3 TEST_FILTER=PlaneCount.FusedBoundary
make verify TOPIC=sample_consensus/plane/count-within-distance TOPIC_VERSION=v3 TEST_FILTER=PlaneCount.PerPointAndBatchBoundaries
make verify TOPIC=sample_consensus/plane/count-within-distance TOPIC_VERSION=v3 TEST_FILTER=PlaneCount.MixedMagnitudeAndNonfinite
make verify TOPIC=sample_consensus/plane/count-within-distance TOPIC_VERSION=v3 TEST_FILTER=PlaneCount.IndicesAndTail
make verify TOPIC=sample_consensus/plane/count-within-distance TOPIC_VERSION=v3 TEST_FILTER=PlaneCount.EmptyAndInvalidModel
make verify TOPIC=sample_consensus/plane/count-within-distance TOPIC_VERSION=v3 TEST_FILTER=PlaneCount.MixedIdentityChunks
make verify TOPIC=sample_consensus/plane/count-within-distance TOPIC_VERSION=v3 TEST_FILTER=PlaneCount.BoundaryMixedAcrossBatches
make verify TOPIC=sample_consensus/plane/count-within-distance TOPIC_VERSION=v3 TEST_FILTER=PlaneCount.RegularIndexStrides
make verify TOPIC=sample_consensus/plane/count-within-distance TOPIC_VERSION=v3 TEST_FILTER=PlaneCount.RegisteredOffsets
make verify TOPIC=sample_consensus/plane/count-within-distance TOPIC_VERSION=v3 TEST_FILTER=PlaneCount.LayoutFallback
make verify TOPIC=sample_consensus/plane/count-within-distance TOPIC_VERSION=v3 TEST_FILTER=PlaneCount.BuiltInPointTypes
make verify TOPIC=sample_consensus/plane/count-within-distance TOPIC_VERSION=v3 TEST_FILTER=PlaneCount.OffsetLimitFallback
make verify TOPIC=sample_consensus/plane/count-within-distance TOPIC_VERSION=v3 TEST_FILTER=PlaneCount.RegisteredAliasFallback
```

数值测试分别核对整数计数和有限精度下的阈值归属。可精确计算的距离与 double 边界必须正确；对于融合次序引起的浮点差异，用独立标量 `std::fma` 计算核对当前向量表达式，并以长双精度距离、绝对乘积和的舍入界核实观察到的跨界变化。测试统计差异点数、离阈值的最大距离及相对测试界的大小。生产向量循环直接执行选定的 FMA 和掩码计数。

## PCL 原生用例

当前 PCL 原生 `test/sample_consensus/test_sample_consensus_plane_models.cpp` 已加入 `SampleConsensusModelPlane.CountWithinDistanceDoubleThreshold` 和 `CountWithinDistanceRepeatedIndices`，用于保护公开计数的确定性阈值和索引语义。原文件包含独立 `main`、`sac_plane_test.pcd` 数据、IO 及多个模型依赖，原生 CMake 目标负责构建与运行该文件。工作台驱动另外保护较完整的批长矩阵、历史候选、普通与向量子路径、浮点次序、非标准布局和偏移回退。原有 `SIMD_countWithinDistance` 在 RISC-V 上执行普通参考计算，显式 SIMD 断言受 x86 宏控制；新增两条用例均直接调用公开入口。

按照[原生构建命令](run-command.md#直接复验已接入源码及原生测试)设置 `pcl_build` 并构建后，运行其中单项。每个命令应在原生目标中执行并通过一项，详细输出由 CTest `--verbose` 提供。

```bash
GTEST_FILTER=SampleConsensusModelPlane.CountWithinDistanceDoubleThreshold ctest --test-dir "$pcl_build/test/sample_consensus" -R '^sample_consensus_plane_models$' --no-tests=error --verbose
GTEST_FILTER=SampleConsensusModelPlane.CountWithinDistanceRepeatedIndices ctest --test-dir "$pcl_build/test/sample_consensus" -R '^sample_consensus_plane_models$' --no-tests=error --verbose
```

[完整运行命令](run-command.md) · [数值与读取教程](../../../../../doc/topic/sample_consensus/plane/count-within-distance/tutorial.md)
