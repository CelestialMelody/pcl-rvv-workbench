# 平方距离顺序修正版的声明

- 补丁在 RVV 构建中声明私有成员模板 `countWithinDistanceRVV<Layout>()` 和平方距离助手 `sqr_distRVV_f32m2()`。
- 向量取数模板仅为满足入口条件的点型实例化。
- 沿用从 x 开始累加时的计数声明，配套实现头改为按 z、y、x 累加平方项。

[原文件](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/patch/v4/sac_model_sphere.h.patch) · [运行命令](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/run-command.md) · [源码教程](../../../../../../../topic/sample_consensus/sphere/count-within-distance/tutorial.md)
