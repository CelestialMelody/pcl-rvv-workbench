# 直接向量比较与双输出压缩

实现头令 `vmflt` 直接用 `float` 阈值决定有限残差的内点归属，NaN 残差随同一比较排除。收到超出向量计算条件的输入时以普通公式兼容。一个掩码同步压缩索引和残差，在调用前准备的空间中按写入游标存放两列。

[补丁](../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/patch/v4/sac_model_normal_plane.hpp.patch) · [源码带读](../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/tutorial.md#用同一个掩码写两份结果)
