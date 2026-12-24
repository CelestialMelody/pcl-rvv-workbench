# 球模型报告列与说明

常规双程序、历史对照和分组命令都经 `presentation.load_report_text` 调用[共用读取器](../../../../../../../config/benchmark-report.md#共用报告入口)。程序声明列数，配置给出显示顺序与标题。采集前读取一次，离线重印、生成简报再读取。

```toml
[lmul]
title = "Median time per call and paired ratios"
columns = ["order", "indices", "C++ µs", "m2 µs", "m1 µs", "C++ ÷ m2", "C++ ÷ m1", "m2/m1"]
```

时间表前三个耗时列均为 µs/次，后两种候选各自与普通配对，最末列另作分组诊断。列标题变化不改变分子分母。summary、detail 用于常规摘要和明细，history 用于独立旧批，access 和 lmul 用于三程序时间表，plan 给出预热、迭代和范围，rounds 给出逐轮值。`{first}`、`{second}` 由程序按固定方法顺序代入。title 选任务标题，method 选实现名，order 区分输入，conditions 区分来源与计时条件，notes 用于各表共同说明。

[原文件](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/perf/config/report.toml) · [重印与重绘](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/run-command.md) · [成果报告](../../../../../../../topic/sample_consensus/sphere/count-within-distance/report.md)
