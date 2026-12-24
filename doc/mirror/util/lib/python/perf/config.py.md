# 报告与绘图配置读取

[共用读取器](../../../../../../util/lib/python/perf/config.py)由主题的报告和绘图函数调用。以[选点任务](../../../../../../topic/sample_consensus/normal-plane/select-within-distance/doc/run-command.md#修改展示配置)为例，主题给出两个表的列数。

```python
return load_report(CONFIG, benchmark, columns={"summary": 7, "detail": 5},
                   checks={"residual": ("error", "limit")})
```

- `load_report` 按任务取标题，检查说明数组和各表。摘要少一列时，诊断含配置路径及 `summary.columns`。[报告字段](../../../../../config/benchmark-report.md)
- `series_styles` 按调用方的方法顺序返回样式。`time_unit` 同时给出单位符号和纳秒换算除数。[绘图字段](../../../../../config/benchmark-plot.md)
- 专用图式用 `with configuration(path) as data` 读取 TOML，在块内复用 `table`、`text`、`series_styles` 等检查。字段或模板错误附带文件位置。
