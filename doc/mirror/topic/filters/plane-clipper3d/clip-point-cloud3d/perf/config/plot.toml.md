# 图例与两版图样式

[主题入口](../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/run-command.md#修改展示配置)执行 `make plot` 时由 [workflow.py](../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/perf/util/workflow.py) 读取 [plot.toml](../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/perf/config/plot.toml)。

```toml
[series.compiler-auto-vec]
label = "Compiler auto-vec"
color = "#46576d"
marker = "o"
```

将 `label` 改成 `C++ baseline`，用同一运行编号加 `PUBLISH_REPORT=0` 重绘。两版耗时图的普通方法图例都会更新，样本方法名仍为 `compiler-auto-vec`。 [字段说明](../../../../../../../config/benchmark-plot.md)

横轴标题取自 `[axes.x_label]`。子集按访问次数绘制，整云按输入点数绘制。
