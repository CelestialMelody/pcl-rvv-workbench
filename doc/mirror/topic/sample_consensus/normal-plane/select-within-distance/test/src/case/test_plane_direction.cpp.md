# 复用调用方的单位平面方向

`UsesSuppliedPlaneDirection` 构造方向 `(1,1,1) / sqrt(3)` 的 `float` 表示，用于平面和点法线。融合点积为 1 的前一个 `float`。角度项乘以 `0.1` 后，向量残差约为 `3.45e-5`。同一用例的普通路径仍选中该点并得到零残差。RVV 若再次准备平面方向也会得到零，因而触发断言。

[测试源码](../../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/test/src/case/test_plane_direction.cpp) · [单项命令](../../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/doc/test-command.md#沿用单位平面方向)
