# 边界点的相邻角差

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `BoundaryEstimation::isBoundaryPoint(查询点)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/boundary.hpp#L86) · 推荐优化

computeFeature 提供邻居表，剔除无效与零差后保留 atan2 和排序，连续角度的相邻减法可分块求最大。

**批量操作**　批检有效邻点并归约相邻角差。

[边界用例](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/test/features/test_boundary_estimation.cpp#L86)对查询号和查询点两种入口断言真假，未穷举恰等阈值。

角度首尾差按 2π 减末角再加首角计算。

**验收**　对照不足三邻点、无有效角、单角、跨块相邻对及首尾环绕，最大角差严格大于阈值才返回真。

## 本页定义

`features/include/pcl/features/impl/boundary.hpp`

- [`template <typename PointInT, typename PointNT, typename PointOutT> bool pcl::BoundaryEstimation<PointInT, PointNT, PointOutT>::isBoundaryPoint ( const pcl::PointCloud<PointInT> &cloud, int q_idx, const pcl::Indices &indices, const Eigen::Vector4f &u, const Eigen::Vector4f &v, const float angle_threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/boundary.hpp#L75)，按查询号取点后转发。
- [`template <typename PointInT, typename PointNT, typename PointOutT> bool pcl::BoundaryEstimation<PointInT, PointNT, PointOutT>::isBoundaryPoint ( const pcl::PointCloud<PointInT> &cloud, const PointInT &q_point, const pcl::Indices &indices, const Eigen::Vector4f &u, const Eigen::Vector4f &v, const float angle_threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/boundary.hpp#L86)，代表函数。
