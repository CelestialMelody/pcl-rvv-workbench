# 广义 ICP 的目标与导数

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

在一次优化器求值中位姿、对应和各点的 Mahalanobis 矩阵固定。

比较代价、梯度、Hessian 和最终迭代退出条件。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `GeneralizedIterativeClosestPoint::computeCovariances`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/gicp.hpp#L72) · 推荐优化

点表确定后可复用一批分量形成各项贡献，间接读与保序归约计入整次成本。

源码中的主要遍历范围为 `i < static_cast<std::ptrdiff_t>(cloud->size())`、`j < k_correspondences_`、`k < 3`、`l <= k`。

**批量操作**　将已查得的邻居批量累加成均值和六个协方差分量。

**验收**　默认 k 为 20，验证不同 k 与样本不足，保留 Eigen 特征分解和最小轴替换。

## `GeneralizedIterativeClosestPoint::OptimizationFunctorWithIndices::operator()`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/gicp.hpp#L475) · 推荐优化

点对应项独立，矩阵向量积可在各自需要的目标项中复用。

源码中的遍历范围为 `i < m`。

**批量操作**　批量变换对应点并累计加权残差或导数。

**验收**　按函数实际返回项核对，联合求值避免重复残差，保持旋转导数及对称项。

## `GeneralizedIterativeClosestPoint::OptimizationFunctorWithIndices::df`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/gicp.hpp#L506) · 推荐优化

点对应项独立，矩阵向量积可在各自需要的目标项中复用。

源码中的遍历范围为 `i < m`。

**批量操作**　批量变换对应点并累计加权残差或导数。

**验收**　按函数实际返回项核对，联合求值避免重复残差，保持旋转导数及对称项。

## `GeneralizedIterativeClosestPoint::OptimizationFunctorWithIndices::fdf`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/gicp.hpp#L549) · 推荐优化

点对应项独立，矩阵向量积可在各自需要的目标项中复用。

源码中的遍历范围为 `i < m`。

**批量操作**　批量变换对应点并累计加权残差或导数。

**验收**　按函数实际返回项核对，联合求值避免重复残差，保持旋转导数及对称项。

## `GeneralizedIterativeClosestPoint::OptimizationFunctorWithIndices::dfddf`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/gicp.hpp#L593) · 推荐优化

点对应项独立，矩阵向量积可在各自需要的目标项中复用。

源码中的主要遍历范围为 `i < m`、`l < 3`、`i < 3`、`j < 3`、`k < 3`。

**批量操作**　批量变换对应点并累计加权残差或导数。

**验收**　按函数实际返回项核对，联合求值避免重复残差，保持旋转导数及对称项。

## `registration::LUM::computeEdge`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/lum.hpp#L307) · 推荐优化

单条边内的对应固定，求解前后的投影误差都可按点处理。

源码中的主要遍历范围为 `(*corrs)`、`ci != oci`。

**批量操作**　批量形成图边的配对差与矩阵贡献。

**验收**　保留图边更新时序，检查残差平方和和退化边。

## 本页定义

`registration/include/pcl/registration/impl/gicp.hpp`

- [`template <typename PointSource, typename PointTarget, typename Scalar> template <typename PointT> void pcl::GeneralizedIterativeClosestPoint<PointSource, PointTarget, Scalar>::computeCovariances( typename pcl::PointCloud<PointT>::ConstPtr cloud, const typename pcl::search::Search<PointT>::Ptr kdtree, MatricesVector& cloud_covariances)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/gicp.hpp#L72)，代表函数。
- [`template <typename PointSource, typename PointTarget, typename Scalar> inline double pcl::GeneralizedIterativeClosestPoint<PointSource, PointTarget, Scalar>::OptimizationFunctorWithIndices::operator()(const Vector6d& x)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/gicp.hpp#L475)，代表函数。
- [`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::GeneralizedIterativeClosestPoint<PointSource, PointTarget, Scalar>::OptimizationFunctorWithIndices::df(const Vector6d& x, Vector6d& g)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/gicp.hpp#L506)，代表函数。
- [`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::GeneralizedIterativeClosestPoint<PointSource, PointTarget, Scalar>::OptimizationFunctorWithIndices::fdf(const Vector6d& x, double& f, Vector6d& g)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/gicp.hpp#L549)，代表函数。
- [`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::GeneralizedIterativeClosestPoint<PointSource, PointTarget, Scalar>::OptimizationFunctorWithIndices::dfddf(const Vector6d& x, Vector6d& gradient, Matrix6d& hessian)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/gicp.hpp#L593)，代表函数。

`registration/include/pcl/registration/impl/lum.hpp`

- [`template <typename PointT> void pcl::registration::LUM<PointT>::computeEdge(const Edge& e)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/lum.hpp#L307)，代表函数。
