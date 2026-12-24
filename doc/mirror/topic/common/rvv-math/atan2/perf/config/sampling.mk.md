# 轮换计划

[原文件](../../../../../../../../topic/common/rvv-math/atan2/perf/config/sampling.mk) · [运行入口](../../../../../../../../topic/common/rvv-math/atan2/doc/run-command.md)

board-benchmark 读取十档规模，每五轮各方法在每个顺位出现一次。覆盖轮数会改变每档样本量。

```text
BOARD_ROUNDS ?= 10
```

## 三方法对照

默认算法任务保留原轮数。三方法任务每档九轮，每个方法在三个顺位各出现三次。 [执行 atan2-register 或 atan2-mixed](../../../../../../../../topic/common/rvv-math/atan2/doc/run-command.md#对照数组和寄存器)。
