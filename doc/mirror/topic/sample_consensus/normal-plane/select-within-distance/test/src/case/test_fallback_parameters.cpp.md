# 权重和阈值回退

点距为 `100` 且法线平行时，法线权重 `1` 产生零残差。切回权重 `0` 后，用正无穷阈值应保留 `100`，用 NaN 应得到空结果。

```cpp
model.selectWithinDistance(plane, std::numeric_limits<double>::infinity(), inliers);
EXPECT_EQ((pcl::Indices{0}), inliers);
EXPECT_EQ((std::vector<double>{100.0}), model.error_sqr_dists_);
```

从根目录给 `make verify` 指定主题与 `TEST_FILTER=NormalPlaneSelect.FallbackParameters`。两种模式各应通过 1 项。

[原文件](../../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/test/src/case/test_fallback_parameters.cpp) · [单项测试](../../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/doc/test-command.md)
