# 向量点法线与标量平面方向

锐角重载直接接受三个标量平面系数，用向量乘标量和融合乘加求点积。截断只作用于有限点积，非有限点积仍产生 NaN 角度。

[公共数学头补丁](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/patch/v4/rvv_math.hpp.patch) · [计数教程](../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/tutorial.md#直接使用单位方向)
