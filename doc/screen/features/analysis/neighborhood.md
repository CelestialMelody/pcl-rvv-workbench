# RIFT 和 RSD 的邻域统计

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

从每次查询返回的邻居表取样，先保留同箱累加次序，再查距离和角度计算。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `RIFTEstimation::computeRIFT`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rift.hpp#L49) · 暂缓优化

平滑数学调用或同桶更新可能主导。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rift.hpp#L49)中的 `idx < indices.size()`、`g_idx <= g_idx_max`、`d_idx <= d_idx_max` 核对批量边界。

**批量操作**　同时计算邻点的距离和投票权重。

**复筛**　检查有效邻点、重复桶和数学调用占比，独立算术充足才试，否则停。

## `computeRSD(PointInT)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rsd.hpp#L48) · 暂缓优化

平滑数学调用或同桶更新可能主导。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rsd.hpp#L48)中的 `auto& minmax: min_max_angle_by_dist`、`i != end`、`di<nr_subdiv` 核对批量边界。

**批量操作**　同时计算邻点的距离和投票权重。

**复筛**　检查有效邻点、重复桶和数学调用占比，独立算术充足才试，否则停。

## `computeRSD(vector)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rsd.hpp#L148) · 暂缓优化

平滑数学调用或同桶更新可能主导。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rsd.hpp#L148)中的 `di<nr_subdiv`、`i != end` 核对批量边界。

**批量操作**　同时计算邻点的距离和投票权重。

**复筛**　检查有效邻点、重复桶和数学调用占比，独立算术充足才试，否则停。

## 本页定义

`features/include/pcl/features/impl/rift.hpp`

- [`template <typename PointInT, typename GradientT, typename PointOutT> void pcl::RIFTEstimation<PointInT, GradientT, PointOutT>::computeRIFT ( const PointCloudIn &cloud, const PointCloudGradient &gradient, int p_idx, float radius, const pcl::Indices &indices, const std::vector<float> &sqr_distances, Eigen::MatrixXf &rift_descriptor)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rift.hpp#L49)，代表函数。

`features/include/pcl/features/impl/rsd.hpp`

- [`template <typename PointInT, typename PointNT, typename PointOutT> Eigen::MatrixXf pcl::computeRSD (const pcl::PointCloud<PointInT> &surface, const pcl::PointCloud<PointNT> &normals, const pcl::Indices &indices, double max_dist, int nr_subdiv, double plane_radius, PointOutT &radii, bool compute_histogram)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rsd.hpp#L48)，代表函数。
- [`template <typename PointNT, typename PointOutT> Eigen::MatrixXf pcl::computeRSD (const pcl::PointCloud<PointNT> &normals, const pcl::Indices &indices, const std::vector<float> &sqr_dists, double max_dist, int nr_subdiv, double plane_radius, PointOutT &radii, bool compute_histogram)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rsd.hpp#L148)，代表函数。
