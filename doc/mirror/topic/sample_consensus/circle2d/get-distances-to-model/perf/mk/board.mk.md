# board.mk

[原文件](../../../../../../../../topic/sample_consensus/circle2d/get-distances-to-model/perf/mk/board.mk) · [运行入口](../../../../../../../../topic/sample_consensus/circle2d/get-distances-to-model/doc/run-command.md)

`board-benchmark` 先冻结计划并构建，再用 flock 包住 collect。`ARCHIVE=main` 使用 archive-main 子目录，与双程序分开。`normalize` 在主机读取 SAMPLE_FILE。`PUBLISH_REPORT=0` 只写运行目录，发布时归档目录含批次类别前缀，避免覆盖双程序图。

三程序系列仅供历史重放。`series-check`、`series-report` 和 `series-plot` 在锁外使用相同 SERIES 和 RUN_ID。新规模批不经过历史四档的 normalize。
