# 配对选点的采集和报告

所有活动选点候选都核对残差与内点数。旧预筛版本不再复用 V1 的采样入口。

主题向公共 `BoardWorkflow` 提供两个任务的输入规模校验、编译头归属和样本检查。`check_outputs()` 按任务核对累加值与预期内点数，逐样本核对并汇总残差误差。`plot()` 将向量段边界和规模趋势分到左右子图，按同一批数据标出中位数及逐轮最小、最大值。正式发布的 SVG 放在正文的 `img/<BENCH>/`，简报放在主题的 `perf/report/<BENCH>/`。

[原文件](../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/perf/util/workflow.py) · [运行命令](../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/doc/run-command.md) · [公共工作流](../../../../../../../../util/lib/python/perf/workflow.py) · [汇总与发布](../../../../../../../output/perf.md)
