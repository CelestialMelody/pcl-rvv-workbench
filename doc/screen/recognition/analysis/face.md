# 人脸样本与节点统计

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

样本集合固定后，按编号聚集训练样本，保持树分裂和选择顺序。

对照空节点、只有负类、重复正类和退化协方差。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `face_detection::PoseClassRegressionVarianceStatsEstimator::computeMeanAndCovarianceOffset`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/face_detection/rf_face_utils.h#L229) · 推荐优化

当前批次的输入在更新前已确定，分块计算局部贡献，保留冲突写入和下一轮依赖。

源码中的遍历范围为 `i < point_count`。

**批量操作**　同步累计平移或旋转三分量与六个二阶积。

**验收**　按原样本数缩放，保留旋转分量约定并比较对称矩阵各项。

## `face_detection::PoseClassRegressionVarianceStatsEstimator::computeMeanAndCovarianceAngles`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/face_detection/rf_face_utils.h#L273) · 推荐优化

当前批次的输入在更新前已确定，分块计算局部贡献，保留冲突写入和下一轮依赖。

源码中的遍历范围为 `i < point_count`。

**批量操作**　同步累计平移或旋转三分量与六个二阶积。

**验收**　按原样本数缩放，保留旋转分量约定并比较对称矩阵各项。

## `face_detection::PoseClassRegressionVarianceStatsEstimator::computeAndSetNodeStats`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/face_detection/rf_face_utils.h#L471) · 推荐优化

当前批次的输入在更新前已确定，分块计算局部贡献，保留冲突写入和下一轮依赖。

源码中的遍历范围为 `example_index < num_of_examples`。

**批量操作**　同步归约标签并筛出正样本编号。

**相关计算**　[`face_detection::PoseClassRegressionVarianceStatsEstimator::computeMeanAndCovarianceOffset`](face.md#face_detectionposeclassregressionvariancestatsestimatorcomputemeanandcovarianceoffset)、[`face_detection::PoseClassRegressionVarianceStatsEstimator::computeMeanAndCovarianceAngles`](face.md#face_detectionposeclassregressionvariancestatsestimatorcomputemeanandcovarianceangles)。

**验收**　保持标签均值、方差和正类顺序，复用两个协方差入口。

## 本页定义

`recognition/include/pcl/recognition/face_detection/rf_face_utils.h`

- [`inline unsigned int pcl::face_detection::PoseClassRegressionVarianceStatsEstimator::computeMeanAndCovarianceOffset(DataSet & data_set, std::vector<ExampleIndex> & examples, Eigen::Matrix3d & covariance_matrix, Eigen::Vector3d & centroid) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/face_detection/rf_face_utils.h#L229)，代表函数。
- [`inline unsigned int pcl::face_detection::PoseClassRegressionVarianceStatsEstimator::computeMeanAndCovarianceAngles(DataSet & data_set, std::vector<ExampleIndex> & examples, Eigen::Matrix3d & covariance_matrix, Eigen::Vector3d & centroid) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/face_detection/rf_face_utils.h#L273)，代表函数。
- [`void pcl::face_detection::PoseClassRegressionVarianceStatsEstimator::computeAndSetNodeStats(DataSet & data_set, std::vector<ExampleIndex> & examples, std::vector<LabelDataType> & label_data, NodeType & node) const override`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/face_detection/rf_face_utils.h#L471)，代表函数。
