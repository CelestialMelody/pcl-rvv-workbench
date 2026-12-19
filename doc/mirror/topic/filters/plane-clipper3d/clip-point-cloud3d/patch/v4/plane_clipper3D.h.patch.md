# 普通路径成员声明

在 `PlaneClipper3D` 类的私有区声明独立普通函数 `clipPointCloud3DStandard`，公开函数继续使用既有签名。[声明补丁](../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/patch/v4/plane_clipper3D.h.patch)

```cpp
void
clipPointCloud3DStandard (const pcl::PointCloud<PointT>& cloud_in,
                          Indices& clipped, const Indices& indices) const;
```

普通成员仍通过 `clipPoint3D` 逐点判定，可尊重派生类的覆盖。公共声明采用 PCL 根目录下的 `pcl/filters/clipper3D.h` 引用，确保隔离头文件与 `BoxClipper3D` 共同引用同一基类定义。[分发实现](plane_clipper3D.hpp.patch.md)
