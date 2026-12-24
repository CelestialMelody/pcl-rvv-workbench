# 法线平面板卡采样入口

`board-benchmark` 以本批的 `BENCH`、`COUNT_VERSION` 和 `RUN_ID` 检查配置，运行性能构建及反汇编，再配对采集普通模式和选定版本的 RVV 模式。每个批次用独立的 `BUILD_ROOT`，编译、链接和汇编记录随该批保存。`report-detail` 和 `plot` 读取已保存的样本和汇总，可通过 `print-run-dir` 定位 `board/` 目录。[构建片段源码](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/perf/mk/board.mk) · [采样和离线命令](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/doc/run-command.md#新建板卡采样)

例如用 `BENCH=count-precomputed-angle-ordered` 采集后，离线命令传同一 `BENCH`。省略 `RUN_ID` 时，工作流读取该任务、该版本的最新批次指针。[采样条件](../config/sampling.mk.md) · [板卡工作流](../util/workflow.py.md)

离线目标通过 [`board_replay`](../../../../../../mk/env.mk.md#离线命令的版本参数) 区分调用方指定的 `COUNT_VERSION` 和主题默认值。只给运行号时，按批次记录的版本回看。
