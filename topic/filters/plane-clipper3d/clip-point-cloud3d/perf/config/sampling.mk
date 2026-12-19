# make board-benchmark 读取整云及显式子集的访问数、轮数、计时和预热参数。
# 说明：doc/mirror/topic/filters/plane-clipper3d/clip-point-cloud3d/perf/config/sampling.mk.md
ifneq ($(filter subset-%,$(BENCH)),)
BOARD_SIZES ?= 63 64 65 256 1024 4096 16384 65536 262144
else
BOARD_SIZES ?= 64 128 256 1024 4096 16384 65536 262144 1048576
endif
BOARD_ROUNDS ?= 8
BOARD_ITERATIONS ?= 32
BOARD_WARMUP ?= 8
