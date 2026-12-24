# 图例与两版图样式

[主题入口](../../../../../../../../topic/common/rvv-math/acos/doc/run-command.md#修改展示配置)执行 `make plot` 时由 [presentation.py](../../../../../../../../topic/common/rvv-math/acos/perf/util/presentation.py) 读取 [plot.toml](../../../../../../../../topic/common/rvv-math/acos/perf/config/plot.toml)。

```toml
[series.compiler-auto-vec]
label = "compiler-auto-vec"
color = "#46576d"
marker = "o"
```

将 `label` 改成 `C++ baseline`，用同一运行编号加 `PUBLISH_REPORT=0` 重绘。两版耗时图的普通方法图例都会更新，样本方法名仍为 `compiler-auto-vec`。 [字段说明](../../../../../../../config/benchmark-plot.md)

两张基准图对照普通方法和六系数 Powell 拟合。另两张诊断图用同轮六系数 Powell 耗时除以对应候选耗时。每个 `[plot.<图名>]` 选择方法和轴标签。耗时图按每个元素换算，基线和诊断图的比值保持无量纲。
