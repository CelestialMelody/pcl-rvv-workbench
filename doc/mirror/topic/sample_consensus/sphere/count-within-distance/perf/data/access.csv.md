# 冻结的同轮耗时表

主测三种顺序各 13 档 × 9 轮，加上 tail 的 21 档 × 12 轮和 random 的 9 档 × 9 轮。684 行均保留 plain_ns、fields_ns、segment_ns。 points、round、iterations、warmup 和 inliers 对应输入规模、轮号、计时次数、预热次数和内点数。每列 _ns 是整段总纳秒，不能直接当作每次调用耗时。由 [pairs.py](../util/pairs.py.md) 核对同名校验文件并复算。

[原文件](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/perf/data/access.csv) · [重印与重绘](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/run-command.md) · [成果报告](../../../../../../../topic/sample_consensus/sphere/count-within-distance/report.md)
