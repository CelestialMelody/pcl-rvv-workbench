# 点布局用例

文件通过公开整云及长索引子集接口检查 `PointXYZI` 的大步长和自定义双精度点的普通回退。[原文件](../../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/test/src/case/test_point_layout.cpp)

## 坐标精度

```cpp
cloud.resize(65, Point{1.0 - 0x1p-40, 0, 0});
cloud[64].x = 1.0 + 0x1p-40;
```

`ReadsXYZFromPointXYZI` 的强度是 91，按三个坐标之和保留 `{1, 32, 130}`。`PreservesDoubleCoordinates` 将两种点的 x 设置在 1 两侧，距离小于单精度在该处的间距，因此只有双精度普通路径能保留正确下标 64。[运行与核对](../../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/test-command.md#子集点布局和虚函数)

长列表分别访问 135 个 `PointXYZI` 项及 129 个双精度点项，完整比较前缀和重复下标。
