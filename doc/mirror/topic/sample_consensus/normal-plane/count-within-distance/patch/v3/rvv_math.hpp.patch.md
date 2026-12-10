# 向量点法线与标量平面方向

`getAcuteAngle3DRVV_f32m2()` 的标量方向重载直接接受三个平面系数，使用向量乘标量和融合乘加计算点积。截断只作用于有限点积，其余通道继续产生 NaN 角度。

[补丁](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/patch/v3/rvv_math.hpp.patch) · [源码教程](../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/tutorial.md#直接使用单位方向)
