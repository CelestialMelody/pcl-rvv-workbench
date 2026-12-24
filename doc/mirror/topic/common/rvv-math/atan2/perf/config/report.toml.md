# 简报文案

[原文件](../../../../../../../../topic/common/rvv-math/atan2/perf/config/report.toml) · [运行入口](../../../../../../../../topic/common/rvv-math/atan2/doc/run-command.md)

采集和两种重印按列数校验表头。修改 notes 会同时改变摘要和逐轮报告，不改变原始方法名。参阅[报告字段](../../../../../../../config/benchmark-report.md)。

```text
columns = ["elements", "method", "ns/element", "time min..max", "auto/method", "ref/method [range]", "max rad"]
```

## 三方法对照

标题按任务名区分常规和混合输入。读取 methods.rvv-register 作为寄存器图表名称，ref/method 在补测任务表示同轮数组时间除以寄存器时间。 [执行 atan2-register 或 atan2-mixed](../../../../../../../../topic/common/rvv-math/atan2/doc/run-command.md#对照数组和寄存器)。
