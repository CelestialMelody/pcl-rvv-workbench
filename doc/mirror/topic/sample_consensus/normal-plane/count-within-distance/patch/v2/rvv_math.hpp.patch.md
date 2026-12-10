# 对同一个单位方向计算向量锐角

为 `getAcuteAngle3DRVV_f32m2()` 添加接受三个标量系数的重载。它用向量乘标量和融合乘加计算点积，保持原来的浮点求值顺序，再截断有限点积对应的多项式输入。非有限点积仍产生 NaN 角度。

[补丁](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/patch/v2/rvv_math.hpp.patch) · [补丁入口](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/patch/README.md)
