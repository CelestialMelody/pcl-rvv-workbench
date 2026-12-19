# V2 平面内点计数

公开接口校验模型与字段、索引类型及偏移条件。兼容输入由计数助手动态分批读取、计算距离并收集掩码命中数。修正严格阈值、XYZ 先累加，保持三个索引字段 gather。

[源补丁](../../../../../../../../topic/sample_consensus/plane/count-within-distance/patch/v2/sac_model_plane.hpp.patch) · [补丁版本](../../../../../../../../topic/sample_consensus/plane/count-within-distance/patch/README.md) · [实现教程](../../../../../../../topic/sample_consensus/plane/count-within-distance/tutorial.md)
