# 双精度球壳界限

`countWithinDistanceRVV()` 执行 `const double outer_radius = r + threshold`，在平方后再将外界转成 `float`。内界也以双精度相减、平方，并保留半径小于等于阈值时取零的条件。

该顺序让两个单轴边界用例恢复普通计数。向量距离累加与比较逻辑见源码教程。

[原文件](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/patch/v2/sac_model_sphere.hpp.patch) · [复跑命令](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/run-command.md) · [源码教程](../../../../../../../topic/sample_consensus/sphere/count-within-distance/tutorial.md)
