# 图例与两版图样式

[主题入口](../../../../../../../../topic/common/transforms/transform-point-cloud/doc/run-command.md#修改展示配置)执行 `make plot` 时由 [workflow.py](../../../../../../../../topic/common/transforms/transform-point-cloud/perf/util/workflow.py) 读取 [plot.toml](../../../../../../../../topic/common/transforms/transform-point-cloud/perf/config/plot.toml)。

```toml
[series.compiler-auto-vec]
label = "Ordinary C++"
color = "#46576d"
marker = "o"
```

将 `label` 改成 `C++ baseline`，用同一运行编号加 `PUBLISH_REPORT=0` 重绘。两版耗时图的普通方法图例都会更新，样本方法名仍为 `compiler-auto-vec`。 [字段说明](../../../../../../../config/benchmark-plot.md)

详版的 `{implementation}` 取本次构建版本在 `[implementations]` 中的名称。
