# acos 的网格、端点和域外测试

- `HistoricalGrid` 构造上端为 0.999f 的等距网格，`Domain` 使用等距和固定种子的均匀 float32 输入。 `EndpointsAndAdjacentFloats` 从 0.999f 和 1 用 `nextafter` 取得邻点。 `SpecialValues` 检查混合通道与域外行为。
- 以长精度 acos 校验绝对弧度误差，并与同序 FMA 标量逐位核对。可用 `PCL_MATH_ABS_LIMIT=1e-12` 和 `TEST_FILTER=AcosAccuracy.HistoricalGrid` 观察超限失败。

[原文件](../../../../../../../../../topic/common/rvv-math/acos/test/src/case/test_acos_accuracy.cpp) · [源码教程](../../../../../../../../topic/common/rvv-math/acos/tutorial.md) · [运行命令](../../../../../../../../../topic/common/rvv-math/acos/doc/run-command.md) · [文件索引](../../../README.md)
