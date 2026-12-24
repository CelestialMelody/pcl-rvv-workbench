# 图例、单位与基准线

[原文件](../../../../../../../../topic/common/rvv-math/exp/perf/config/plot.toml) · [运行步骤](../../../../../../../../topic/common/rvv-math/exp/doc/run-command.md)

make plot 读取。原指标按元素计时，程序乘以本档长度，再按 time_unit 换算点值与两端。另一张图使用同轮普通总时间作分子，reference 必须等于 1。改 series.rvv-tail 的 label 可在两种版式的数表看到变化。

```toml
[plot.baseline-latency]
title = "{benchmark_title} — time per pass"
methods = ["compiler-auto-vec", "rvv-clamp", "rvv-guarded", "rvv-horner", "rvv-split", "rvv-tail"]
metric = "ns_per_point"
time_unit = "ns"
y_label = "Time ({unit} / pass)"
y_scale = "log10"
```

[共用字段与验收](../../../../../../../config/benchmark-plot.md)

## 三方法对照

默认任务依照 methods 的顺序绘制。两个三方法任务读 comparison，倍率只画数组和寄存器两组，每一组都与同轮普通循环相除。图例由 series.rvv-register 控制。 [执行 exp-register 或 exp-mixed](../../../../../../../../topic/common/rvv-math/exp/doc/run-command.md#对照数组和寄存器)。
