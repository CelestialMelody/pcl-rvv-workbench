# 双程序历史与三程序对照目标

主题 Makefile 引入本片段。lmul-check 递归构建 m2 和 m1 的 study 目录，检查默认组普通程序与两份 RVV。lmul-smoke 和 lmul-board 先运行检查，SPHERE_LOCK 指定绝对锁路径。lmul-report、access-report 各有 -detail 目标。前者可用 SPHERE_SAMPLES 传入完整实板事件样本。默认使用 perf/data 中的冻结配对。

`lmul-plot` 和 `access-plot` 在 PUBLISH_REPORT=1 时向程序传 --publish-report。未发布时，只写本轮日志。count-history 和 count-history-plot 复算双程序旧批并重绘主批，不发布。

[原文件](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/perf/mk/lmul.mk) · [重印与重绘](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/run-command.md) · [成果报告](../../../../../../../topic/sample_consensus/sphere/count-within-distance/report.md)
