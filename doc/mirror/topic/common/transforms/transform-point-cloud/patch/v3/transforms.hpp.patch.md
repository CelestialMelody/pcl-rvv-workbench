# 旋转求和后再加平移的补丁

对每行先求 y 的乘积，再融合累加 x 和 z 的乘积，最后加该行的平移。用 `TOPIC_VERSION=v3` 复跑。

```cpp
vfloat32m2_t tx = __riscv_vfmul_vf_f32m2 (vy, transform (0, 1), vl);
tx = __riscv_vfmacc_vf_f32m2 (tx, transform (0, 0), vx, vl);
tx = __riscv_vfmacc_vf_f32m2 (tx, transform (0, 2), vz, vl);
tx = __riscv_vfadd_vf_f32m2 (tx, transform (0, 3), vl);
```

最后一条加法使平移在旋转项抵消之后进入结果。坐标按原点序写回，第四分量用跨步存储写 1。

[原文件](../../../../../../../../topic/common/transforms/transform-point-cloud/patch/v3/transforms.hpp.patch) · [实现教程](../../../../../../../topic/common/transforms/transform-point-cloud/tutorial.md#旋转抵消与平移)
