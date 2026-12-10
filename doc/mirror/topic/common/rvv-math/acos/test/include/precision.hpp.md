# 精度夹具与统计

- `Pairs` 将向量对转换成六列 float32，列次序与 `Input` 对应。 `geometric_angle` 用 long double 向量积和点积的 atan2 求独立几何角。
- `checked_operation` 检查编译模式是否提供预期函数。 `Error` 分别记录最大绝对差和与舍入参考的最大 ULP，保留输入位型和最坏下标。

[原文件](../../../../../../../../topic/common/rvv-math/acos/test/include/precision.hpp) · [源码教程](../../../../../../../topic/common/rvv-math/acos/tutorial.md) · [运行命令](../../../../../../../../topic/common/rvv-math/acos/doc/run-command.md) · [文件索引](../../README.md)
