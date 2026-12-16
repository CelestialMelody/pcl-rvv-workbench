# 正阈值下的平方距离累加

- `PositiveThresholdSquaredDistanceOrder` 对点 `(1, 2^-12, 2^-12)` 使用半径 0.75 和阈值 0.25。
- 球壳平方外界恰为 1。
- 普通路径和默认 RVV 路径都得到平方距离 `1 + 2^-23`，计数为 0。
- 将阈值分别减去和加上 `2^-24` 后，两种模式均依次返回 0 和 1。
- 使用 32 位索引的早期 RVV 路径在阈值 0.25 时得到平方距离 1，计数为 1。

[原文件](../../../../../../../../../topic/sample_consensus/sphere/count-within-distance/test/src/case/test_positive_threshold_order.cpp) · [单项测试](../../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/test-command.md#阈值和计算次序)
