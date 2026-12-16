# RVV 点型选择与选点内核

三字段读取调用 `pcl::rvv_load::indexed_load3_f32m2`，字段是否相邻由公共助手在编译期判断。
只有具备相应字段布局的模板实例会进入内核。内核先检查字节偏移及参数范围，随后按阈值压缩同序的索引和残差。

[实现头补丁](../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/patch/v8/sac_model_normal_plane.hpp.patch) · [选点教程](../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/tutorial.md#进入向量循环)
