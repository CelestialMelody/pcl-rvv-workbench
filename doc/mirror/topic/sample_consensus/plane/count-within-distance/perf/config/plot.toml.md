# 图例与两版图样式

[主题入口](../../../../../../../../topic/sample_consensus/plane/count-within-distance/doc/run-command.md#修改展示配置)执行 `make plot` 时由 [workflow.py](../../../../../../../../topic/sample_consensus/plane/count-within-distance/perf/util/workflow.py) 读取 [plot.toml](../../../../../../../../topic/sample_consensus/plane/count-within-distance/perf/config/plot.toml)。

```toml
[series.compiler-auto-vec]
label = "Ordinary C++"
color = "#46576d"
marker = "o"
```

将 `label` 改成 `C++ baseline`，用同一运行编号加 `PUBLISH_REPORT=0` 重绘。两版耗时图的普通方法图例都会更新，样本方法名仍为 `compiler-auto-vec`。 [字段说明](../../../../../../../config/benchmark-plot.md)

RVV 图例的 `{implementation}` 从 `[implementations]` 取值。原始版本号由读者映射，未扩宽比较的历史分支单独使用 `historical`。
