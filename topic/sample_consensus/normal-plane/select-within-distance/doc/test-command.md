# 法线平面选点单项测试

下文按默认 V3 说明。V1 与 V3 直接使用输入方向，V2 对异常点执行普通复算。三版共用锐角拟合函数，均检查完整下标序列、重复点、残差、阈值相邻值和尾批。详见[补丁说明](../patch/README.md)。

从工作台根目录运行。各命令应为普通、RVV 两种模式各通过 1 项。可用 `PCL_SOURCE` 选择固定源码。失败时从终端给出的路径查看用例日志。[构建及日志](run-command.md#从配置到验证)

## 原生 RANSAC

PCL 的 `test/sample_consensus/test_sample_consensus_plane_models.cpp` 从 `test/sac_plane_test.pcd` 读取同一批 XYZ 和法线，以权重 `0.01`、阈值 `0.03` 拟合。RANSAC 的最后一次公开选点返回的内点应超过 2,000 个，后续模型系数和投影也有原生断言。

```bash
make verify TOPIC=sample_consensus/normal-plane/select-within-distance \
  TEST_FILTER=SampleConsensusModelNormalPlane.RANSAC
```

## 原生重复索引测试

- `CountAndSelectRepeatedIndices` 来自 PCL 的 `test/sample_consensus/test_sample_consensus_plane_models.cpp`。
- 17 项索引中，点 18 和点 20 各出现两次。
- 点 5 虽在平面上，但法线与平面法向垂直，加权残差约为 0.393，超过阈值 0.2。
- 公开计数应返回 4，公开选点应按输入顺序返回 `[18, 20, 18, 20]`。

```bash
make verify TOPIC=sample_consensus/normal-plane/select-within-distance TEST_FILTER=SampleConsensusModelNormalPlane.CountAndSelectRepeatedIndices
```

## 顺序与写回

起始 16 项全为外点。随后反复访问同一组乱序索引并留下一个尾段内点。应按输入顺序保留九组 `{17, 33}` 和末尾 `17`，残差逐项对应 `0.09375` 与 `π/32`。RVV 模式允许混合残差绝对差至多 `1e-4`。[用例](../test/src/case/test_ordered_residuals.cpp)

```bash
make verify TOPIC=sample_consensus/normal-plane/select-within-distance \
  TEST_FILTER=NormalPlaneSelect.OrderedResidualsAcrossChunks
```

## 阈值窄化

残差固定为 `0.125`，角度权重取零。阈值等于残差或取更小的相邻 `double` 时，两侧都排除。取更大的相邻 `double` 时普通模式选入，RVV 窄化后仍然排除。取更大的相邻 `float` 时两侧都选入，残差均为 `0.125`。[用例](../test/src/case/test_double_threshold.cpp)

```bash
make verify TOPIC=sample_consensus/normal-plane/select-within-distance \
  TEST_FILTER=NormalPlaneSelect.StrictThresholdRounding
```

## 锐角近似与归属

两点的几何距离均为 `0.125`，法线权重为 `0.5`。索引输入 `{1, 0, 1}` 在阈值 `0.847898` 时，普通输出 `{0}`，RVV 输出 `{1, 0, 1}`。阈值 `0.3842506` 时普通输出 `{0}`，RVV 输出空序列。用例同时核对重复内点的残差顺序。[选点用例](../test/src/case/test_angle_threshold.cpp) · [计数单项](../../count-within-distance/doc/test-command.md#公开入口与阈值)

```bash
make verify TOPIC=sample_consensus/normal-plane/select-within-distance \
  TEST_FILTER=NormalPlaneSelect.AngleSensitiveSelection
```

## 原生点云的残差

从 PCL 原生驱动共享的 3,283 点 PCD 取得点和法线。测试先准备单位平面系数，分别用 `0.01` 和 `0.1` 的法线权重。各组比较常用阈值、第 106 点的普通残差及它的下一个较大 `double`。常用阈值要求逐项一致。权重 0.1 时还要单独传入固定阈值 `0.06682077746737787`，要求完整下标一致，共 2,267 项且排除下标 106。仅在根据本次残差生成的临界阈值下，RVV 允许第 106 点归属变化，其普通残差距阈值至多 `1e-4`。日志分别输出多选、漏选、离阈值的最大距离及最大残差误差。[用例](../test/src/case/test_native_cloud_residuals.cpp)

```bash
make verify TOPIC=sample_consensus/normal-plane/select-within-distance \
  TEST_FILTER=NormalPlaneSelect.NativeCloudResiduals
```

## 沿用单位平面方向

测试用 `(1,1,1) / sqrt(3)` 的 `float` 表示作为平面方向和点法线。舍入后长度平方略小于 1。两种模式都选中这个点。普通角度为零，RVV 沿用原系数，混合残差约为 `3.45e-5`。若在向量入口再次归一化，会把这一项的残差变成零，触发断言。[用例](../test/src/case/test_plane_direction.cpp)

```bash
make verify TOPIC=sample_consensus/normal-plane/select-within-distance \
  TEST_FILTER=NormalPlaneSelect.UsesSuppliedPlaneDirection
```

## 同批写回

把常规内点、严格阈值边界、非单位法线和 NaN 放进同一组索引。普通模式输出 `{0, 1, 0, 0, 17}`，RVV 输出 `{0, 0, 2, 0, 17}`。点 `1` 在 RVV 中因阈值窄化落选，点 `2` 因直接使用非单位法线入选。三次出现的点 `0` 残差均与它单独处理时逐位相同。[用例](../test/src/case/test_mixed_order.cpp)

```bash
make verify TOPIC=sample_consensus/normal-plane/select-within-distance \
  TEST_FILTER=NormalPlaneSelect.KeepsOrderWithMixedInputs
```

## 点距抵消

普通路径在点积完成后才加偏移，RVV 从偏移开始融合。即使普通点积也用融合乘加，先舍入哪一项仍有区别。两组坐标在普通路径的点距都恰为零，RVV分别保留约 `1.19e-8` 和 `0.015625` 的点距。普通模式分别选中 `{0}` 和 `{1}`，RVV 在两组都返回空序列。第二组刻意放大坐标，用于暴露抵消误差随数据量级增长的情形。[用例](../test/src/case/test_cancellation.cpp) · [误差解释](../../../../../doc/topic/sample_consensus/normal-plane/select-within-distance/deferred/threshold-recheck.md#差异从哪里产生)

```bash
make verify TOPIC=sample_consensus/normal-plane/select-within-distance \
  TEST_FILTER=NormalPlaneSelect.PointDistanceRounding
```

## 混合法线与曲率

一次调用中混合单位、缩放、零和非有限法线、非有限坐标及区间外曲率。两者都应选 `{8, 1, 7, 3, 0}`。点 `8` 的曲率为 5，其手算残差包含锐角，RVV 支持 `1e-4` 的绝对容差，其余四项精确匹配。`computeVariance()` 应使用此次残差的中位数。[用例](../test/src/case/test_mixed_input.cpp)

```bash
make verify TOPIC=sample_consensus/normal-plane/select-within-distance \
  TEST_FILTER=NormalPlaneSelect.MixedNormalsAndCurvature
```

## 非单位点法线

点位于平面 `z=0`，点法线是 `(3,0,4)`，曲率为 0，基础法线权重为 0.5。普通公式归一化后得到残差约 0.322，在 0.1 的阈值下落选。RVV 直接取点积 4 并截到 1，选中索引 `0`，残差为零。两个模式的断言分别固定各自的行为。[选点用例](../test/src/case/test_non_unit_normal.cpp) · [对应计数用例](../../count-within-distance/doc/test-command.md#单位法线与非有限输入)

```bash
make verify TOPIC=sample_consensus/normal-plane/select-within-distance \
  TEST_FILTER=NormalPlaneSelect.NonUnitNormalDifference
```

## 布局回退

正常点搭配自定义 `double` 曲率。`0.5 + 2⁻³⁵` 低位应保留在 `0.09375 + 2⁻³⁹` 的残差中。[用例](../test/src/case/test_fallback_layout.cpp)

```bash
make verify TOPIC=sample_consensus/normal-plane/select-within-distance \
  TEST_FILTER=NormalPlaneSelect.FallbackLayout
```

在法线的 `normal_x` 与 `normal_y` 中间插入值为 `1` 的字段。实际方向为 `(0,0,1)`，与平面方向一致，应选中索引 `0` 并返回零残差。把三个相邻值直接当法线会读成 `(0,1,0)`，该点会错误落选。[带间隔的法线用例](../test/src/case/test_fallback_layout.cpp)

```bash
make verify TOPIC=sample_consensus/normal-plane/select-within-distance \
  TEST_FILTER=NormalPlaneSelect.IndexedGappedNormals
```

## 参数回退

权重 `1` 时，距平面 100 的平行法线点可有零残差。阈值为正无穷与 NaN 时，分别得到单个内点与空结果。[用例](../test/src/case/test_fallback_parameters.cpp)

```bash
make verify TOPIC=sample_consensus/normal-plane/select-within-distance \
  TEST_FILTER=NormalPlaneSelect.FallbackParameters
```

## 输出状态

先选一个点，再分别传入空法线指针、错长系数、拒绝模型的自定义约束和空索引。前三次应清空调用者的内点而保留原残差，空索引的有效调用应清空两份输出。[用例](../test/src/case/test_output_state.cpp)

```bash
make verify TOPIC=sample_consensus/normal-plane/select-within-distance \
  TEST_FILTER=NormalPlaneSelect.PreservesEarlyExitState
```

将模型的输入索引向量同时作为输出参数，核对调用后索引及残差均为空。这与普通入口先清空输出时的行为一致。

```bash
make verify TOPIC=sample_consensus/normal-plane/select-within-distance \
  TEST_FILTER=NormalPlaneSelect.PreservesAliasedOutput
```
