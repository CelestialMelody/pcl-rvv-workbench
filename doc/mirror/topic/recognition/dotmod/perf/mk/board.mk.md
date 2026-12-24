# 双程序的板卡与重放入口

读取 sampling.mk，向主题 workflow.py 传入板卡采样与重放参数。report、report-detail 和 plot 使用相同的运行编号。离线检查时设 PUBLISH_REPORT=0。分组采样和重放由主题 Makefile 单独分发。

[原文件](../../../../../../../topic/recognition/dotmod/perf/mk/board.mk) · [运行说明](../../../../../../../topic/recognition/dotmod/doc/run-command.md)

离线目标通过 [`board_replay`](../../../../../mk/env.mk.md#离线命令的版本参数) 区分调用方指定的 `TOPIC_VERSION` 和主题默认值。只给运行号时，按批次记录的版本回看。
