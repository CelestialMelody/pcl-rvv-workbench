# 点积次序与复判测试

`DotOrder` 用 2²⁴ 项抵消和 d=1 区分先加 d 与最后加 d。`FusedBoundary` 固定临界阈值，检查单项、重复 17 次以及 65 项恒等输入。`PerPointAndBatchBoundaries` 对固定种子的 12 轮各 67 点数据围绕普通残差验证单点、全批。测试用 `std::fma` 构造独立融合参考，并记录相对于普通路径的临界差异及距高精度阈值的大小；`MixedMagnitudeAndNonfinite` 覆盖很小和很大坐标、非有限项及混合重复。

[源文件](../../../../../../../../../topic/sample_consensus/plane/count-within-distance/test/src/case/test_dot_order.cpp) · [单项测试](../../../../../../../../../topic/sample_consensus/plane/count-within-distance/doc/test-command.md) · [实现教程](../../../../../../../../topic/sample_consensus/plane/count-within-distance/tutorial.md)
