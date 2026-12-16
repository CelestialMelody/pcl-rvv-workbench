# 按 XYZ 成员偏移读取并合并写回

编译期检查点记录对齐、步长、坐标区偏移及其与 XYZ 的对应关系。条件不满足时沿用 PCL 普通循环，点型作者需保证传给 `se3` 的浮点地址有效且对齐。

确认 XYZ 与坐标区共用存储后，按 XYZ 成员偏移读取整批坐标，再调用四字段跨步分段存储。用 `TOPIC_VERSION=v5` 复跑。

```cpp
pcl::rvv_store::strided_store4_seg_f32m2<sizeof (PointT)> (
    cloud_out[i].data, vl, tx, ty, tz, __riscv_vfmv_v_f_f32m2 (1.0f, vl));
```

首点的写入从 `data[0]` 开始，到 `data[3]` 结束。额外的标签和强度保留公开入口准备后的值。

[原文件](../../../../../../../../topic/common/transforms/transform-point-cloud/patch/v5/transforms.hpp.patch) · [核对方法](../../../../../../../topic/common/transforms/transform-point-cloud/tutorial.md)
