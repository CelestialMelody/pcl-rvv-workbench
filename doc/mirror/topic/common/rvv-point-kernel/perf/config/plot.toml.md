# 板卡绘图配置入口

**修改与生效**

- 主题的 `plot.toml` 设置图例、坐标、标题和单位。下面摘录整次遍历耗时图使用的配置段[^plot-config]。

```toml
[plots.latency]
title = "{benchmark_title} latency"
y_label = "Time per traversal"
time_unit = "ms" # 可取 "ns"、"us"、"ms" 或 "s"。
```

- 当前 `time_unit = "ms"` 让纵轴显示 `Time per traversal (ms)`。若把这一项改为 `"us"`，用同一个 `RUN_ID` 重绘，纵轴单位会变成 µs，数据点和误差棒也一同换算。例如，同一个 0.02 毫秒的点会显示为 20 微秒[^plot-config]<sup>,</sup>[^plot-implementation]。
- 主机执行 `make plot` 时，`presentation.plot()` 读入配置，再用该次采集已保存的汇总生成图[^plot-implementation]。
- 选择其他单位时可查字段与单位[^plot-units]，重画同一批样本可查离线重绘命令[^plot-redraw]。

## 参考资料

[^plot-config]: [主题绘图配置](../../../../../../../topic/common/rvv-point-kernel/perf/config/plot.toml)
[^plot-implementation]: [图配置读取、时间换算与共用绘图](../util/presentation.py.md)
[^plot-units]: [绘图配置的常用参数与单位](../../../../../../config/benchmark-plot.md#常用参数取值)
[^plot-redraw]: [离线重绘命令](../../../../../../../topic/common/rvv-point-kernel/doc/run-command.md#离线重绘)
