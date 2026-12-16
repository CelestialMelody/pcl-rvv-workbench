# 板卡分档与调用次数

`make board-benchmark` 读取 `BOARD_SIZES`、`BOARD_ROUNDS`、`BOARD_ITERATIONS` 与 `BOARD_WARMUP`。默认 11 个索引规模，各 6 轮，每条样本执行 30 次计时调用与 5 次预热。

报告使用 `BOARD_ITERATIONS=200` 复测全部 11 档。只看跨过 16 项的开销时，可将 `BOARD_SIZES` 设为 `15 16 17`。

[原文件](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/perf/config/sampling.mk) · [复跑命令](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/run-command.md) · [源码教程](../../../../../../../topic/sample_consensus/sphere/count-within-distance/tutorial.md)
