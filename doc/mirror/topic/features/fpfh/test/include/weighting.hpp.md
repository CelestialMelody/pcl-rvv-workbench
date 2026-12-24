# 估计器类型和普通加权的独立参考

`standard_reference()` 先生成邻居条目 × 箱数的 float 乘积矩阵，跳过零距离。随后按邻居、箱的顺序求 double 段和，按箱分别累加 float 输出，再使用 double 归一系数，最后窄化到 float。分段起点随前一段的列数推进。

`Estimator` 选择输入点型、法线点型与完整描述子的输出点型。工作台单测加权成员时，输出是动态 `Eigen::VectorXf`，长度取三段实际列数之和。完整特征计算把向量复制到输出点时，`FPFHSignature33` 的数组只能容纳 33 个值。

变长用例和性能驱动共用普通浮点参考。性能驱动以 `1e-5` 核对非默认分段与该参考的逐箱绝对误差，默认 11/11/11 使用 `2e-4`。另以 `2e-4` 对照[双精度数学参考](../../perf/include/weighting_data.hpp.md)。

[源码](../../../../../../../topic/features/fpfh/test/include/weighting.hpp) · [运行与检查](../../../../../../../topic/features/fpfh/doc/run-command.md)
