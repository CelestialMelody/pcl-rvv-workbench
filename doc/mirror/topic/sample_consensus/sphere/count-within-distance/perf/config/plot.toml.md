# 球模型图例和单位

每次绘图在 `presentation.plot_options` 中读取本文件，按[共用绘图约定](../../../../../../../config/benchmark-plot.md#每调用耗时图)核对方法、点形、颜色和单位。两种图版共享 series、style 和 axes。详版的标题和上下文来自 detail.count、detail.access 或 detail.lmul，共同说明取 detail.notes。

```toml
[series.m1]
label = "Segmented XYZ, m1"
color = "#aa3e17"
marker = "o"
```

改变 label 会影响分组图右侧标题和图例，不改变点位。常规图例的 `{implementation}` 来自报告配置的方法名。读法对照以 fields 和 segment 为键。axes 中 x_label、group_label 和三个顺序简称控制横轴，latency_label 必须包含 `{unit}`。time_unit 取 ns、us、ms、s 之一，换算包括上下端点。speedup_label 只描述无量纲的普通/向量比值。

[原文件](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/perf/config/plot.toml) · [重印与重绘](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/run-command.md) · [成果报告](../../../../../../../topic/sample_consensus/sphere/count-within-distance/report.md)
