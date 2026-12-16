# 直接读取 `data` 数组并合并写回

公开矩阵入口先确认单精度矩阵、标准布局、点对齐和非静态的 `float data[4]`，再检查该成员的偏移。对齐合格且稠密、至少 16 点时，先取两个点数组的基址。每批从输入的 `data` 读三项，在输出的 `data` 写四项。独立的 XYZ 成员不参与稠密变换。用 `TOPIC_VERSION=v6` 复跑。

```cpp
pcl::rvv_load::strided_load3_seg_f32m2<sizeof (PointT)> (
    src_base[i].data, vl, vx, vy, vz);
```

变换保持先旋转再平移的顺序。原地调用先完成整批读取，再写回坐标和齐次分量。非稠密云沿用普通循环的具名分量检查。

[原文件](../../../../../../../../topic/common/transforms/transform-point-cloud/patch/v6/transforms.hpp.patch) · [源码教程](../../../../../../../topic/common/transforms/transform-point-cloud/tutorial.md#选择实现和批长)
