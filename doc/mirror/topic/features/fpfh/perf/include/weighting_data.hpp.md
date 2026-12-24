# 加权性能输入和数学参考

`WeightingData` 分别按三段列数生成 `2 × neighbors` 行矩阵，距离首项为零。`reverse_odd` 保留原倒序奇数行输入。`sequential` 使用连续逻辑行，`scattered` 以种子 42 打乱物理行位置，同时移动矩阵的对应逻辑行，保持参与计算的逻辑箱值和距离序列相同。

`reference()` 以箱为外层做 double 除法与累加，再独立按段归一化。测量程序还用[普通浮点参考](../../test/include/weighting.hpp.md)检查优化结果是否接近原有浮点运算顺序。两个参考均在计时前算好。`checked_error()` 检查向量长度、逐箱绝对误差、有限值，返回最大误差及其输出下标。

[源码](../../../../../../../topic/features/fpfh/perf/include/weighting_data.hpp) · [运行与检查](../../../../../../../topic/features/fpfh/doc/run-command.md)
