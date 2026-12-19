# 按箱块在寄存器内累加的统一加权

公开入口按输入布局和索引约定尝试同一个 RVV 实现。段和箱块是外层循环，float 箱值及 double 贡献和在邻居循环中留于向量寄存器，邻居遍历完成后写出箱块和横向归约。

[源码补丁](../../../../../../../topic/features/fpfh/patch/v3/fpfh.hpp.patch) · [实现教程](../../../../../../topic/features/fpfh/tutorial.md)
