# 报告文案与表头

[主题入口](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/run-command.md#修改展示配置)采集前和重印时由 [workflow.py](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/perf/util/workflow.py) 读取 [report.toml](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/perf/config/report.toml)。

```toml
[summary]
title = "Summary"
columns = ["pairs", "rounds", "auto µs/call", "RVV µs/call", "auto/RVV", "min..max"]
```

把表名改为 `Measurements` 后，下一次 `make report` 将显示新表名。该表的 6 列与数据行逐列对应。 [字段说明](../../../../../../../config/benchmark-report.md)
