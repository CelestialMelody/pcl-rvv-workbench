# 板卡采样默认值

主题的 `board-benchmark` 读取本文件。15、16、17 及 33 点覆盖分流和末批，较大档位延伸至一百万点。

```make
BOARD_ROUNDS ?= 6
BOARD_ITERATIONS ?= 20
BOARD_WARMUP ?= 3
```

一档两种方法各运行 6 轮。每条样本计时 20 次公开调用，预热 3 次。

[原文件](../../../../../../../../topic/common/transforms/transform-point-cloud/perf/config/sampling.mk) · [实板命令](../../../../../../../../topic/common/transforms/transform-point-cloud/doc/run-command.md)
