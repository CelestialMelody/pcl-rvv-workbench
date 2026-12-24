# recognition/dotmod 的报告和图

[原文件](../../../../../../../topic/recognition/dotmod/perf/util/presentation.py)从已校验的汇总构造终端表格和绘图系列。

## 展示配置

[重印与重绘](../../../../../../../topic/recognition/dotmod/doc/run-command.md#修改展示配置)时，`load_report_text()` 校验[文案和表头](../config/report.toml.md)，`plot()` 读取[图例与轴单位](../config/plot.toml.md)。修改图例不改变同轮配对键。

报告用 `_ms_per_call()` 将每单位纳秒数乘以图像宽度，再换成每次调用的毫秒数。图通过 [plot_calls](../../../../../util/lib/python/perf/plotting.py.md) 按同样的规模和配置单位换算。修改图的时间单位只影响图。
