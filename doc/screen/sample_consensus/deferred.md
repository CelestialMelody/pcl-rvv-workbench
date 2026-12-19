# 暂缓优化

本组共 5 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 暂缓原因 |
| --- | --- | --- | --- |
| [`SampleConsensusModelEllipse3D::getDistancesToModel`](analysis/curved.md#sampleconsensusmodelellipse3dgetdistancestomodel) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp#L246) | 跨点批算椭圆局部变换和最近点候选 | 逐点角度搜索会分叉且三角函数实现未明。 |
| [`SampleConsensusModelEllipse3D::selectWithinDistance`](analysis/curved.md#sampleconsensusmodelellipse3dselectwithindistance) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp#L310) | 跨点批算椭圆局部变换和最近点候选 | 逐点角度搜索会分叉且三角函数实现未明。 |
| [`SampleConsensusModelEllipse3D::countWithinDistance`](analysis/curved.md#sampleconsensusmodelellipse3dcountwithindistance) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp#L375) | 跨点批算椭圆局部变换和最近点候选 | 逐点角度搜索会分叉且三角函数实现未明。 |
| [`SampleConsensusModelEllipse3D::projectPoints`](analysis/curved.md#sampleconsensusmodelellipse3dprojectpoints) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp#L465) | 跨点批算椭圆局部变换和最近点候选 | 逐点角度搜索会分叉且三角函数实现未明。 |
| [`internal::optimizeModelCoefficientsEllipse3D::Ellipse3DOptimizationFunctor::operator()`](analysis/curved.md#internaloptimizemodelcoefficientsellipse3dellipse3doptimizationfunctoroperator) | [`sample_consensus/src/sac_model_ellipse3d.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/src/sac_model_ellipse3d.cpp#L26) | 跨点批算椭圆局部变换和最近点候选 | 逐点角度搜索会分叉且三角函数实现未明。 |

## 定义归属

### `SampleConsensusModelEllipse3D::getDistancesToModel`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp`

- 代表函数　[`template <typename PointT> void pcl::SampleConsensusModelEllipse3D<PointT>::getDistancesToModel (const Eigen::VectorXf &model_coefficients, std::vector<double> &distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp#L246)

### `SampleConsensusModelEllipse3D::selectWithinDistance`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp`

- 代表函数　[`template <typename PointT> void pcl::SampleConsensusModelEllipse3D<PointT>::selectWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold, Indices &inliers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp#L310)

### `SampleConsensusModelEllipse3D::countWithinDistance`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp`

- 代表函数　[`template <typename PointT> std::size_t pcl::SampleConsensusModelEllipse3D<PointT>::countWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp#L375)

### `SampleConsensusModelEllipse3D::projectPoints`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp`

- 代表函数　[`template <typename PointT> void pcl::SampleConsensusModelEllipse3D<PointT>::projectPoints ( const Indices &inliers, const Eigen::VectorXf &model_coefficients, PointCloud &projected_points, bool copy_data_fields) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp#L465)

### `internal::optimizeModelCoefficientsEllipse3D::Ellipse3DOptimizationFunctor::operator()`

`sample_consensus/src/sac_model_ellipse3d.cpp`

- 代表函数　[`int pcl::internal::optimizeModelCoefficientsEllipse3D::Ellipse3DOptimizationFunctor::operator() (const Eigen::VectorXd &x, Eigen::VectorXd &fvec) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/src/sac_model_ellipse3d.cpp#L26)
