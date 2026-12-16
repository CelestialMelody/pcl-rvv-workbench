# 球壳阈值的单精度舍入

`DoubleThresholdBounds` 以不同半径各构造一个轴向点。`1.5 - 0x1.4p-25` 转成单精度时等于 1.5。

半径 2 与点距 0.5 验证内界，半径 0.5 与点距 2 验证外界。

两组输入在普通实现和双精度界限实现中均得到 0。先将阈值转为单精度时，两组均得到 1。

[原文件](../../../../../../../../../topic/sample_consensus/sphere/count-within-distance/test/src/case/test_double_threshold.cpp) · [复跑命令](../../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/test-command.md) · [源码教程](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/tutorial.md)
