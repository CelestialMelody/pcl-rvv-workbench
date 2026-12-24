# 角度核的数组接口与方法名

- `Method`、`approximations` 定义核的枚举、采样方法名和数值回归门槛。数值后缀表示包含常数项在内的系数数量。方法顺序为普通侧、三个 Powell 配方、角度 LP、旧八常数。
- `Input.column` 在 acos 中使用第一列。在 acute 中依次提供 ax、ay、az、bx、by、bz。 `operation` 返回相应的数组核，数组核写回恰好 count 个角度。
- `clamped_dot` 先做一次 float 乘法，再做两次 float FMA，随后取绝对值和 1 中较小值。它也是普通锐角基线与数值对照的公共步骤。

[原文件](../../../../../../../topic/common/rvv-math/acos/experiment/acos.hpp) · [源码教程](../../../../../../topic/common/rvv-math/acos/tutorial.md) · [运行命令](../../../../../../../topic/common/rvv-math/acos/doc/run-command.md) · [文件索引](../README.md)
