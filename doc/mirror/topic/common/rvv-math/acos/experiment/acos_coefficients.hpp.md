# 编译使用的 float32 系数

- 标准多项式的数组次序为 q0 到最高次项，Horner 从末元素读取。 标量和 RVV 的核读取同组常量。
- `powell_5`、`powell_6`、`powell_8` 和 `angle_lp_6` 对应工作台拟合脚本的量化输出。`nelder_mead_8` 使用拟合 JSON 中 `source_decimal_format` 的位型，与 PCL SIMD 的八位小数字面量一致。
- 十六进制 float 字面量直接固定 binary32 位型。修改数组会改变下一次构建后的实验候选，应从拟合输出和完整域验证核对依据。

[原文件](../../../../../../../topic/common/rvv-math/acos/experiment/acos_coefficients.hpp) · [源码教程](../../../../../../topic/common/rvv-math/acos/tutorial.md) · [运行命令](../../../../../../../topic/common/rvv-math/acos/doc/run-command.md) · [文件索引](../README.md)
