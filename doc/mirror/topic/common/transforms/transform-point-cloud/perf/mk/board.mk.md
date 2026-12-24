# 板卡采集与报告入口

为 `check-board`、`board-benchmark` 和离线命令提供所选版本、任务及采样计划。采样前创建独立批次，通过 `perf-asm` 构建并核对最终二进制，再调用共用工作流部署和采样。

`RUN_ID` 确定构建、日志、样本和报告所在批次。省略时，离线查询读取所选版本及任务的最近尝试。当前版本由主题 Makefile 的 `TRANSFORM_CURRENT_VERSION` 给出，它的 `plot` 可以导出正文用的图和简报。其他版本的图写入各自的批次目录。

[原文件](../../../../../../../../topic/common/transforms/transform-point-cloud/perf/mk/board.mk) · [采集与报告](../../../../../../../../topic/common/transforms/transform-point-cloud/doc/run-command.md)

离线目标通过 [`board_replay`](../../../../../../mk/env.mk.md#离线命令的版本参数) 区分调用方指定的 `TOPIC_VERSION` 和主题默认值。只给运行号时，在支持的版本目录中查找唯一批次。重号时指定版本再查。
