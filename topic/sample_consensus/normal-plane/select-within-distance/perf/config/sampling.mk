# 由本主题 make board-benchmark 读取。点数覆盖 16 项向量边界、尾段与千点以上规模。
# 说明见 doc/mirror/topic/sample_consensus/normal-plane/select-within-distance/perf/config/sampling.mk.md。
BOARD_SIZES ?= 15 16 17 32 33 128 512 2048 4096 16384 65536
BOARD_ROUNDS ?= 8
BOARD_ITERATIONS ?= 128
BOARD_WARMUP ?= 16
