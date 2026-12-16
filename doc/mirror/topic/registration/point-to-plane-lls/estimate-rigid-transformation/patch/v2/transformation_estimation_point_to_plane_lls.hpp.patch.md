# 合并方程有限性和近退化检查

单精度分块部分和会溢出，也可能让两列原本独立的约束看起来完全相同。先检查方程是否有限，再对列缩放后的矩阵分解并估计条件[^source]。

```cpp
if (factor.info() != Eigen::Success || !(factor.rcond() > min_reciprocal_condition))
  return false;
```

检查失败时回普通迭代器。66 对近退化输入由此恢复单位矩阵，但条件良好时仍可能丢失微小乘积。[逐版复跑](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/test-command.md#逐版对照)

## 参考资料

[^source]: [实现头补丁](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/patch/v2/transformation_estimation_point_to_plane_lls.hpp.patch)
