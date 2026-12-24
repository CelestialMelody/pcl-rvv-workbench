# 从配对结果生成数表与图


[查看原文件](../../../../../../../../topic/common/rvv-math/log/perf/util/presentation.py) · [运行与核对](../../../../../../../../topic/common/rvv-math/log/doc/run-command.md)

报告与两套图共享同批统计。耗时按每项纳秒换算，倍率使用同轮普通基线。正式规模的边界和趋势共用纵轴，分组图按方法顺序加入数表。

```
series.append(series_from_summary(groups, method, metric, styles[method], scale=scale))
```

耗时图读取 `ns_per_point`，倍率图读取 `speedup`。同一档的点显示中位数，误差棒保留最小和最大观测。前者按显示单位一起换算三个数。后者以 1 为参考线，按方法顺序错开位置。

如果数表与主表的倍率仅在末位不同，先核对格式精度。若相差很大，要确认没有把 Horner-10 的直接比较列读成普通基线列。

[继续阅读 perf/config/plot.toml](../config/plot.toml.md)

## 更名后复核

日常入口使用 `TOPIC=common/rvv-math/log`，标准库单精度符号仍为 `logf`。只有[读取更名前的批次](../../../../../../../../topic/common/rvv-math/log/doc/run-command.md#读取更名前的批次)时指定旧 BENCH。工作流保留原始 topic 和 benchmark 校验，展示沿用现行配置，不允许用旧标识采集或发布。
