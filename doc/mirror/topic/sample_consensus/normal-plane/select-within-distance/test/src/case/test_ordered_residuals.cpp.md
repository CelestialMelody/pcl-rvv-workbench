# 跨批次索引及残差顺序

先放 16 个肯定的外点，随后将四项 `{48, 17, 2, 33}` 重复九次并附加 `17`。普通计算留下 `17` 的 `0.09375` 和 `33` 的 `acos(0)/16`。用例直接比较完整的向量，索引压缩如果丢掉一项、重排或错写残差都会失败。

```cpp
EXPECT_EQ(expected, inliers);
ASSERT_EQ(residuals.size(), model.error_sqr_dists_.size());
for (std::size_t i = 0; i < residuals.size(); ++i)
  EXPECT_NEAR(residuals[i], model.error_sqr_dists_[i], normal_plane_select_test::residual_tolerance);
```

从根目录给 `make verify` 指定主题与 `TEST_FILTER=NormalPlaneSelect.OrderedResidualsAcrossChunks`。两种模式各应通过 1 项，RVV 模式以指定容差比较残差。

[原文件](../../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/test/src/case/test_ordered_residuals.cpp) · [单项测试](../../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/doc/test-command.md)
