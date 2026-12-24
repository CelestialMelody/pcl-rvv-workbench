# report.toml

[原文件](../../../../../../../../topic/sample_consensus/circle2d/get-distances-to-model/perf/config/report.toml) · [运行入口](../../../../../../../../topic/sample_consensus/circle2d/get-distances-to-model/doc/run-command.md) · [公共字段](../../../../../../../config/benchmark-report.md)

`load_report_text` 用公共 load_report 读取 title、notes、methods 及 context 标签。summary 的八列依次为索引数、命中、调用数、轮数、方法、每调用微秒、倍率与范围，detail 的五列为索引数、轮、方法、每调用微秒与倍率。列数错误或空标签导致命令失败。采集和归一化在生成报告前读取，重印每次重读，原样本不变。

`scale` 的九列覆盖输入、点数、次数、方法、两种时间单位、同轮倍率与范围。`direct` 五列只比较两种加载。`counters` 六列仅供独立事件批。列数由 `load_report_text` 验证。
