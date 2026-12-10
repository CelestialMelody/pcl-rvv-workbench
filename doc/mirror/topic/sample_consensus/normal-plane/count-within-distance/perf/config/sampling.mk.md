# 法线平面计数的采样设置

板卡构建片段读入本文件。默认 11 个索引规模包含 e32m2 在 VLEN 256 下的 16 项边界和若干较大规模。每档 8 轮，每条样本默认预热 16 次并计时 128 次。[配置源文件](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/perf/config/sampling.mk) · [板卡入口](../mk/board.mk.md)

在 `make board-benchmark` 中给 `BOARD_ITERATIONS=32` 即可复现主题报告的计时次数。规模、轮数、计时和预热次数都记在 `context.json`，可用 `report-detail` 查看。[运行命令](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/doc/run-command.md#预计算角度的对照)
