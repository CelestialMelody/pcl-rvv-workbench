# 选点板卡入口

补丁版本的板卡批次在主题日志下按 `versions/v1`、`versions/v2`、`versions/v3` 分开。直接编译版仍在 `pcl` 下，保留原批次的查找方式。

`board-benchmark` 核对依赖并冻结尺寸、轮数、预热次数和计时遍数。它为当前批次重新准备两个 ELF 和反汇编，将输出交给共用采样器。`print-run-dir` 定位原始样本，离线目标由 `workflow.py` 读回 `RUN_ID` 对应的记录。当前实现的 `plot` 读取发布开关。

[原文件](../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/perf/mk/board.mk) · [运行命令](../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/doc/run-command.md) · [采样配置](../config/sampling.mk.md) · [板卡工作流](../util/workflow.py.md)

离线目标通过 [`board_replay`](../../../../../../mk/env.mk.md#离线命令的版本参数) 区分调用方指定的 `SELECT_VERSION` 和主题默认值。只给运行号时，在支持的版本目录中查找唯一批次。重号时指定版本再查。
