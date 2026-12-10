# 混合法线及曲率

把法线按 8 倍缩放、归零或设置为 NaN 与无穷，并混入曲率 `-3` 和 `5`。曲率 `-3` 使实际权重为 `1`，尽管点距是 `0.5`，对应平行法线的点仍入选。两个含 NaN 法线的点分别取零角度权重和区间外曲率，均应排除。点 `8` 具有曲率 `5` 和有限锐角，RVV 残差按测试容差比较，其他入选项精确匹配。方差检查采用同一残差容差换算后的范围。

```cpp
const double mixed = std::abs(1.5625 - std::acos(0.0));
EXPECT_EQ((pcl::Indices{8, 1, 7, 3, 0}), inliers);
```

从根目录给 `make verify` 指定主题与 `TEST_FILTER=NormalPlaneSelect.MixedNormalsAndCurvature`。两种模式各应通过 1 项。

[原文件](../../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/test/src/case/test_mixed_input.cpp) · [单项测试](../../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/doc/test-command.md)
