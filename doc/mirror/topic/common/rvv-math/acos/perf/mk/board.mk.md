# 实板任务与回看入口

- 由主题 Makefile 加载。先用选定的性能程序配置核对输入，再分配编号并保存编译、链接和反汇编证据，最后交给 Python 工作流采集。
- `make board-benchmark TOPIC=common/rvv-math/acos BENCH=acos` 启动一批采样。 `report`、`report-detail`、`plot` 读取同范围的 `RUN_ID`。

[原文件](../../../../../../../../topic/common/rvv-math/acos/perf/mk/board.mk) · [源码教程](../../../../../../../topic/common/rvv-math/acos/tutorial.md) · [运行命令](../../../../../../../../topic/common/rvv-math/acos/doc/run-command.md) · [文件索引](../../README.md)
