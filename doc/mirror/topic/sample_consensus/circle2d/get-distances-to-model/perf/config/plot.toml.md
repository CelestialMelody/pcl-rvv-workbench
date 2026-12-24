# plot.toml

[原文件](../../../../../../../../topic/sample_consensus/circle2d/get-distances-to-model/perf/config/plot.toml) · [运行入口](../../../../../../../../topic/sample_consensus/circle2d/get-distances-to-model/doc/run-command.md) · [公共字段](../../../../../../../config/benchmark-plot.md)

`plot` 用公共 configuration 与 series_styles 读取 style、series、axes 和 detail。方法标签、颜色和点形取自 label、color、marker。时间单位由 `time_unit` 选择 ns、us、ms 或 s，`{unit}` 在轴名中同步替换。latency_scale 和 speedup_scale 控制纵轴。冻结档位按序号等距展示，实时采样使用 x_scale。详版标题可插入 benchmark，context 和 notes 填入板卡、轮数、预热等条件。

`comparison` 的 left、right 设置并列图栏名，cost、cost_scale 设置每项纳秒轴，title、context、notes 控制详版。系列、点形和速度轴取公共段。规模图用实测点数的 log2 横轴，时间数值固定为 ns/项。
