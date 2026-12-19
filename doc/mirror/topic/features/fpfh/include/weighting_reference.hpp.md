# 普通加权的独立参考

`standard_reference()` 先生成邻居条目 × 箱数的 float 乘积矩阵，跳过零距离。随后按邻居、箱的顺序求 double 段和，按箱分别累加 float 输出，再使用 double 归一系数，最后窄化到 float。分段起点随前一段的列数推进。

变长行为测试与性能程序共用此参考，逐箱容差是 `1e-5`。双精度数学参考单独由 `WeightingData::reference()` 计算。

[源码](../../../../../../topic/features/fpfh/include/weighting_reference.hpp) · [运行与检查](../../../../../../topic/features/fpfh/doc/run-command.md)
