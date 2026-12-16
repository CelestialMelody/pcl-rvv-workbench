# 按点型读取坐标的声明

- 按布局选择读法时沿用逐字段读取的声明，保持公开计数接口和 `countWithinDistanceRVV<Layout>()` 成员模板。
- 模板参数 `Layout` 提供三列坐标在一条点记录里的字节偏移。
- 读取方式由[实现补丁](sac_model_sphere.hpp.patch.md)在编译时选择。

[原文件](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/patch/v5/sac_model_sphere.h.patch) · [运行命令](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/run-command.md) · [源码教程](../../../../../../../topic/sample_consensus/sphere/count-within-distance/tutorial.md)
