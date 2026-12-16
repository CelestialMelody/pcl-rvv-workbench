# 选点实现中的法线分段索引加载

`selectWithinDistanceRVV()` 按同一组索引分别计算点云与法线云的记录偏移。公共入口 `indexed_load3_f32m2()` 在三个法线字段连续且可按 `float` 读取时，调用 `indexed_load3_seg_f32m2()` 一次取出三组分量。有间隔时调用 `indexed_load3_fields_f32m2()`，沿字段各自的偏移取数。曲率仍用自己的字段偏移加载。

[实现头补丁](../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/patch/v6/sac_model_normal_plane.hpp.patch) · [源码教程](../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/tutorial.md#用一次索引加载取齐字段)
