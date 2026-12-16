# 单独写回齐次分量

XYZ 写回后，按点记录步长将第四分量写成 1。用 `TOPIC_VERSION=v2` 复跑。

```cpp
pcl::rvv_store::strided_store_f32m2<sizeof (PointT)> (
    cloud_out[i].data + 3, __riscv_vfmv_v_f_f32m2 (1.0f, vl), vl);
```

用 `TransformPclCompatibility.ResetsFourthLane` 核对两种复制标志、异地和原地写回。

[原文件](../../../../../../../../topic/common/transforms/transform-point-cloud/patch/v2/transforms.hpp.patch) · [兼容性用例](../../../../../../../../topic/common/transforms/transform-point-cloud/doc/test-command.md)
