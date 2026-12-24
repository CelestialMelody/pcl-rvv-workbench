# 从输入长度推算板卡样本数


[查看原文件](../../../../../../../../topic/common/rvv-math/log/perf/config/sampling.mk) · [运行与核对](../../../../../../../../topic/common/rvv-math/log/doc/run-command.md)

board-benchmark 默认从 15、16、17 项比较第一段尾批边界。改变规模时另取运行编号，离线报告沿用原计划。

```
BOARD_SIZES ?= 15 16 17 32 33 64 256 1024 4096 16384
```

默认每档十轮、每轮五个方法，因此整批应有 500 行样本。每行计时 512 次，另有 8 次预热。17 项的一条记录实际计时 8,704 个输入。短档专门检验多一批的代价，不能丢掉其中的 16 项对照。

[继续阅读 perf/mk/board.mk](../mk/board.mk.md)
