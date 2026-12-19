# V1 平面内点计数

公开接口校验模型与字段、索引类型及偏移条件。兼容输入由计数助手动态分批读取、计算距离并收集掩码命中数。保留向量系数与逐字段索引读取，先累加 XYZ，再加 d。批内将单精度残差扩宽后与 double 阈值严格比较。

[源补丁](../../../../../../../../topic/sample_consensus/plane/count-within-distance/patch/v1/sac_model_plane.hpp.patch) · [补丁版本](../../../../../../../../topic/sample_consensus/plane/count-within-distance/patch/README.md) · [实现教程](../../../../../../../topic/sample_consensus/plane/count-within-distance/tutorial.md)
