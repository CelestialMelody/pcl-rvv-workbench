# 正态分布变换的单元统计

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

分开评估建格时的样本累加与迭代时的候选单元计算。

核对稀疏单元、退化特征值和优化器收敛。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `NormalDistributionsTransform::computeDerivatives`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/ndt.hpp#L210) · 暂缓优化

有效单元数和分散的协方差读取可能不够支撑同批求值。

源码中的主要遍历范围为 `idx < static_cast<std::ptrdiff_t>(input_->size())`、`neighborhood`。

**批量操作**　按查询分块形成邻近单元的残差和导数。

**复筛**　按半径设置统计查询返回量和 Hessian 开关，测聚集成本及向量指数对收敛的影响。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `NormalDistributionsTransform::computeHessian`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/ndt.hpp#L515) · 暂缓优化

有效单元数和分散的协方差读取可能不够支撑同批求值。

源码中的主要遍历范围为 `idx < input_->size()`、`neighborhood`。

**批量操作**　按查询分块形成邻近单元的残差和导数。

**复筛**　按半径设置统计查询返回量和 Hessian 开关，测聚集成本及向量指数对收敛的影响。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `ndt2d::NormalDist::estimateParams`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/ndt_2d.hpp#L118) · 推荐优化

点下标列表在清空前固定，矩阵项共用 XY。

源码中的遍历范围为 `pt_indices_`。

**批量操作**　对单元内二维点同时累计和与外积。

**验收**　保持 min_n_ 判定、特征值下限、逆矩阵和清空时机。

## 本页定义

`registration/include/pcl/registration/impl/ndt.hpp`

- [`template <typename PointSource, typename PointTarget, typename Scalar> double pcl::NormalDistributionsTransform<PointSource, PointTarget, Scalar>::computeDerivatives( Eigen::Matrix<double, 6, 1>& score_gradient, Eigen::Matrix<double, 6, 6>& hessian, const PointCloudSource& trans_cloud, const Eigen::Matrix<double, 6, 1>& transform, bool compute_hessian)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/ndt.hpp#L210)，代表函数。
- [`template <typename PointSource, typename PointTarget, typename Scalar> void pcl::NormalDistributionsTransform<PointSource, PointTarget, Scalar>::computeHessian( Eigen::Matrix<double, 6, 6>& hessian, const PointCloudSource& trans_cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/ndt.hpp#L515)，代表函数。

`registration/include/pcl/registration/impl/ndt_2d.hpp`

- [`void pcl::ndt2d::NormalDist::estimateParams(const PointCloud& cloud, double min_covar_eigvalue_mult = 0.001)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/ndt_2d.hpp#L118)，代表函数。
