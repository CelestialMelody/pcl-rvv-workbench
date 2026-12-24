# 冻结的同轮耗时表

八个独立批次共 542 行。series 表示提前收窄、双精度、增加检查、逐字段、两批 PCL 逐字段直编、PCL 分段直编或短尾补测。每行只对比 plain_ns 和 rvv_ns。 points、round、iterations、warmup 和 inliers 对应输入规模、轮号、计时次数、预热次数和内点数。每列 _ns 是整段总纳秒，不能直接当作每次调用耗时。由 [pairs.py](../util/pairs.py.md) 核对同名校验文件并复算。

[原文件](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/perf/data/count.csv) · [重印与重绘](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/run-command.md) · [成果报告](../../../../../../../topic/sample_consensus/sphere/count-within-distance/report.md)
