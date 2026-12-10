# 根据法线字段布局与调用规模加载

在 `countWithinDistanceRVV()` 中按相邻字段和输入规模选择读取法线的方法。短调用及不相邻的字段走逐字段加载。较长调用的相邻字段走分段读取，公共锐角调用直接传入标量平面系数。两路复用同一混合残差、阈值比较和掩码归约。

[补丁](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/patch/v2/sac_model_normal_plane.hpp.patch) · [补丁入口](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/patch/README.md)
