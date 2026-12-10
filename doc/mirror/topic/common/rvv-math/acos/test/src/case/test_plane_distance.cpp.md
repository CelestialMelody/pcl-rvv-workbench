# 锐角误差到平面距离的传播

- `PlaneDistance.FixedWeightAndThreshold` 把已测锐角乘固定权重 0.5，欧氏距离固定为 0.125。比较公式距离、量化后距离和阈值两侧的内点结果。
- 显式 RVV 模式还用向量指令验证该表达式和严格小于。该输入用于法线平面阶段复现临界阈值。

[原文件](../../../../../../../../../topic/common/rvv-math/acos/test/src/case/test_plane_distance.cpp) · [源码教程](../../../../../../../../topic/common/rvv-math/acos/tutorial.md) · [运行命令](../../../../../../../../../topic/common/rvv-math/acos/doc/run-command.md) · [文件索引](../../../README.md)
