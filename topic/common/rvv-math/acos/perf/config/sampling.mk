# 采样覆盖 Jupiter e32m2 的 16 lane 边界、整段和尾段。
# make board-benchmark TOPIC=common/rvv-math/acos 读取。可用命令行覆盖。
BOARD_SIZES ?= 15 16 17 32 33 64 256 1024 4096 16384
# 六个方法轮换两轮完整顺位。
BOARD_ROUNDS ?= 12
BOARD_ITERATIONS ?= 512
BOARD_WARMUP ?= 8
# 文件说明见 doc/mirror/topic/common/rvv-math/acos/perf/config/sampling.mk.md。
