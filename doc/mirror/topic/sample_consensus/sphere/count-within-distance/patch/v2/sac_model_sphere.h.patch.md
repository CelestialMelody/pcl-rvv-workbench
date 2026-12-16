# 双精度界限版的计数声明

改用双精度计算球壳界限时，沿用单精度界限实现的声明。该补丁与双精度界限实现头成对使用，主题从普通 PCL 头构造隔离副本。

`countWithinDistanceRVV()` 继续通过原计数入口调用，参数中的 `threshold` 仍为 `double`。

[原文件](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/patch/v2/sac_model_sphere.h.patch) · [复跑命令](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/run-command.md) · [源码教程](../../../../../../../topic/sample_consensus/sphere/count-within-distance/tutorial.md)
