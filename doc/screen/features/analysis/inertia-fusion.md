# 按旋转轴融合投影与协方差

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `MomentOfInertiaEstimation::compute`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L128) · 推荐优化

每个方向先生成完整 projected_cloud，仅供紧随的协方差计算使用，随后释放，可减少每轴一次临时云写入及重读。

**批量操作**　逐批投影后直接累积协方差。

**相关计算**　[`MomentOfInertiaEstimation::getProjectedCloud`](moments.md#momentofinertiaestimationgetprojectedcloud)、[`MomentOfInertiaEstimation::computeCovarianceMatrix(cloud, covariance_matrix)`](moments.md#momentofinertiaestimationcomputecovariancematrixcloud-covariance_matrix)。

**验收**　固定角度序列，保持投影到点字段的舍入、原 mean_value_ 与样本分母，对照每轴协方差、偏心率、惯量及包围盒，并和只复用缓冲的实现比较。

## 本页定义

`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`

- [`template <typename PointT> void pcl::MomentOfInertiaEstimation<PointT>::compute ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L128)，代表函数。
