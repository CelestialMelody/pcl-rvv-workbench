# test_groups.py

`lmul-test` 用合成计时检查同轮比值、顺位平衡和坏记录拒收。四个分组分别检查容量边界、合法的均分与前段取满，以及剩余量超过两倍容量时的约束。把 m8 的 256+1 探针交给 m4 会被拒绝，即使检测数没有变化。

对 48×24 格图像和 33×11 格模板，逐起点、逐格计算分数和有序校验值，交叉检查按周期余数计数的实现。以上检查没有采集板卡时间。[测试命令](../../../../../../../topic/recognition/dotmod/doc/test-command.md#离线记录校验)

[原文件](../../../../../../../topic/recognition/dotmod/perf/util/test_groups.py) · [运行说明](../../../../../../../topic/recognition/dotmod/doc/run-command.md)
