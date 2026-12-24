# 配对选点的采集和报告

所有活动选点候选都核对残差与内点数。旧预筛版本不再复用 V1 的采样入口。

主题向公共 `BoardWorkflow` 提供两个任务的输入规模校验、编译头归属和样本检查。`check_outputs()` 按任务核对累加值与预期内点数，逐样本核对并汇总残差误差。`plot()` 将向量段边界和规模趋势分到左右子图，按同一批数据标出中位数及逐轮最小、最大值。正式发布的 SVG 放在正文的 `img/<BENCH>/`，简报放在主题的 `perf/report/<BENCH>/`。

[原文件](../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/perf/util/workflow.py) · [运行命令](../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/doc/run-command.md) · [公共工作流](../../../../../../../../util/lib/python/perf/workflow.py) · [汇总与发布](../../../../../../../output/perf.md)

## 展示配置

[重印与重绘](../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/doc/run-command.md#修改展示配置)时，`load_report_text()` 校验[文案和表头](../config/report.toml.md)，`plot()` 读取[图例与轴单位](../config/plot.toml.md)。修改图例不改变同轮配对键。

[离线校验](../../../../../../util/lib/python/perf/workflow.py.md#核对批次版本)读取 `context.json` 的 `build.select_version`，与请求的 `SELECT_VERSION` 核对。
