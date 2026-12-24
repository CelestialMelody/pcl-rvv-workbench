# 报告文案与表头

[主题入口](../../../../../../../../topic/common/rvv-math/acos/doc/run-command.md#修改展示配置)采集前和重印时由 [presentation.py](../../../../../../../../topic/common/rvv-math/acos/perf/util/presentation.py) 读取 [report.toml](../../../../../../../../topic/common/rvv-math/acos/perf/config/report.toml)。

```toml
[summary]
title = "Medians and observed ranges"
columns = ["elements", "method", "ns/element", "time min..max", "auto/method", "ref/method [range]", "max rad"]
```

把表名改为 `Measurements` 后，下一次 `make report` 将显示新表名。该表的 7 列与数据行逐列对应。 [字段说明](../../../../../../../config/benchmark-report.md)
