# 将 27 项贡献累加到双精度通道

系数行仍在单精度下构造。扩宽乘加把两个单精度分量的乘积直接计入双精度部分和[^source]。

```cpp
aa = __riscv_vfwmacc_vv_f64m2_tu(aa, a, a, vl);
ab = __riscv_vfwmacc_vv_f64m2_tu(ab, a, b, vl);
```

以同样的扩宽方式累加右端，64 个微小贡献之和可以保留为 2 的 −148 次幂。先做坐标差仍会改变大切向位移下的投影。[逐版复跑](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/test-command.md#逐版对照)

## 参考资料

[^source]: [实现头补丁](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/patch/v3/transformation_estimation_point_to_plane_lls.hpp.patch)
