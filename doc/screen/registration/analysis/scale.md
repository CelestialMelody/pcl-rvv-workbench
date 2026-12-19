# 点集对齐的尺度估计

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

固定当前旋转后按列处理对应点。JacobiSVD 和反射修正仍走原流程。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `registration::TransformationEstimationSVDScale::getTransformationFromCorrelation`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_svd_scale.hpp#L48) · 推荐优化

只为点积生成的动态旋转矩阵可分块消费，减少中间写回。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_svd_scale.hpp#L48)中的 `x < 3`、`corrIdx < cloud_src_demean.cols()` 核对批量边界。

**批量操作**　按列融合旋转结果及尺度分子分母的归约。

**验收**　零分母、反射修正、三轴乘积顺序、float 尺度和最终平移。

## 本页定义

`registration/include/pcl/registration/impl/transformation_estimation_svd_scale.hpp`

- [`template <typename PointSource, typename PointTarget, typename Scalar> void pcl::registration::TransformationEstimationSVDScale<PointSource, PointTarget, Scalar>::getTransformationFromCorrelation( const Eigen::Matrix<Scalar, Eigen::Dynamic, Eigen::Dynamic>& cloud_src_demean, const Eigen::Matrix<Scalar, 4, 1>& centroid_src, const Eigen::Matrix<Scalar, Eigen::Dynamic, Eigen::Dynamic>& cloud_tgt_demean, const Eigen::Matrix<Scalar, 4, 1>& centroid_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_svd_scale.hpp#L48)，代表函数。
