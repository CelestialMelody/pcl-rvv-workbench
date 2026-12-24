# 板卡采样与报告入口

从工作台根目录的主题命令调用。按 `TOPIC_VERSION` 为构建和报告指定本次实现，使用 `RUN_ID` 定位板卡记录。当前寄存器内累加实现允许发布配对报告附件，专用实现的历史报告附件独立归档，离线命令仍可按运行编号重绘旧记录。

[板卡 Make 入口](../../../../../../../topic/features/fpfh/perf/mk/board.mk) · [板卡测量命令](../../../../../../../topic/features/fpfh/doc/run-command.md#板卡测量与报告)

离线目标通过 [`board_replay`](../../../../../mk/env.mk.md#离线命令的版本参数) 区分调用方指定的 `TOPIC_VERSION` 和主题默认值。只给运行号时，按批次记录的版本回看。
