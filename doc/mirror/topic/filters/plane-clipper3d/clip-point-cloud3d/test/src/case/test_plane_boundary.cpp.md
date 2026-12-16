# 精确平面边界

`IncludesPlaneAndPositiveSide` 检查平面恰好相等、两侧最近的单精度坐标以及非数。[原文件](../../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/test/src/case/test_plane_boundary.cpp)

## 按闭半空间保留

```cpp
const pcl::PlaneClipper3D<pcl::PointXYZ> clipper(Eigen::Vector4f(2, -1, 0.5f, -3));
pcl::Indices clipped;
clipper.clipPointCloud3D(cloud, clipped);
EXPECT_EQ(clipped, (pcl::Indices{4, 5, 65}));
```

固定 `y=1` 和 `z=0`，用 `2x-1 >= 3` 检查点。有序比较应保留下标 4、5、65，排除平面负侧和 NaN。[运行与核对](../../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/test-command.md#平面与切换边界)
