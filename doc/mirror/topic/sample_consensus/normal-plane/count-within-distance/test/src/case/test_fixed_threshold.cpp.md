# 固定阈值检查普通和向量计数

`FixedThreshold` 复用原生测试驱动中的点云和法线，把平面四个系数同时除以前三项的长度。阈值采用目标 Release 下标 106 的普通残差，固定为双精度常量。使用严格小于比较时，等于阈值的点应排除。先检查完整点云，再单独检查下标 106。这是工作台针对目标构建的回归用例。

[测试源码](../../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/test/src/case/test_fixed_threshold.cpp) · [单项命令](../../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/doc/test-command.md#固定阈值下的内点数)
