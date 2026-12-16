# 入口检查版的向量计数声明

`countWithinDistanceRVV<Layout>()` 是私有成员模板。公开分流只有在点型满足取数条件时才以匹配的 `Layout` 调用它。显式实例化使用非标准布局点型的模型时，这个取数模板可保持未实例化。

[原文件](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/patch/v3/sac_model_sphere.h.patch) · [复跑命令](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/run-command.md) · [源码教程](../../../../../../../topic/sample_consensus/sphere/count-within-distance/tutorial.md)
