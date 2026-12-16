# 原生 PCD 的选点归属及残差

`NativeCloudResiduals` 从原生平面驱动取得 3,283 个点及其法线，用普通 `getDistancesToModel()` 构造参考序列。先单位化平面系数，再分别给定 `0.01` 和 `0.1` 的法线权重。各测常用阈值及两个紧贴索引 `106` 参考残差的阈值。对照有序索引集合时，权重 0.1 另测固定阈值 `0.06682077746737787`，严格检查 2,267 个有序下标并排除下标 106。仅在随本次残差生成的临界阈值下允许索引 `106` 变化。输出分列记录多选、漏选、差异项距离阈值的绝对差及保存残差的最大绝对差。

[测试源码](../../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/test/src/case/test_native_cloud_residuals.cpp) · [单项命令](../../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/doc/test-command.md#原生点云的残差)
