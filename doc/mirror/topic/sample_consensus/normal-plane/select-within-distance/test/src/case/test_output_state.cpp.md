# 无效调用和空结果的状态

先选出一个内点以建立残差。缺法线、错误系数长度和自定义约束失败分别使调用者的内点清空，模型仍持有上次计算的残差。用空索引作有效调用后，两份输出都应为空。

```cpp
model.setInputNormals(nullptr);
model.selectWithinDistance(plane, 0.25, inliers);
EXPECT_TRUE(inliers.empty());
EXPECT_EQ(previous, model.error_sqr_dists_);
```

从根目录给 `make verify` 指定主题与 `TEST_FILTER=NormalPlaneSelect.PreservesEarlyExitState`。两种模式各应通过 1 项。相同文件中的 `PreservesAliasedOutput` 测试输入索引兼任输出，预期调用后索引和残差均为空。

[原文件](../../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/test/src/case/test_output_state.cpp) · [单项测试](../../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/doc/test-command.md)
