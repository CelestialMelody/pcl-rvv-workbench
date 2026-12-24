# 区分通用基线和向量直接比较


[查看原文件](../../../../../../../../topic/common/rvv-math/log/perf/config/report.toml) · [运行与核对](../../../../../../../../topic/common/rvv-math/log/doc/run-command.md)

采集和离线 report、report-detail 读取表头与备注。七列主表的 auto/method 使用同轮通用对照，ref/method 仅比较向量方法。增减列名会使校验失败。

```
columns = ["elements", "method", "ns/element", "time min..max", "auto/method", "ref/method [range]", "max abs"]
```

[配置字段](../../../../../../../config/benchmark-report.md)

在 16,384 项的拆链行中，`auto/method` 的 7.844 使用普通路径，`ref/method` 的 1.062 使用逐级求值路径。参照方法本身没有后一列倍率。只改 `notes` 后对同一编号重印两种报告，可以验证备注更新而表内数字不变。

[继续阅读 perf/util/presentation.py](../util/presentation.py.md)
