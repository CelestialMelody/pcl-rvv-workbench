# make board-benchmark 读取两种保留率共用的点数、轮数、计时和预热参数。
# 说明：doc/mirror/topic/filters/plane-clipper3d/clip-point-cloud3d/perf/config/sampling.mk.md
BOARD_SIZES ?= 64 128 256 1024 4096 16384 65536 262144 1048576
BOARD_ROUNDS ?= 8
BOARD_ITERATIONS ?= 32
BOARD_WARMUP ?= 8
