# 单精度先投影与按布局读取坐标

源点和目标点分别向 `pcl::rvv_load::strided_load3_f32m1` 传入记录步长、三个坐标偏移和当前批长。相邻的 XYZ 按记录步长分段读取，坐标有间隔时逐字段读取。目标法线仍单独按三个偏移读取。向量侧先乘目标点的 y 项，再融合 x 和 z 项，与本次普通构建的计算次序一致[^source]。

```cpp
d = __riscv_vfmul_vv_f32m1(ny, dy, vl);
d = __riscv_vfmacc_vv_f32m1(d, nx, dx, vl);
d = __riscv_vfmacc_vv_f32m1(d, nz, dz, vl);
```

减去三项源点贡献后，把单精度行用于双精度累加。68 对点用例检查已知变换，相邻数用例则检查与普通迭代器的兼容性。[逐版复跑](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/test-command.md#逐版对照)

## 参考资料

[^source]: [实现头补丁](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/patch/v4/transformation_estimation_point_to_plane_lls.hpp.patch)
