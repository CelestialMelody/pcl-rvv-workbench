# 未对齐点型的普通回退

`ClipsPackedPointLayouts` 验证普通和 RVV 构建都能从公开入口处理坐标未对齐的点型。[原文件](../../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/test/src/case/test_packed_point_layout.cpp)

## 结果判定

```cpp
const pcl::PlaneClipper3D<PointT> clipper(Eigen::Vector4f(1, 2, -1, -1));
pcl::Indices clipped{17};
clipper.clipPointCloud3D(cloud, clipped);
EXPECT_EQ(clipped, (pcl::Indices{17, 1, 32, 64}));

const pcl::Indices subset{64, 2, 1, 64};
clipped = {17};
clipper.clipPointCloud3D(cloud, clipped, subset);
EXPECT_EQ(clipped, (pcl::Indices{17, 64, 1, 64}));
```

- 两种布局分别触发紧凑步长和对象对齐但坐标偏移未对齐的情况。
- 整云的 65 个点达到 RVV 规模门槛，用这个规模检查由点型触发的普通回退。
- 非空子集的结果核对已有前缀、传入次序和重复下标。132 项重复列表达到规模门槛，点型对齐检查仍使其走普通路径。[运行与核对](../../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/test-command.md#未对齐的单精度坐标)
