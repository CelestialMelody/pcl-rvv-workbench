# 跨步 xyz 实板采样的默认规模和遍历次数。
# 输出给 perf/mk/board.mk，使用 make board-benchmark 运行。
# 文件说明：doc/mirror/topic/common/rvv-point-kernel/perf/config/sampling.mk.md
BOARD_SIZE_LOG2_MIN ?= 10
BOARD_SIZE_LOG2_MAX ?= 20
# 显式点数列表优先，用于指定不规则规模。
BOARD_SIZES ?=
BOARD_ROUNDS ?= 6
BOARD_ITERATIONS ?= 128
BOARD_WARMUP ?= 1
