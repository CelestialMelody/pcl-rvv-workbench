# 投影分布矩阵

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `ROPSEstimation::getDistributionMatrix`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rops_estimation.hpp#L456) · 推荐优化

每张投影图的两维和箱宽已固定，同行列冲突只限制加一写回，清零和最终整矩阵缩放保留 Eigen。

**批量操作**　成批计算两个轴的箱号及上端点修正。

**验收**　分别对照三种投影、最大值恰入末箱、重复箱和空云，零宽轴回退，保持除以 max(1, 点数) 的顺序。

## 本页定义

`features/include/pcl/features/impl/rops_estimation.hpp`

- [`template <typename PointInT, typename PointOutT> void pcl::ROPSEstimation <PointInT, PointOutT>::getDistributionMatrix (const unsigned int projection, const Eigen::Vector3f& min, const Eigen::Vector3f& max, const PointCloudIn& cloud, Eigen::MatrixXf& matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rops_estimation.hpp#L456)，代表函数。
