# presentation.py

[原文件](../../../../../../../../topic/sample_consensus/circle2d/select-within-distance/perf/util/presentation.py) · [运行入口](../../../../../../../../topic/sample_consensus/circle2d/select-within-distance/doc/run-command.md) · [报告](../../../../../../../topic/sample_consensus/circle2d/select-within-distance/report.md)

`load_report_text` 声明列数和方法。`report` 将每点纳秒乘索引数再除以 1000，表中为每调用微秒。`plot` 按配置换算时间系列和两端，倍率继续使用配对汇总。`render` 给两种读法各安排一栏，时间图共用通用系列，冻结定点不连线。`save_plots` 输出论文版、详版，公共发布器导出论文版 SVG 和简报。

旧批重印和独立规模批共用表名、列数及系列标签的校验。`comparison` 由 series_display.py 使用，历史定点仍分方法、按离散点展示。
