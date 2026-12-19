# V1 平面内点计数

在现有标量系数助手之外增加向量系数重载和受宏控制的计数声明。保留向量系数与逐字段索引读取，先累加 XYZ，再加 d。批内将单精度残差扩宽后与 double 阈值严格比较。

[源补丁](../../../../../../../../topic/sample_consensus/plane/count-within-distance/patch/v1/sac_model_plane.h.patch) · [补丁版本](../../../../../../../../topic/sample_consensus/plane/count-within-distance/patch/README.md) · [实现教程](../../../../../../../topic/sample_consensus/plane/count-within-distance/tutorial.md)
