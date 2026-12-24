# 标量与 RVV 角度数组核

- `acos_auto` 循环调用 double acos。 `acute_auto` 先计算 float32 点积和截断，再调用 double acos。两者均将结果存成 float32。
- `run_rvv` 按实际 vl 处理剩余数据。 锐角范围先算截断点积，各约化候选再共用 `horner` 和开方重构。旧八常数保留两个二次式和平方根内的线性式。
- 用 `make perf-asm TOPIC=common/rvv-math/acos BENCH=acos` 或 `BENCH=acute` 核对最终热函数。符号名后缀对应 `Method`，同序标量由 `scalar_acos` 选择。

[原文件](../../../../../../../topic/common/rvv-math/acos/experiment/acos.cpp) · [源码教程](../../../../../../topic/common/rvv-math/acos/tutorial.md) · [运行命令](../../../../../../../topic/common/rvv-math/acos/doc/run-command.md) · [文件索引](../README.md)
