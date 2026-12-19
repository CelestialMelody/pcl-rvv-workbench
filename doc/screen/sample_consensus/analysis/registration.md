# 配准模型的一致性检验

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

源和目标索引按位置配对，变换矩阵在扫描中固定。

核对索引长度不一致、重复匹配、极小深度及阈值边界。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `SampleConsensusModelRegistration::getDistancesToModel`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration.hpp#L100) · 推荐优化

变换系数复用，目标点可按对应下标聚集。

源码中的遍历范围为 `i < indices_->size()`。

该入口按样本顺序写满距离向量，需要给每一个位置保留结果，不能直接复用阈值筛选的跳过规则。

**批量操作**　同时变换多个源点并求对应点残差。

**验收**　选择与计数用严格平方阈值，距离表输出范数。

## `SampleConsensusModelRegistration::selectWithinDistance`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration.hpp#L146) · 推荐优化

变换系数复用，目标点可按对应下标聚集。

源码中的遍历范围为 `i < indices_->size()`。

按每块掩码的命中数推进写指针，对下标和 error_sqr_dists_ 同步压缩，单查两者在零命中和验模失败后的状态。

**批量操作**　同时变换多个源点并求对应点残差。

**验收**　选择与计数用严格平方阈值，距离表输出范数。

## `SampleConsensusModelRegistration::countWithinDistance`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration.hpp#L203) · 推荐优化

变换系数复用，目标点可按对应下标聚集。

源码中的遍历范围为 `i < indices_->size()`。

只累加每批命中位数，最后与逐点计数比较，不引入选择入口的写回成本。

**批量操作**　同时变换多个源点并求对应点残差。

**验收**　选择与计数用严格平方阈值，距离表输出范数。

## `SampleConsensusModelRegistration::estimateRigidTransformationSVD`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration.hpp#L289) · 推荐优化

求解前已有完整对应或内点列表，可分块抽取需要的字段，分别核对布局转换和求解输出。

源码中的遍历范围为 `i < indices_src.size()`。

**批量操作**　成批聚集源和目标并转换成双精度列。

**验收**　以长内点列表进入优化入口，最小样本回退，保持 Umeyama 和末端 16 项布局。

## `SampleConsensusModelRegistration2D::getDistancesToModel`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration_2d.hpp#L66) · 推荐优化

相机参数在整组对应点间共享，二维差值独立。

源码中的遍历范围为 `i < indices_->size()`。

该入口按样本顺序写满距离向量，需要给每一个位置保留结果，不能直接复用阈值筛选的跳过规则。

**批量操作**　批量变换、投影并求像素平方差。

**验收**　保留透视除法及零深度行为，核对距离表开方与严格平方阈值。

## `SampleConsensusModelRegistration2D::selectWithinDistance`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration_2d.hpp#L120) · 推荐优化

相机参数在整组对应点间共享，二维差值独立。

源码中的遍历范围为 `i < indices_->size()`。

按每块掩码的命中数推进写指针，对下标和 error_sqr_dists_ 同步压缩，单查两者在零命中和验模失败后的状态。

**批量操作**　批量变换、投影并求像素平方差。

**验收**　保留透视除法及零深度行为，核对距离表开方与严格平方阈值。

## `SampleConsensusModelRegistration2D::countWithinDistance`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration_2d.hpp#L180) · 推荐优化

相机参数在整组对应点间共享，二维差值独立。

源码中的遍历范围为 `i < indices_->size()`。

只累加每批命中位数，最后与逐点计数比较，不引入选择入口的写回成本。

**批量操作**　批量变换、投影并求像素平方差。

**验收**　保留透视除法及零深度行为，核对距离表开方与严格平方阈值。

## 本页定义

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration.hpp`

- [`template <typename PointT> void pcl::SampleConsensusModelRegistration<PointT>::getDistancesToModel (const Eigen::VectorXf &model_coefficients, std::vector<double> &distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration.hpp#L100)，代表函数。
- [`template <typename PointT> void pcl::SampleConsensusModelRegistration<PointT>::selectWithinDistance (const Eigen::VectorXf &model_coefficients, const double threshold, Indices &inliers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration.hpp#L146)，代表函数。
- [`template <typename PointT> std::size_t pcl::SampleConsensusModelRegistration<PointT>::countWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration.hpp#L203)，代表函数。
- [`template <typename PointT> void pcl::SampleConsensusModelRegistration<PointT>::estimateRigidTransformationSVD ( const pcl::PointCloud<PointT> &cloud_src, const Indices &indices_src, const pcl::PointCloud<PointT> &cloud_tgt, const Indices &indices_tgt, Eigen::VectorXf &transform) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration.hpp#L289)，代表函数。

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration_2d.hpp`

- [`template <typename PointT> void pcl::SampleConsensusModelRegistration2D<PointT>::getDistancesToModel (const Eigen::VectorXf &model_coefficients, std::vector<double> &distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration_2d.hpp#L66)，代表函数。
- [`template <typename PointT> void pcl::SampleConsensusModelRegistration2D<PointT>::selectWithinDistance (const Eigen::VectorXf &model_coefficients, const double threshold, Indices &inliers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration_2d.hpp#L120)，代表函数。
- [`template <typename PointT> std::size_t pcl::SampleConsensusModelRegistration2D<PointT>::countWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration_2d.hpp#L180)，代表函数。
