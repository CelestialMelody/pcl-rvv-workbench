# 实板采集与离线入口

`board-benchmark` 建立指定的 `RUN_ID` 后先构建计数程序并记录反汇编，再由 `workflow.py collect` 上传程序、获取两方法的配对样本。

- `plot` 从同批原始样本复算后输出两种版式。
- PCL 直编和 `SPHERE_CURRENT_VERSION` 指定的补丁都可在启用 `PUBLISH_REPORT` 时导出简报及论文版图。
- 当前正文图表来自 `TOPIC_VERSION=pcl` 的板卡批次。

[原文件](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/perf/mk/board.mk) · [复跑命令](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/run-command.md) · [源码教程](../../../../../../../topic/sample_consensus/sphere/count-within-distance/tutorial.md)

离线目标通过 [`board_replay`](../../../../../../mk/env.mk.md#离线命令的版本参数) 区分调用方指定的 `TOPIC_VERSION` 和主题默认值。只给运行号时，在支持的版本目录中查找唯一批次。重号时指定版本再查。
