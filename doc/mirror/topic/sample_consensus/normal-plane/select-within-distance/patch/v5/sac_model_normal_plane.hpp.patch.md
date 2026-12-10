# 向量选点与单位平面方向

常规选点将调用方提供的前三个系数同时用于几何距离和锐角，以单精度混合残差直接比较阈值。兼容输入可按普通公式计算，索引与残差沿用同一个压缩掩码写回。

[补丁](../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/patch/v5/sac_model_normal_plane.hpp.patch) · [系数如何进入向量计算](../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/tutorial.md#用一次索引加载取齐字段)
