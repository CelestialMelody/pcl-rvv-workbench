# 非单位点法线的选点差异

一个位于平面上的点使用法线 `(3,0,4)`。普通公式用单位化后的 `0.8` 算夹角，法线权重为 0.5 时，残差约为 0.322。RVV 快路径直接用法线的第三分量作点积，截断后锐角为零。阈值设为 0.1，普通模式排除该项，RVV 模式返回索引 `0` 和零残差。

[用例源码](../../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/test/src/case/test_non_unit_normal.cpp) · [单项测试](../../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/doc/test-command.md#非单位点法线)
