# 冻结的同轮耗时表

九组各六轮，54 行。首行是普通 99,999,005、m2 24,718,770、m1 29,928,859 纳秒。普通分别除以后两者，最后另算 m2/m1。 points、round、iterations、warmup 和 inliers 对应输入规模、轮号、计时次数、预热次数和内点数。每列 _ns 是整段总纳秒，不能直接当作每次调用耗时。由 [pairs.py](../util/pairs.py.md) 核对同名校验文件并复算。

[原文件](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/perf/data/lmul.csv) · [重印与重绘](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/run-command.md) · [成果报告](../../../../../../../topic/sample_consensus/sphere/count-within-distance/report.md)
