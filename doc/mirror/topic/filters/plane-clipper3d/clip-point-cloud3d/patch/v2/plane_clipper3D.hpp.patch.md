# 保留派生类和子集判据的逐字段裁剪

补丁按目标 Release 的普通求值次序计算平面判据。[原文件](../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/patch/v2/plane_clipper3D.hpp.patch)

## 乘加顺序与整数输出

```cpp
vfloat32m2_t distance = __riscv_vfmul_vf_f32m2 (vy, b, vl);
distance = __riscv_vfmacc_vf_f32m2 (distance, a, vx, vl);
distance = __riscv_vfmacc_vf_f32m2 (distance, c, vz, vl);
const vbool16_t keep = __riscv_vmfge_vf_f32m2_b16 (distance, neg_d, vl);
```

- 先舍入 `b*y`，随后两次融合乘加依次加入 `a*x` 和 `c*z`。
- 这个次序对整个向量循环生效，决定每个下标能否通过包含等号的阈值比较。
- 公开入口在整云分支内才检查 RVV 条件。
- 显式子集交给原循环处理顺序与重复项。[边界用例与复跑](../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/test-command.md#平面与切换边界)
