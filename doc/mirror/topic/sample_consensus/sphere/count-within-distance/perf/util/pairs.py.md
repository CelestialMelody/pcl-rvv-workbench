# 校验并归一化三程序计时

从运行说明中的 `pairs.py lmul` 或 `pairs.py access` 调用。分组原批按字节摘要与 variant 认定身份，重放须同时有运行编号和匹配的内部方法名。读法批按五个目录的 context、方法轮换、计数与轮号核对。输出使用白名单，只保留每轮的输入、计时条件、计数与三份总纳秒数。

```python
ratios = {f"plain/{first}": a / b, f"plain/{second}": a / c, f"{first}/{second}": b / c}
```

a、b、c 分别是同轮普通和两个候选的总纳秒。每组在循环结束后才对各列取中位数。独立双程序旧批按 series 分开调用公共 summarize。冻结表先比对同名 .sha256，再读字段。

[原文件](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/perf/util/pairs.py) · [重印与重绘](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/run-command.md) · [成果报告](../../../../../../../topic/sample_consensus/sphere/count-within-distance/report.md)
