# 形状模型描述子距离

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

聚类中心在一轮距离评估内固定。

检查行向量、列向量及同距样本。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `ism::ImplicitShapeModelEstimation::trainISM`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L668) · 推荐优化

当前批次的输入在更新前已确定，分块计算局部贡献，保留冲突写入和下一轮依赖。

源码中的主要遍历范围为 `i_label < locations.size()`、`i_dir < locations.size()`。

**批量操作**　成批求类别上界、点集跨度或类别权重。

**验收**　保留聚类与投票顺序，核对各类大小、最大点距与模型的权重。

## `ism::ImplicitShapeModelEstimation::calculateSigmas`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L904) · 推荐优化

当前批次的输入在更新前已确定，分块计算局部贡献，保留冲突写入和下一轮依赖。

源码中的主要遍历范围为 `i_sigma < training_sigmas_.size()`、`i_object < number_of_objects`、`i_point < number_of_points - 1`、`j_point < number_of_points`、`i_class < number_of_classes`。

**批量操作**　成批求类别上界、点集跨度或类别权重。

**验收**　保留聚类与投票顺序，核对各类大小、最大点距与模型的权重。

## `ism::ImplicitShapeModelEstimation::calculateWeights`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L955) · 推荐优化

当前批次的输入在更新前已确定，分块计算局部贡献，保留冲突写入和下一轮依赖。

源码中的主要遍历范围为 `i_location < locations.size()`、`i_class < number_of_classes`、`i_cluster < number_of_clusters_`、`i_visual_word < number_of_words_in_cluster`、`j_visual_word < number_of_words_in_cluster`。

**批量操作**　成批求类别上界、点集跨度或类别权重。

**验收**　保留聚类与投票顺序，核对各类大小、最大点距与模型的权重。

## `ism::ImplicitShapeModelEstimation::computeKMeansClustering`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L1222) · 推荐优化

当前批次的输入在更新前已确定，分块计算局部贡献，保留冲突写入和下一轮依赖。

源码中的主要遍历范围为 `i_dim < feature_dimension`、`i_point < number_of_points`、`i_attempt < attempts`、`i_cl_center < number_of_clusters`、`i_cluster < number_of_clusters`。

**批量操作**　跨样本计算固定中心的平方距离与逐点最小值。

**相关计算**　[`ism::ImplicitShapeModelEstimation::computeDistance`](descriptor.md#ismimplicitshapemodelestimationcomputedistance)、[`ism::ImplicitShapeModelEstimation::generateCentersPP`](descriptor.md#ismimplicitshapemodelestimationgeneratecenterspp)。

**验收**　随机试选与前缀抽签照旧，保留最小距离和、平局与每轮中心更新。

## `ism::ImplicitShapeModelEstimation::generateCentersPP`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L1388) · 推荐优化

当前批次的输入在更新前已确定，分块计算局部贡献，保留冲突写入和下一轮依赖。

源码中的主要遍历范围为 `i_point < number_of_points`、`i_cluster < number_of_clusters`、`i_trials < trials`、`i_point < number_of_points - 1`、`i_dim < dimension`。

**批量操作**　跨样本计算固定中心的平方距离与逐点最小值。

**相关计算**　[`ism::ImplicitShapeModelEstimation::computeDistance`](descriptor.md#ismimplicitshapemodelestimationcomputedistance)。

**验收**　随机试选与前缀抽签照旧，保留最小距离和、平局与每轮中心更新。

## `ism::ImplicitShapeModelEstimation::computeDistance`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L1480) · 推荐优化

长度从矩阵形状取得，连续分量可以共同计算。

源码中的遍历范围为 `i_dim < dimension`。

**批量操作**　对描述子维度做平方差归约。

**验收**　保持减法精度与求和顺序，比较最终中心选择。

## 本页定义

`recognition/include/pcl/recognition/impl/implicit_shape_model.hpp`

- [`template <int FeatureSize, typename PointT, typename NormalT> bool pcl::ism::ImplicitShapeModelEstimation<FeatureSize, PointT, NormalT>::trainISM (ISMModelPtr& trained_model)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L668)，代表函数。
- [`template <int FeatureSize, typename PointT, typename NormalT> void pcl::ism::ImplicitShapeModelEstimation<FeatureSize, PointT, NormalT>::calculateSigmas (std::vector<float>& sigmas)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L904)，代表函数。
- [`template <int FeatureSize, typename PointT, typename NormalT> void pcl::ism::ImplicitShapeModelEstimation<FeatureSize, PointT, NormalT>::calculateWeights ( const std::vector< LocationInfo, Eigen::aligned_allocator<LocationInfo> >& locations, const Eigen::MatrixXi &labels, std::vector<float>& sigmas, std::vector<std::vector<unsigned int> >& clusters, std::vector<std::vector<float> >& statistical_weights, std::vector<float>& learned_weights)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L955)，代表函数。
- [`template <int FeatureSize, typename PointT, typename NormalT> double pcl::ism::ImplicitShapeModelEstimation<FeatureSize, PointT, NormalT>::computeKMeansClustering ( const Eigen::MatrixXf& points_to_cluster, int number_of_clusters, Eigen::MatrixXi& io_labels, TermCriteria criteria, int attempts, int flags, Eigen::MatrixXf& cluster_centers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L1222)，代表函数。
- [`template <int FeatureSize, typename PointT, typename NormalT> void pcl::ism::ImplicitShapeModelEstimation<FeatureSize, PointT, NormalT>::generateCentersPP ( const Eigen::MatrixXf& data, Eigen::MatrixXf& out_centers, int number_of_clusters, int trials)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L1388)，代表函数。
- [`template <int FeatureSize, typename PointT, typename NormalT> float pcl::ism::ImplicitShapeModelEstimation<FeatureSize, PointT, NormalT>::computeDistance (Eigen::VectorXf& vec_1, Eigen::VectorXf& vec_2)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L1480)，代表函数。
