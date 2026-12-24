# sac_model_circle.hpp.patch

[原文件](../../../../../../../../topic/sample_consensus/circle2d/count-within-distance/patch/v2/sac_model_circle.hpp.patch) · [运行入口](../../../../../../../../topic/sample_consensus/circle2d/count-within-distance/doc/run-command.md) · [实现推导](../../../../../../../topic/sample_consensus/circle2d/count-within-distance/tutorial.md)

组合实现只在 Count 且 XY 相邻时分段。显式 RVV 路径统一先将 dy² 舍入为 float，再融合计算 dx×dx 与该值的和。Count 只选择坐标读法。断言开关不参与数值分流。普通 C++ 和回退循环保留原表达式，乘加收缩顺序仍可能随构建变化。

三个入口共用同一份模型头。`countWithinDistance` 在共同准备后按平台与布局分发，普通循环由 `countWithinDistanceStandard` 承担，向量循环由 `countWithinDistanceRVV` 承担。
