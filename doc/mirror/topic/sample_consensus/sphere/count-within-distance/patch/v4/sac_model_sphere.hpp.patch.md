# 按普通路径的顺序累加平方距离

- 公开入口检查模型、索引宽度、点型和整云的偏移范围。
- 向量路径按索引加载三列坐标，调用 `sqr_distRVV_f32m2()` 计算每个点到球心的平方距离。
- `z_squared` 保存 z 差值的平方，`yz_squared` 用一次融合乘加加入 y 差值的平方。
- 第二次融合乘加再加入 x 差值的平方，与当前普通构建中三维 `squaredNorm()` 的分组一致。
- 球心为零时，点 `(1, 2^-12, 2^-12)` 的平方距离为 `1 + 2^-23`，超过外界 1。
- 循环前用双精度构造球壳界限，循环内按闭区间比较并统计掩码置位数。

[原文件](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/patch/v4/sac_model_sphere.hpp.patch) · [单项测试](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/test-command.md#阈值和计算次序) · [计算过程](../../../../../../../topic/sample_consensus/sphere/count-within-distance/tutorial.md#球壳边界)
