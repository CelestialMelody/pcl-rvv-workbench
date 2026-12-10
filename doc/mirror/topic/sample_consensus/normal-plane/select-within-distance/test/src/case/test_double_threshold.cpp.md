# 浮点阈值窄化用例

`StrictThresholdRounding` 使用平行于平面法线的点法线，将角度权重设为零，让几何残差固定为 `0.125`。阈值取邻近的三个 `double` 值以及更大的相邻 `float`。仅在比残差稍大的那个 `double` 阈值处，普通路径选入而当前 RVV 排除。用例同时核对命中时保存的残差。

[测试源码](../../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/test/src/case/test_double_threshold.cpp) · [单项命令](../../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/doc/test-command.md#阈值窄化)
