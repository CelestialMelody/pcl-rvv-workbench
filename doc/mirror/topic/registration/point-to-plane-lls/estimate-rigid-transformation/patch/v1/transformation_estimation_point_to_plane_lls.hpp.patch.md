# 整云向量累加补丁

单精度分块累加补丁把整云向量分流、跨步加载、按块累加和矩阵求解放入同一个 PCL 实现头。Make 应用补丁后，公开入口在普通迭代器之前调用向量实现[^source]。

```cpp
if (detail::estimatePointToPlaneLLSFullCloudRVV<PointSource, PointTarget, Scalar>(
        cloud_src, cloud_tgt, transformation_matrix))
  return;
```

例如 65 对兼容布局的点会经过九字段有效性过滤，尾部不足向量长度的通道保留先前的部分和。按版本选择命令可再次构建这份补丁。[复跑入口](../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/tutorial.md#四组怎样累计这条点对)

## 参考资料

[^source]: [原文件](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/patch/v1/transformation_estimation_point_to_plane_lls.hpp.patch)
