# RVV 点型选择与选点内核

只有具备相应字段布局的模板实例会进入内核。内核先检查字节偏移及参数范围，随后按阈值压缩同序的索引和残差。

[实现头补丁](../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/patch/v8/sac_model_normal_plane.hpp.patch) · [选点教程](../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/tutorial.md#进入向量循环)
