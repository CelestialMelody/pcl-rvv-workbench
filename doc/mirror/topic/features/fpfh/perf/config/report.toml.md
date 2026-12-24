# 报告文案与表头

[主题入口](../../../../../../../topic/features/fpfh/doc/run-command.md#修改展示配置)采集前和重印时由 [presentation.py](../../../../../../../topic/features/fpfh/perf/util/presentation.py) 读取 [report.toml](../../../../../../../topic/features/fpfh/perf/config/report.toml)。

```toml
[summary]
title = "Summary (medians and paired range)"
columns = ["neighbors", "rounds", "auto µs/call", "RVV µs/call", "auto/RVV", "min..max"]
```

把表名改为 `Measurements` 后，下一次 `make report` 将显示新表名。该表的 6 列与数据行逐列对应。 [字段说明](../../../../../../config/benchmark-report.md)
