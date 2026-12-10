# V1 平面基类的 RVV 点距补丁

补丁在 `sac_model_plane.h` 的保护区域添加 `SampleConsensusModelPlane<PointT>::distRVV_f32m2()`，与 SSE 的 `dist4()`、AVX 的 `dist8()` 同属平面基类。RVV 辅助函数接收加载好的 XYZ 向量、标量平面系数和活动向量长度，从 `d` 起做三次融合乘加并取绝对值。[平面基类头补丁](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/patch/v1/sac_model_plane.h.patch)

法线平面计数和给定角度的性能程序都走这个函数。可以从两种性能程序的反汇编核对点距计算与掩码计数。[源码教程](../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/tutorial.md#迁入点距和-float-加权)
