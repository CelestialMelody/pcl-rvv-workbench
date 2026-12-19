# 生成计划并轮换顺序

`make access-plan` 生成主测组，每组使用固定访问数、遍历次数和预热次数。每轮从不同位置开始执行所有场景和方法。交叉点复用同轮的直接顺序，固定访问数的对照复用小云的两个索引条件。

`validate_plan` 核对组和场景唯一性、方法集合与计时配置。`sample_counts` 逐组累计轮数乘方法数。默认矩阵和增加 indexed 后的计划分别为 2,916 和 6,696 条；选择真实近邻再增加 18 条。

[原文件](../../../../../../../topic/common/rvv-point-kernel/perf/util/access_plan.py) · [命令页](../../../../../../../topic/common/rvv-point-kernel/doc/run-command.md#点字段访问矩阵)
