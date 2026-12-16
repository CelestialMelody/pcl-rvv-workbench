# RVV 点型选择与计数内核

三字段读取调用 `pcl::rvv_load::indexed_load3_f32m2`，字段是否相邻由公共助手在编译期判断。
编译期分流确认索引位宽和字段布局。内核开头检查两份云的字节偏移、阈值、权重及平面方向。通过后执行原有的向量取数、残差比较和掩码计数。

[实现头补丁](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/patch/v4/sac_model_normal_plane.hpp.patch) · [计数教程](../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/tutorial.md#在公开入口分流)
