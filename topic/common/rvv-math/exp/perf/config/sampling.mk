# 采样覆盖 Jupiter e32m2 的 16 lane 边界、整段和尾段。
# make board-benchmark TOPIC=common/rvv-math/exp 读取。可用命令行覆盖。
BOARD_SIZES ?= 9 15 16 17 32 33 64 256 1024 4096
# 六个方法轮换两轮完整顺位。
ifneq ($(BENCH),exp)
BOARD_ROUNDS ?= 9
endif
BOARD_ROUNDS ?= 12
BOARD_ITERATIONS ?= 512
BOARD_WARMUP ?= 8
# 文件说明见 doc/mirror/topic/common/rvv-math/exp/perf/config/sampling.mk.md。
