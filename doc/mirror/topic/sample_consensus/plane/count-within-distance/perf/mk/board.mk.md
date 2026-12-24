# 板卡采样与离线入口

V1 的批次目录为 `v1-wide`，避免与旧阈值实现共用运行编号入口。

`board-benchmark` 为版本、任务和 `RUN_ID` 在 `log/topic/<TOPIC>/versions/<version>/<BENCH>/` 建立运行目录，冻结采样计划，构建两份独立 ELF 和反汇编，交给主题 workflow 采样。`report`、`report-detail` 和 `plot` 读取同一批次复算；正式采样时从命令页持有 Jupiter 公用锁。

[源文件](../../../../../../../../topic/sample_consensus/plane/count-within-distance/perf/mk/board.mk) · [运行命令](../../../../../../../../topic/sample_consensus/plane/count-within-distance/doc/run-command.md)

离线目标通过 [`board_replay`](../../../../../../mk/env.mk.md#离线命令的版本参数) 区分调用方指定的 `TOPIC_VERSION` 和主题默认值。只给运行号时，在支持的版本目录中查找唯一批次。重号时指定版本再查。
