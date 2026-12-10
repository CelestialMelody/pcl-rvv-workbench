# 混合输入的保序写回

`KeepsOrderWithMixedInputs` 先记录单独处理点 `0` 时的残差，再把它重复放进含阈值等值、非单位法线和 NaN 的批次。点 `1` 只在普通路径命中，点 `2` 因法线原分量直接参与点积而只在 RVV 路径命中，点 `3` 含 NaN。两种模式都应保持三个点 `0` 的顺序及其原始残差，末尾仍为点 `17`。

[测试源码](../../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/test/src/case/test_mixed_order.cpp) · [单项命令](../../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/doc/test-command.md#同批写回)
