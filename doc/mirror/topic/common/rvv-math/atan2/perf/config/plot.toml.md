# 论文版与详版

[原文件](../../../../../../../../topic/common/rvv-math/atan2/perf/config/plot.toml) · [运行入口](../../../../../../../../topic/common/rvv-math/atan2/doc/run-command.md)

make plot 在两版使用同一时间单位和端点，修改 series 下的 label 同时影响两版中出现该方法的图例或数表行名。耗时图固定普通与拆链，加速比图固定四种向量方法。组内位置按 methods 的顺序排列。参阅[绘图字段](../../../../../../../config/benchmark-plot.md)。

```text
y_label = "Time ({unit} / pair)"
```

## 三方法对照

默认任务依照 methods 的顺序绘制。两个三方法任务读 comparison，倍率只画数组和寄存器两组，每一组都与同轮普通循环相除。图例由 series.rvv-register 控制。 [执行 atan2-register 或 atan2-mixed](../../../../../../../../topic/common/rvv-math/atan2/doc/run-command.md#对照数组和寄存器)。
