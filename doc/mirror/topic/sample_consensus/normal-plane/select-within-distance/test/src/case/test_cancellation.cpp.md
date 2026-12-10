# 点距抵消用例

`PointDistanceRounding` 把法线权重设为零，只观察几何计算。第一组让偏移抵消普通路径舍入后的乘积。第二组用两个大乘积相消，增加坐标量级。普通两次都得到零残差并选中各自的目标，向量融合乘加保留的余量分别大于各次阈值，两次都返回空序列。

[测试源码](../../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/test/src/case/test_cancellation.cpp) · [单项命令](../../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/doc/test-command.md#点距抵消)
