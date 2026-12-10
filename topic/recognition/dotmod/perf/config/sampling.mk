# 图像宽度（格）。图高为宽度的 3/4，模板为 24×16 格。
# 从工作台根运行 make board-benchmark TOPIC=recognition/dotmod，可覆盖以下参数。
BOARD_SIZES ?= 32 48 64 96 128 192 256 320 384 448 512
BOARD_ROUNDS ?= 6
BOARD_ITERATIONS ?= 3
BOARD_WARMUP ?= 1
