# 采样、统计复算与绘图

新 V1 的构建信息标注残差扩宽。没有这一标记的原 V1 及测量时的 V7 保留独立的历史名称。

`board.mk` 传入补丁版本、`BENCH` 和动作。本文件复用 `BoardWorkflow`，核对编译命令、头依赖、每条样本的独立计数与云大小，使用同轮配对统计输出耗时和加速比。绘图取同一组中位数、最小值和最大值，支持论文版和详版。

[源文件](../../../../../../../../topic/sample_consensus/plane/count-within-distance/perf/util/workflow.py) · [运行命令](../../../../../../../../topic/sample_consensus/plane/count-within-distance/doc/run-command.md) · [成果报告](../../../../../../../topic/sample_consensus/plane/count-within-distance/report.md)
