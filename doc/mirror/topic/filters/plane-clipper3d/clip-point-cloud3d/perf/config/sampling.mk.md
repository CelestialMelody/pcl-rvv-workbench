# 板卡采样默认值

`make board-benchmark` 读取整云及子集任务的采样计划。可在 Make 命令行覆盖。[原文件](../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/perf/config/sampling.mk)

## 规模与轮数

```make
ifneq ($(filter subset-%,$(BENCH)),)
BOARD_SIZES ?= 63 64 65 256 1024 4096 16384 65536 262144
else
BOARD_SIZES ?= 64 128 256 1024 4096 16384 65536 262144 1048576
endif
BOARD_ROUNDS ?= 8
BOARD_ITERATIONS ?= 32
BOARD_WARMUP ?= 8
```

整云默认 64 点起测，最大档为 1,048,576 点。子集从 63 项起测，最大档为 262,144 次访问。每档执行 8 轮配对，32 次调用计时，8 次调用用于预热。例如 `BOARD_ROUNDS=4` 使每档采集 4 轮。[运行与核对](../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/run-command.md#采集板卡样本)
