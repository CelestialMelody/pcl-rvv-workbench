# 把样本名称对应到 ELF 符号


[查看原文件](../../../../../../../../topic/common/rvv-math/log/perf/util/methods.py) · [运行与核对](../../../../../../../../topic/common/rvv-math/log/doc/run-command.md)

采集脚本以字典顺序轮换五个方法。拆链对应 log_split 和 11 条向量融合指令，独立比值以 Horner-10 为参照。

```
'rvv-split': ('split', 11),
```

键是采样时写入 JSON 的身份，元组第一项与任务名拼成符号，第二项是预期向量融合指令条数。因此 `rvv-split` 的显示名可以变，样本键不能随图例改名。第一个键始终是通用基线，轮换执行顺序不改变比较方向。

[继续阅读 perf/config/report.toml](../config/report.toml.md)
