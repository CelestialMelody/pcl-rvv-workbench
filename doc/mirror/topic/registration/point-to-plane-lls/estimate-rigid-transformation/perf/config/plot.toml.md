# 图例与两版图样式

[主题入口](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/run-command.md#修改展示配置)执行 `make plot` 时由 [workflow.py](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/perf/util/workflow.py) 读取 [plot.toml](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/perf/config/plot.toml)。

```toml
[series.compiler-auto-vec]
label = "Ordinary C++"
color = "#46576d"
marker = "o"
```

将 `label` 改成 `C++ baseline`，用同一运行编号加 `PUBLISH_REPORT=0` 重绘。两版耗时图的普通方法图例都会更新，样本方法名仍为 `compiler-auto-vec`。 [字段说明](../../../../../../../config/benchmark-plot.md)

默认档位在左图逐个标出 63、64、65 对，右图从 65 对开始。两边重叠的点和区间共用一次换算。
