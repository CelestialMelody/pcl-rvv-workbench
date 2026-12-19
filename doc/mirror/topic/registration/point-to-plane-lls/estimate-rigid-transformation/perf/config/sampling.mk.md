# 板卡采样默认值

board-benchmark 读取本文件设置一批输入规模及计时轮数。命令行可以在创建批次前覆盖字段[^source]。

```make
BOARD_SIZES ?= 63 64 65 257 1024 4096 16384 65536 131073 262144
BOARD_ROUNDS ?= 5
BOARD_ITERATIONS ?= 12
BOARD_WARMUP ?= 3
```

其中 64 是整云与索引实现向量路径的第一档，65 和 131073 各引入短尾。默认每个任务会生成十档、五轮、两种模式共 100 条样本。[复跑入口](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/run-command.md#在板卡上计时)

## 参考资料

[^source]: [原文件](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/perf/config/sampling.mk)
