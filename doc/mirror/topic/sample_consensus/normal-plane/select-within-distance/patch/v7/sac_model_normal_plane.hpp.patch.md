# RVV 选点循环

对符合布局和整次参数要求的调用，循环直接读取坐标、法线和曲率，计算单精度混合残差。用严格阈值掩码压缩并保序写回两列，残差写回前扩宽为 `double`。

[补丁](../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/patch/v7/sac_model_normal_plane.hpp.patch) · [源码教程](../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/tutorial.md#让比较决定掩码)
