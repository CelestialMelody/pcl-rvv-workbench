# make board-benchmark TOPIC=sample_consensus/normal-plane/count-within-distance 读取以下设置。
# 覆盖 e32m2 的 16 通道边界、尾段和实际点云常见的千点至万点规模。
# 说明见 doc/mirror/topic/sample_consensus/normal-plane/count-within-distance/perf/config/sampling.mk.md。
BOARD_SIZES ?= 15 16 17 32 33 128 512 1024 4096 16384 65536
BOARD_ROUNDS ?= 8
BOARD_ITERATIONS ?= 128
BOARD_WARMUP ?= 16
