# 从配对统计到正式附件

常规 `workflow.py` 使用 load_report_text 和 plot_calls，三程序及双程序归档由 lmul.py 转入 display 或 history。两类报告都通过公共 config 模块验证表头和样式。时间列取每次调用的微秒，常规时间图以 `scale=lambda n: n / divisor` 将每点纳秒连同误差棒换到目标单位。

`speedups` 对每轮取 `p["plain/" + method]`，把中位数、最小和最大值交给 series_from_bounds。读法图只画三组主测，两个补测作为单独表行。分组图将两种方法放在共享纵轴的两侧，每侧只画九个离散点。save_plots 输出两版，publish_report 将论文版和去除私有信息的简报一起发布。归档与新测分组分别写 lmul 和 lmul-replay。

[原文件](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/perf/util/presentation.py) · [重印与重绘](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/run-command.md) · [成果报告](../../../../../../../topic/sample_consensus/sphere/count-within-distance/report.md)
