# 由主题 make board-benchmark 读取，覆盖 16 点分流、短尾与百万点负载。
# 文件说明见 doc/mirror/topic/common/transforms/transform-point-cloud/perf/config/sampling.mk.md。
BOARD_SIZES ?= 15 16 17 33 128 512 2048 8192 32768 131072 524288 1000000
BOARD_ROUNDS ?= 6
BOARD_ITERATIONS ?= 20
BOARD_WARMUP ?= 3
