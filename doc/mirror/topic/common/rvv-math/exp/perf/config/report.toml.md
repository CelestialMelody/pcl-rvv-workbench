# 报告文案和列头

[原文件](../../../../../../../../topic/common/rvv-math/exp/perf/config/report.toml) · [运行步骤](../../../../../../../../topic/common/rvv-math/exp/doc/run-command.md)

采集与 report、report-detail 均由 presentation.py 加载。summary 共七列，detail 五列。修改 notes 会同时改变两版说明。auto/method 为主比较，ref/method 是保护七次除以候选的诊断。

```toml
[summary]
title = "Medians and observed ranges"
columns = ["elements", "method", "ns/pass", "time min..max", "auto/method", "ref/method [range]", "max rel"]
```

[共用字段与验收](../../../../../../../config/benchmark-report.md)

## 三方法对照

标题按任务名区分常规和混合输入。读取 methods.rvv-register 作为寄存器图表名称，ref/method 在补测任务表示同轮数组时间除以寄存器时间。 [执行 exp-register 或 exp-mixed](../../../../../../../../topic/common/rvv-math/exp/doc/run-command.md#对照数组和寄存器)。
