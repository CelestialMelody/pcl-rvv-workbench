# sampling.mk

[原文件](../../../../../../../../topic/sample_consensus/circle2d/select-within-distance/perf/config/sampling.mk) · [运行入口](../../../../../../../../topic/sample_consensus/circle2d/select-within-distance/doc/run-command.md)

`BOARD_SIZES` 为索引数，默认八档。每条默认预热三次、计时十六次，五轮轮换顺序。命令行可覆盖。`BOARD_LOCK` 指向所有副本共享的绝对锁文件。归一化读取原记录，不采用新采样参数。
