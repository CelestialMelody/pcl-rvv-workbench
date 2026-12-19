# 暂缓优化

本组共 10 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 暂缓原因 |
| --- | --- | --- | --- |
| [`FastRobustIterativeClosestPoint::computeWeights`](analysis/icp.md#fastrobustiterativeclosestpointcomputeweights) | [`registration/include/pcl/registration/impl/fricp.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/fricp.hpp#L475) | 分块合并残差权重或加权矩阵的临时量 | 现有 Eigen 数组和乘法后端可能已经消除逐项开销。 |
| [`FastRobustIterativeClosestPoint::computeWeightedRigidTransform`](analysis/icp.md#fastrobustiterativeclosestpointcomputeweightedrigidtransform) | [`registration/include/pcl/registration/impl/fricp.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/fricp.hpp#L487) | 分块合并残差权重或加权矩阵的临时量 | 现有 Eigen 数组和乘法后端可能已经消除逐项开销。 |
| [`NormalDistributionsTransform::computeDerivatives`](analysis/ndt.md#normaldistributionstransformcomputederivatives) | [`registration/include/pcl/registration/impl/ndt.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/ndt.hpp#L210) | 按查询分块形成邻近单元的残差和导数 | 有效单元数和分散的协方差读取可能不够支撑同批求值。 |
| [`NormalDistributionsTransform::computeHessian`](analysis/ndt.md#normaldistributionstransformcomputehessian) | [`registration/include/pcl/registration/impl/ndt.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/ndt.hpp#L515) | 按查询分块形成邻近单元的残差和导数 | 有效单元数和分散的协方差读取可能不够支撑同批求值。 |
| [`registration::TransformationEstimationLM::OptimizationFunctor::operator()`](analysis/estimation.md#registrationtransformationestimationlmoptimizationfunctoroperator) | [`registration/include/pcl/registration/impl/transformation_estimation_lm.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_lm.hpp#L239) | 跨点并行变换并写入残差 | 可替换的 warp 与距离函数可能依赖逐点状态。 |
| [`registration::TransformationEstimationLM::OptimizationFunctorWithIndices::operator()`](analysis/estimation.md#registrationtransformationestimationlmoptimizationfunctorwithindicesoperator) | [`registration/include/pcl/registration/impl/transformation_estimation_lm.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_lm.hpp#L267) | 跨点并行变换并写入残差 | 可替换的 warp 与距离函数可能依赖逐点状态。 |
| [`registration::TransformationEstimationPointToPlaneWeighted::OptimizationFunctor::operator()`](analysis/estimation.md#registrationtransformationestimationpointtoplaneweightedoptimizationfunctoroperator) | [`registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_weighted.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_weighted.hpp#L276) | 跨点并行变换并写入残差 | 可替换的 warp 与距离函数可能依赖逐点状态。 |
| [`registration::TransformationEstimationPointToPlaneWeighted::OptimizationFunctorWithIndices::operator()`](analysis/estimation.md#registrationtransformationestimationpointtoplaneweightedoptimizationfunctorwithindicesoperator) | [`registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_weighted.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_weighted.hpp#L307) | 跨点并行变换并写入残差 | 可替换的 warp 与距离函数可能依赖逐点状态。 |
| [`registration::TransformationEstimationSVD::estimateRigidTransformation`](analysis/estimation.md#registrationtransformationestimationsvdestimaterigidtransformation) | [`registration/include/pcl/registration/impl/transformation_estimation_svd.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_svd.hpp#L128) | 分块装配 Umeyama 输入矩阵 | 其余路径已复用公共统计，单纯装列受迭代器访问方式限制。 |
| [`registration::CorrespondenceRejectorSurfaceNormal::getRemainingCorrespondences`](analysis/correspondence.md#registrationcorrespondencerejectorsurfacenormalgetremainingcorrespondences) | [`registration/src/correspondence_rejection_surface_normal.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/src/correspondence_rejection_surface_normal.cpp#L43) | 按配对索引批读法向并判断评分 | 实际数据容器经虚接口分派，不能假定任意评分等于点积。 |

## 定义归属

### `FastRobustIterativeClosestPoint::computeWeights`

`registration/include/pcl/registration/impl/fricp.hpp`

- 代表函数　[`template <typename PointSource, typename PointTarget, typename Scalar> typename FastRobustIterativeClosestPoint<PointSource, PointTarget, Scalar>::VectorXd pcl::FastRobustIterativeClosestPoint<PointSource, PointTarget, Scalar>::computeWeights( const VectorXd& residuals, double nu) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/fricp.hpp#L475)

### `FastRobustIterativeClosestPoint::computeWeightedRigidTransform`

`registration/include/pcl/registration/impl/fricp.hpp`

- 代表函数　[`template <typename PointSource, typename PointTarget, typename Scalar> typename FastRobustIterativeClosestPoint<PointSource, PointTarget, Scalar>::Matrix4d pcl::FastRobustIterativeClosestPoint<PointSource, PointTarget, Scalar>::computeWeightedRigidTransform(const Matrix3Xd& source, const Matrix3Xd& target, const VectorXd& weights) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/fricp.hpp#L487)

### `NormalDistributionsTransform::computeDerivatives`

`registration/include/pcl/registration/impl/ndt.hpp`

- 代表函数　[`template <typename PointSource, typename PointTarget, typename Scalar> double pcl::NormalDistributionsTransform<PointSource, PointTarget, Scalar>::computeDerivatives( Eigen::Matrix<double, 6, 1>& score_gradient, Eigen::Matrix<double, 6, 6>& hessian, const PointCloudSource& trans_cloud, const Eigen::Matrix<double, 6, 1>& transform, bool compute_hessian)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/ndt.hpp#L210)

### `NormalDistributionsTransform::computeHessian`

`registration/include/pcl/registration/impl/ndt.hpp`

- 代表函数　[`template <typename PointSource, typename PointTarget, typename Scalar> void pcl::NormalDistributionsTransform<PointSource, PointTarget, Scalar>::computeHessian( Eigen::Matrix<double, 6, 6>& hessian, const PointCloudSource& trans_cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/ndt.hpp#L515)

### `registration::TransformationEstimationLM::OptimizationFunctor::operator()`

`registration/include/pcl/registration/impl/transformation_estimation_lm.hpp`

- 代表函数　[`template <typename PointSource, typename PointTarget, typename MatScalar> int pcl::registration::TransformationEstimationLM<PointSource, PointTarget, MatScalar>::OptimizationFunctor::operator()(const VectorX& x, VectorX& fvec) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_lm.hpp#L239)

### `registration::TransformationEstimationLM::OptimizationFunctorWithIndices::operator()`

`registration/include/pcl/registration/impl/transformation_estimation_lm.hpp`

- 代表函数　[`template <typename PointSource, typename PointTarget, typename MatScalar> int pcl::registration::TransformationEstimationLM<PointSource, PointTarget, MatScalar>::OptimizationFunctorWithIndices::operator()(const VectorX& x, VectorX& fvec) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_lm.hpp#L267)

### `registration::TransformationEstimationPointToPlaneWeighted::OptimizationFunctor::operator()`

`registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_weighted.hpp`

- 代表函数　[`template <typename PointSource, typename PointTarget, typename MatScalar> int pcl::registration::TransformationEstimationPointToPlaneWeighted< PointSource, PointTarget, MatScalar>::OptimizationFunctor::operator()(const VectorX& x, VectorX& fvec) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_weighted.hpp#L276)

### `registration::TransformationEstimationPointToPlaneWeighted::OptimizationFunctorWithIndices::operator()`

`registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_weighted.hpp`

- 代表函数　[`template <typename PointSource, typename PointTarget, typename MatScalar> int pcl::registration::TransformationEstimationPointToPlaneWeighted< PointSource, PointTarget, MatScalar>::OptimizationFunctorWithIndices::operator()(const VectorX& x, VectorX& fvec) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_weighted.hpp#L307)

### `registration::TransformationEstimationSVD::estimateRigidTransformation`

`registration/include/pcl/registration/impl/transformation_estimation_svd.hpp`

- 参数适配或转发，共用同一结果　[`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationSVD<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::PointCloud<PointTarget>& cloud_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_svd.hpp#L51)
- 参数适配或转发，共用同一结果　[`template <typename PointSource, typename PointTarget, typename Scalar> void pcl::registration::TransformationEstimationSVD<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::Indices& indices_src, const pcl::PointCloud<PointTarget>& cloud_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_svd.hpp#L72)
- 参数适配或转发，共用同一结果　[`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationSVD<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::Indices& indices_src, const pcl::PointCloud<PointTarget>& cloud_tgt, const pcl::Indices& indices_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_svd.hpp#L93)
- 参数适配或转发，共用同一结果　[`template <typename PointSource, typename PointTarget, typename Scalar> void pcl::registration::TransformationEstimationSVD<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::PointCloud<PointTarget>& cloud_tgt, const pcl::Correspondences& correspondences, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_svd.hpp#L115)
- 代表函数　[`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationSVD<PointSource, PointTarget, Scalar>::estimateRigidTransformation(ConstCloudIterator<PointSource>& source_it, ConstCloudIterator<PointTarget>& target_it, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_svd.hpp#L128)

### `registration::CorrespondenceRejectorSurfaceNormal::getRemainingCorrespondences`

`registration/src/correspondence_rejection_surface_normal.cpp`

- 代表函数　[`void pcl::registration::CorrespondenceRejectorSurfaceNormal::getRemainingCorrespondences( const pcl::Correspondences& original_correspondences, pcl::Correspondences& remaining_correspondences)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/src/correspondence_rejection_surface_normal.cpp#L43)
