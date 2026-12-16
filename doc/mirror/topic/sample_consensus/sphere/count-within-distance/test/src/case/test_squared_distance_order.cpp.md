# 平方项求和顺序

- `SquaredDistanceOrder` 将球心设为原点，半径设为 1，阈值设为零。
- `(1, 2^-12, 2^-12)` 的两个小平方项都是 `2^-24`。
- 普通路径和默认 RVV 路径先合并这两项，得到比 1 大一个单精度间隔的平方距离，计数为 0。
- 从 x 开始的历史路径每次加完都舍入回 1，计数为 1。

[原文件](../../../../../../../../../topic/sample_consensus/sphere/count-within-distance/test/src/case/test_squared_distance_order.cpp) · [复跑命令](../../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/test-command.md) · [源码教程](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/tutorial.md)
