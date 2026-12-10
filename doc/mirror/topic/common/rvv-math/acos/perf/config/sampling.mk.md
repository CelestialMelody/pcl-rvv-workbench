# 采集的规模、轮次和遍数

- `perf/mk/board.mk` 在每次 Make 执行时读取。默认包含 16、32 边界两侧与更大规模，共十档。
- 默认每样本 512 计时遍、8 预热遍。六个方法采 12 轮，每方法两次占据每个顺位。命令行可用 `BOARD_SIZES`、`BOARD_ROUNDS`、`BOARD_ITERATIONS`、`BOARD_WARMUP` 覆盖。

[原文件](../../../../../../../../topic/common/rvv-math/acos/perf/config/sampling.mk) · [源码教程](../../../../../../../topic/common/rvv-math/acos/tutorial.md) · [运行命令](../../../../../../../../topic/common/rvv-math/acos/doc/run-command.md) · [文件索引](../../README.md)
