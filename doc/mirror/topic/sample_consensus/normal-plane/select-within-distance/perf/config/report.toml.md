# 报告文案与表头

[主题入口](../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/doc/run-command.md#修改展示配置)采集前和重印时由 [workflow.py](../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/perf/util/workflow.py) 读取 [report.toml](../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/perf/config/report.toml)。

```toml
[summary]
title = "Summary"
columns = ["indices", "inliers", "rounds", "auto µs/call", "RVV µs/call", "auto/RVV", "min..max"]
```

把表名改为 `Measurements` 后，下一次 `make report` 将显示新表名。该表的 7 列与数据行逐列对应。 [字段说明](../../../../../../../config/benchmark-report.md)
