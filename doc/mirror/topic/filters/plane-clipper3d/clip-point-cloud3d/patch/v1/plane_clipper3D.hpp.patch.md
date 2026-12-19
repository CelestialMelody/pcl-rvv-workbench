# 逐字段读取的原始整云裁剪

主题构建将此补丁应用到 PCL 实现头的副本。公开函数从布局兼容且使用有符号 32 位下标的整云调用进入向量循环。[原文件](../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/patch/v1/plane_clipper3D.hpp.patch)

此历史版本仅检查标准布局和单精度成员，紧凑点型仍可能触发加载助手的编译期断言。后续版本先检查 `XYZMembers<PointT>::alignedF32`，不满足时回到普通循环。

## 固定的跨步访问

```cpp
pcl::rvv_load::strided_load3_fields_f32m2<sizeof (PointT),
                                          pcl::rvv::XYZMembers<PointT>::offsets[0],
                                          pcl::rvv::XYZMembers<PointT>::offsets[1],
                                          pcl::rvv::XYZMembers<PointT>::offsets[2]> (chunk, vl, vx, vy, vz);
```

模板实参依次给出记录步长和三个坐标偏移。对于每个向量长度，助手读三个跨步字段。之后执行融合点积、掩码压紧和按命中数写回。[运行与核对](../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/run-command.md#选择实现和检查配置)
