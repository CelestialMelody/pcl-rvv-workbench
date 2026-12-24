# 说明见 doc/mirror/topic/sample_consensus/circle2d/get-distances-to-model/perf/config/sampling.mk.md。
BOARD_SIZES ?= 16 32 64 256 1024 4096 16384 65536
BOARD_ROUNDS ?= 5
BOARD_ITERATIONS ?= 16
BOARD_WARMUP ?= 3
BOARD_LOCK ?= $(ROOT)/build/jupiter-board-sampling.lock
