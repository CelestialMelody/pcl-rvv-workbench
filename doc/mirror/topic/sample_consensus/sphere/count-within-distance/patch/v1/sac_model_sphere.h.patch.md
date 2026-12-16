# 向量计数声明

公共签名 `countWithinDistance(const Eigen::VectorXf &, double) const` 沿用 PCL 声明。补丁在 `__RVV10__` 下引入向量类型，并声明受保护的计数入口和私有平方距离成员。

`i = 0` 对应从索引向量开头计数，也保留可从中间位置进入的原成员形式。

[原文件](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/patch/v1/sac_model_sphere.h.patch) · [复跑命令](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/run-command.md) · [源码教程](../../../../../../../topic/sample_consensus/sphere/count-within-distance/tutorial.md)
