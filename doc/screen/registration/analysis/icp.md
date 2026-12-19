# 迭代配准和变换估计

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

固定当前位姿或对应集，先比较单轮的矩阵、残差和梯度，随后看最终收敛。保留 Eigen 分解和线搜索。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `FastRobustIterativeClosestPoint::computeWeights`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/fricp.hpp#L475) · 暂缓优化

现有 Eigen 数组和乘法后端可能已经消除逐项开销。

计算位置见[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/fricp.hpp#L475)。

**批量操作**　分块合并残差权重或加权矩阵的临时量。

**复筛**　核对目标展开和临时缓冲，仍有标量指数或多次物化才做，已融合则停。

## `FastRobustIterativeClosestPoint::computeWeightedRigidTransform`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/fricp.hpp#L487) · 暂缓优化

现有 Eigen 数组和乘法后端可能已经消除逐项开销。

计算位置见[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/fricp.hpp#L487)。

**批量操作**　分块合并残差权重或加权矩阵的临时量。

**复筛**　核对目标展开和临时缓冲，仍有标量指数或多次物化才做，已融合则停。

## 本页定义

`registration/include/pcl/registration/impl/fricp.hpp`

- [`template <typename PointSource, typename PointTarget, typename Scalar> typename FastRobustIterativeClosestPoint<PointSource, PointTarget, Scalar>::VectorXd pcl::FastRobustIterativeClosestPoint<PointSource, PointTarget, Scalar>::computeWeights( const VectorXd& residuals, double nu) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/fricp.hpp#L475)，代表函数。
- [`template <typename PointSource, typename PointTarget, typename Scalar> typename FastRobustIterativeClosestPoint<PointSource, PointTarget, Scalar>::Matrix4d pcl::FastRobustIterativeClosestPoint<PointSource, PointTarget, Scalar>::computeWeightedRigidTransform(const Matrix3Xd& source, const Matrix3Xd& target, const VectorXd& weights) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/fricp.hpp#L487)，代表函数。
