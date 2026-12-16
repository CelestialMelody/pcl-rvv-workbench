# 由 make board-benchmark 读取，规模涵盖 64 点分流、短尾和既有对照档位。
# 文件说明见 doc/mirror/topic/registration/point-to-plane-lls/estimate-rigid-transformation/perf/config/sampling.mk.md。
BOARD_SIZES ?= 63 64 65 257 1024 4096 16384 65536 131073 262144
BOARD_ROUNDS ?= 5
BOARD_ITERATIONS ?= 12
BOARD_WARMUP ?= 3
