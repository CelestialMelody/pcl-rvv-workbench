# 法线平面计数单项测试

从工作台根目录运行下列命令。默认补丁构建和 `COUNT_VERSION=pcl` 在 `compiler-auto-vec` 和 `rvv` 中各执行一项，`COUNT_VERSION=v0` 仅执行普通模式。每个已执行的摘要应显示 1 项通过。失败时查 `<run_id>/<version>/verify-<mode>-selection.log`。筛选不到用例时 Make 返回非零。[运行前提和日志目录](run-command.md)

## PCL 原生用例

- `RANSAC` 读取 PCL 的 `sac_plane_test.pcd`。RANSAC（随机采样一致性）用公开的计数入口给候选平面打分，再检查模型、内点数和投影。原生用例的内点数下限为 2,000。

```bash
make verify TOPIC=sample_consensus/normal-plane/count-within-distance \
  TEST_FILTER=SampleConsensusModelNormalPlane.RANSAC
```

## 原生重复索引测试

- `CountAndSelectRepeatedIndices` 来自 PCL 的 `test/sample_consensus/test_sample_consensus_plane_models.cpp`。
- 17 项索引中，点 18 和点 20 各出现两次。
- 点 5 虽在平面上，但法线与平面法向垂直，加权残差约为 0.393，超过阈值 0.2。
- 公开计数应返回 4，公开选点应按输入顺序返回 `[18, 20, 18, 20]`。

```bash
make verify TOPIC=sample_consensus/normal-plane/count-within-distance TEST_FILTER=SampleConsensusModelNormalPlane.CountAndSelectRepeatedIndices
```

## 固定阈值下的内点数

工作台用例复用 PCL 驱动加载的 `sac_plane_test.pcd`。基础法线权重为 0.1，阈值固定为 `0.06682077746737787`。两种模式均应计入 2,267 项。再只传下标 106，计数应为 0。这样既检查总数，也能发现其他点的变化恰好抵消了这个点的变化。[用例](../test/src/case/test_fixed_threshold.cpp)

```bash
make verify TOPIC=sample_consensus/normal-plane/count-within-distance TEST_FILTER=NormalPlaneCount.FixedThreshold
```

## 原生 SIMD 对照

- `SIMD_countWithinDistance` 先单位化随机生成的每条点法线，再单位化平面方向，最后填入平面常数项。上游对 SSE 和 AVX 的断言由相应平台宏控制，此处两种 RISC-V 构建运行普通部分。RVV 的逐点和总数比较由下方的工作台用例执行。

```bash
make verify TOPIC=sample_consensus/normal-plane/count-within-distance \
  TEST_FILTER=SampleConsensusModelNormalPlane.SIMD_countWithinDistance
```

## 实际点型、索引和尾段

- 在 `PointXYZ/Normal` 上按乱序跳号索引读取点和法线。用例查询 e32m2 的最大通道数，256 位环境下覆盖 0、1、15、16、17、33、127、128 和 129 项。前两档期望计 0 和 1，其他档期望计 3。最后一项内点必须从尾段计入，重复索引按出现次数计入。[^tail]
- XYZ 有间隔时的逐字段回退由点字段主题直接检查。该用例用索引 `[1,0,1]` 读取带填充值的点，逐通道核对三个注册字段。[点字段加载测试](../../../../../topic/common/rvv-point-kernel/doc/test-command.md#三字段加载与写回)

```bash
make verify TOPIC=sample_consensus/normal-plane/count-within-distance TEST_FILTER=NormalPlaneCount.IndexedXYZTail
```

- 用 `PointXYZI/PointXYZINormal` 复跑同一夹具。两云记录步长变为 32 和 48 字节，普通计数和公开入口均应得到相同的预期数。[^tail]

```bash
make verify TOPIC=sample_consensus/normal-plane/count-within-distance TEST_FILTER=NormalPlaneCount.IndexedXYZITail
```

- `IndexedGappedNormals` 按倒序跨多个向量段读取法线。每个 `normal_x` 和 `normal_y` 之间放入一个值为 `1` 的字段。按注册偏移得到与平面平行的法线，所有访问都计入。误用三字段分段加载会把间隔字段当成 `normal_y`，使这些点全部落选。[用例实现](../test/src/case/test_gapped_normals.cpp)

```bash
make verify TOPIC=sample_consensus/normal-plane/count-within-distance \
  TEST_FILTER=NormalPlaneCount.IndexedGappedNormals
```

## 单位法线与非有限输入

- `AcuteAngleRejectsNonFiniteDot` 检查 NaN 和正负无穷点积对应的锐角都是 NaN。RVV 版在同一向量段同时检查平行方向和有限点积略超出 1 时都得到零角度。[^nonfinite]

```bash
make verify TOPIC=sample_consensus/normal-plane/count-within-distance \
  TEST_FILTER=NormalPlaneCount.AcuteAngleRejectsNonFiniteDot
```

- `UsesUnitDirections` 用平面 `(0, 0, 1, -0.125)` 与点法线 `(0.6,0,0.8)`、`(0,0,-1)`。阈值 0.1 时，两种模式都只接纳反平行法线对应的点。[^normalization]

```bash
make verify TOPIC=sample_consensus/normal-plane/count-within-distance TEST_FILTER=NormalPlaneCount.UsesUnitDirections
```

- `NonUnitNormalDifference` 用非单位方向 `(3,0,4)` 区分普通和 RVV 公式。平面方向为 `(0,0,1)`，在阈值 0.1 下普通计 0，显式 RVV 计 1。这个输入用于记录单位法线约定之外的实际差异。[^normalization]

```bash
make verify TOPIC=sample_consensus/normal-plane/count-within-distance TEST_FILTER=NormalPlaneCount.NonUnitNormalDifference
```

- `NonFiniteNormals` 混入 NaN、平行和反平行的无穷法线，以及无穷分量与平面零分量相乘的法线。各非有限项单独计 0，混合计数只接纳两条有限单位法线。[^nonfinite]

```bash
make verify TOPIC=sample_consensus/normal-plane/count-within-distance TEST_FILTER=NormalPlaneCount.NonFiniteNormals
```

- `MixedNaNKeepsValidCounts` 给输入末项放入 NaN，其余项处在普通与 RVV 判定之间。256 位环境下的 5、33 和 129 项在普通模式均计 0，RVV 模式分别计 4、32 和 128。129 项验证法线分段读取后，末尾的 NaN 仍被排除。[^nonfinite]

```bash
make verify TOPIC=sample_consensus/normal-plane/count-within-distance \
  TEST_FILTER=NormalPlaneCount.MixedNaNKeepsValidCounts
```

- `NonFiniteCoordinatesAndCurvature` 保持法线方向有效。混入非有限坐标或曲率后，只有 1 个内点，单点和混合计数都应与普通路径一致。[^nonfinite]

```bash
make verify TOPIC=sample_consensus/normal-plane/count-within-distance \
  TEST_FILTER=NormalPlaneCount.NonFiniteCoordinatesAndCurvature
```

- `ExceptionalModelAndParameters` 覆盖非有限平面分量、平面偏移、权重和阈值，以及零平面法线。各项结果按普通计数检查。例如正常点加正无穷阈值计 1，正常点加 NaN 阈值计 0。[^nonfinite]

```bash
make verify TOPIC=sample_consensus/normal-plane/count-within-distance \
  TEST_FILTER=NormalPlaneCount.ExceptionalModelAndParameters
```

## 公开入口与阈值

- `PublicGuards` 分别触发缺少法线、系数个数错误和自定义约束拒绝。三个调用均返回 0，有效控制组返回 1。PCL 头两条诊断属于夹具的预期输出。[^public]

```bash
make verify TOPIC=sample_consensus/normal-plane/count-within-distance TEST_FILTER=NormalPlaneCount.PublicGuards
```

- `IncompatibleNormalLayout` 提供注册为 double 的曲率字段。在 0.847898 临界阈值上走普通计数并返回 0，阈值升至 0.9 后返回 1。[^public]

```bash
make verify TOPIC=sample_consensus/normal-plane/count-within-distance TEST_FILTER=NormalPlaneCount.IncompatibleNormalLayout
```

- `StrictThresholdRounding` 用距离恰为 0.125 的点，依次比较前一个 double、等值、后一个 double 和后一个 float。普通期望计数为 0、0、1、1，显式 RVV 为 0、0、0、1。另一个近抵消输入使用平面方向 `(0.6,0,0.8)`。普通距离为 0，融合乘加的 RVV 距离约为 `1.19e-8`。阈值 `2⁻²⁷` 下，普通计 1，显式 RVV 计 0。[^public]

```bash
make verify TOPIC=sample_consensus/normal-plane/count-within-distance TEST_FILTER=NormalPlaneCount.StrictThresholdRounding
```

- `ThresholdSensitiveCounts` 在同一组 5 个索引项上比较两个阈值。`compiler-auto-vec` 的两组总数均为 `2/2`。使用 32 位索引且定义 `__RVV10__` 时，`rvv` 的两组总数为 `2/4` 和 `2/1`。输出中每一对数字依次为普通与公开入口的计数。[阈值、索引和距离](../../../../../doc/topic/sample_consensus/normal-plane/count-within-distance/report.md#临界点与总计数) · [临界用例](../test/src/case/test_threshold_sensitive_counts.cpp)

`StrictThresholdRounding` 隔离阈值窄化与点距抵消，`ThresholdSensitiveCounts` 核对角度计算变化造成的多计和漏计。这些断言保留了当前直接向量判定的差异。[误差来源](../../../../../doc/topic/sample_consensus/normal-plane/select-within-distance/deferred/threshold-recheck.md#差异从哪里产生)

```bash
make verify TOPIC=sample_consensus/normal-plane/count-within-distance TEST_FILTER=NormalPlaneCount.ThresholdSensitiveCounts
```

## 参考资料

[^tail]: [两组真实点型、索引构造与尾段断言](../test/src/case/test_indexed_tail.cpp)

[^normalization]: [单位法线及非单位法线差异断言](../test/src/case/test_normalization.cpp)

[^nonfinite]: [异常和非有限输入断言](../test/src/case/test_nonfinite.cpp)

[^public]: [公开入口、布局及阈值断言](../test/src/case/test_public_dispatch.cpp)
