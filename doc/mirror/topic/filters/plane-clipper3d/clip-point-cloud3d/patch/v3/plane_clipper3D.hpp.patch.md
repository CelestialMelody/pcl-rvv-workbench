# 按坐标间距选择读法的整云裁剪

按坐标间距选择读法的整云实现调用 PCL 公共跨步加载助手，编译时决定合读或逐字段读取。[补丁](../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/patch/v3/plane_clipper3D.hpp.patch)

```cpp
pcl::rvv_load::strided_load3_f32m2<sizeof (PointT),
                                   pcl::rvv::XYZMembers<PointT>::offsets[0],
                                   pcl::rvv::XYZMembers<PointT>::offsets[1],
                                   pcl::rvv::XYZMembers<PointT>::offsets[2]> (chunk, vl, vx, vy, vz);
```

- `sizeof (PointT)` 决定从一个点到下一个点前进的字节数。
- 三个偏移相邻时，助手从 x 所在的位置一次取齐一批点的 XYZ。
- 偏移之间有空隙时，助手按实际地址分别读取三个字段。
- 读出的值继续按目标 Release 顺序计算点积，并将命中的原下标追加到已有输出。[运行与核对](../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/run-command.md#核对性能程序)
