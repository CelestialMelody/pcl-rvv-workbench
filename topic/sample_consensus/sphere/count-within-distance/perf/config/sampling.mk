# make board-benchmark 读取档位、配对轮数和每条样本的调用次数。
# 说明见 doc/mirror/topic/sample_consensus/sphere/count-within-distance/perf/config/sampling.mk.md。
BOARD_SIZES ?= 8 15 16 17 64 256 1024 8192 65536 262144 1000000
BOARD_ROUNDS ?= 6
BOARD_ITERATIONS ?= 30
BOARD_WARMUP ?= 5
