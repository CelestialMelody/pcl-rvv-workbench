# FPFH 加权采样规模以邻居条目计，每次迭代调用一次加权入口。
# 在工作台根运行 make board-benchmark TOPIC=features/fpfh，可从命令行覆盖。
# 4–128 个邻居，倍增档之间各取一个中间档。
BOARD_SIZES ?= 4 6 8 12 16 24 32 48 64 96 128
BOARD_ROUNDS ?= 6
BOARD_ITERATIONS ?= 32768
BOARD_WARMUP ?= 2048
