# 双精度曲率布局

自定义法线把曲率注册为 `double`。输入曲率比 `0.5` 大 `2⁻³⁵`，输出残差应比 `0.09375` 大 `2⁻³⁹`。错误地按单精度读取或转换曲率会改变结果。

```cpp
normal.curvature = 0.5 + 0x1p-35;
normals->push_back(normal);
```

从根目录给 `make verify` 指定主题与 `TEST_FILTER=NormalPlaneSelect.FallbackLayout`。两种模式各应通过 1 项。

`IndexedGappedNormals` 验证另一种布局。在 `normal_x` 与 `normal_y` 中间放入 `1.0f`，让错误的连续读取仍产生单位方向 `(0,1,0)`。逐字段读取会得到实际方向 `(0,0,1)`，从而选入点 0 并保存零残差。可用 `TEST_FILTER=NormalPlaneSelect.IndexedGappedNormals` 独立核对。

[原文件](../../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/test/src/case/test_fallback_layout.cpp) · [单项测试](../../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/doc/test-command.md)
