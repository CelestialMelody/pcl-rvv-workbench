# 长度与轮次

[原文件](../../../../../../../../topic/common/rvv-math/exp/perf/config/sampling.mk) · [运行步骤](../../../../../../../../topic/common/rvv-math/exp/doc/run-command.md)

board.mk 在构建计划时读入。16 项正好装满本板 e32m2，17 项触发第二批。每轮六个方法各一次，12 轮走完两遍起始顺序。短批覆盖这些变量后须用新编号保存。

```make
BOARD_SIZES ?= 9 15 16 17 32 33 64 256 1024 4096
# 六个方法轮换两轮完整顺位。
BOARD_ROUNDS ?= 12
BOARD_ITERATIONS ?= 512
BOARD_WARMUP ?= 8
```

## 三方法对照

默认算法任务保留原轮数。三方法任务每档九轮，每个方法在三个顺位各出现三次。 [执行 exp-register 或 exp-mixed](../../../../../../../../topic/common/rvv-math/exp/doc/run-command.md#对照数组和寄存器)。
