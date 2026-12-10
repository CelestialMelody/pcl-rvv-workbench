# 锐角近似与归属用例

`AngleSensitiveSelection` 固定几何点距为 `0.125`、基础权重为 `0.5`，用法线 `(0.6,0,0.8)` 与 `(1,0,0)` 得到两个不同的角度。索引序列为 `{1,0,1}`。阈值 `0.847898` 落在正交法线的两种残差之间，普通保留 `{0}`，RVV 保留 `{1,0,1}`。阈值 `0.3842506` 落在另一条法线的两种残差之间，普通保留 `{0}`，RVV 返回空序列。断言同时检查残差与重复索引的对应关系。

[测试源码](../../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/test/src/case/test_angle_threshold.cpp) · [单项命令](../../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/doc/test-command.md#锐角近似与归属)
