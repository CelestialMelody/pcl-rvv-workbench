# 让同一组数字生成两种图


[查看原文件](../../../../../../../../topic/common/rvv-math/log/perf/config/plot.toml) · [运行与核对](../../../../../../../../topic/common/rvv-math/log/doc/run-command.md)

make plot 按轴与系列配置绘制两版。修改标签要保留通用耗时除以候选耗时的方向。耗时图用每项纳秒，单位变化时区间同步缩放。

```
y_label = "Speedup (std / RVV, ×)"
```

[配置字段](../../../../../../../config/benchmark-plot.md)

`baseline-latency` 只画普通与拆链两列，采用每项时间。`baseline-speedup` 显示四组候选，虚线 1 表示耗时相同。横坐标为 17 的那一组中，最后一行对应拆链。改 `series.rvv-split.label` 后，两版的图例或数表名称都应变化，倍率仍由原始样本决定。

[继续阅读 perf/util/presentation.py](../util/presentation.py.md)
