# 决策模型与聚类统计

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

树的路径按样本条件选择，集中处理路径之外的标签、响应或特征维。

检查空分支、阈值相同、簇为空和距离并列时的原结果。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `DecisionForestEvaluator::evaluate`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/dt/decision_forest_evaluator.hpp#L71) · 推荐优化

连续响应或标签可在当前模型固定后按块处理，保持普通精度、分支及归约次序。

源码中的主要遍历范围为 `forest_index < forest.size()`、`label_index < label_data.size()`。

**批量操作**　对森林输出的标签分量统一缩放。

**验收**　树遍历和加标顺序照旧，验证不同树数与标签精度。

## `DecisionTreeTrainer::createThresholdsUniform`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/dt/decision_tree_trainer.hpp#L258) · 推荐优化

连续响应或标签可在当前模型固定后按块处理，保持普通精度、分支及归约次序。

源码中的主要遍历范围为 `value_index < num_of_values`、`threshold_index < num_of_thresholds`。

**批量操作**　批量归约响应边界并等间隔生成阈值。

**验收**　核对常值响应、无效响应及最后一个阈值。

## `FernTrainer::createThresholdsUniform`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/ferns/fern_trainer.hpp#L290) · 推荐优化

连续响应或标签可在当前模型固定后按块处理，保持普通精度、分支及归约次序。

源码中的主要遍历范围为 `value_index < num_of_values`、`threshold_index < num_of_thresholds`。

**批量操作**　批量归约响应边界并等间隔生成阈值。

**验收**　核对常值响应、无效响应及最后一个阈值。

## `Kmeans::distance`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/kmeans.h#L129) · 推荐优化

向量内部连续，距离或中心各分量无需查树。

源码中的遍历范围为 `cpx != cpx_end`。

**批量操作**　跨特征维求平方距离或累加簇中心。

**验收**　按原簇成员顺序更新中心，核对维数和除数。

## `MultiChannel2DComparisonFeatureHandler::evaluateFeature`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h#L116) · 推荐优化

本次特征偏移共享，结果与标志分别连续写出。

源码中的遍历范围为 `example_index < examples.size()`。

**批量操作**　对多个样本并行提取两处通道并计算差值。

**验收**　只覆盖确定的内建访问器，保留越界和缺失标志。

## `ScaledMultiChannel2DComparisonFeatureHandler::evaluateFeature`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h#L265) · 推荐优化

本次特征偏移共享，结果与标志分别连续写出。

源码中的遍历范围为 `example_index < examples.size()`。

**批量操作**　对多个样本并行提取两处通道并计算差值。

**验收**　只覆盖确定的内建访问器，保留越界和缺失标志。

## `RegressionVarianceStatsEstimator::computeInformationGain`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/regression_variance_stats_estimator.h#L158) · 暂缓优化

分支估计器可替换，先验证分支判定能否与统计阶段分开。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/regression_variance_stats_estimator.h#L158)中的 `branch_index < num_of_branches`、`example_index < num_of_examples`、`branch_index < num_of_branches + 1` 核对批量边界。

**批量操作**　批量判断特征分支或统计节点样本。

**复筛**　核对具体实例与节点宽度，纯数值大节点才做，有状态回调或小节点则停。

## `RegressionVarianceStatsEstimator::computeBranchIndices`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/regression_variance_stats_estimator.h#L226) · 暂缓优化

分支估计器可替换，结果约定与副作用未确定。

源码中的遍历范围为 `result_index < num_of_results`。

**批量操作**　按响应与阈值成批生成分支号。

**复筛**　检查实际估计器能否化为固定比较及无效值分流。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `RegressionVarianceStatsEstimator::computeAndSetNodeStats`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/regression_variance_stats_estimator.h#L269) · 推荐优化

连续响应或标签可在当前模型固定后按块处理，保持普通精度、分支及归约次序。

源码中的遍历范围为 `example_index < num_of_examples`。

**批量操作**　批量累计标签及平方和。

**验收**　检查使用的样本数与均值平方消差。

## 本页定义

`ml/include/pcl/ml/impl/dt/decision_forest_evaluator.hpp`

- [`template <class FeatureType, class DataSet, class LabelType, class ExampleIndex, class NodeType> void pcl::DecisionForestEvaluator<FeatureType, DataSet, LabelType, ExampleIndex, NodeType>::evaluate(pcl::DecisionForest<NodeType>& forest, pcl::FeatureHandler<FeatureType, DataSet, ExampleIndex>& feature_handler, pcl::StatsEstimator<LabelType, NodeType, DataSet, ExampleIndex>& stats_estimator, DataSet& data_set, std::vector<ExampleIndex>& examples, std::vector<LabelType>& label_data)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/dt/decision_forest_evaluator.hpp#L71)，代表函数。

`ml/include/pcl/ml/impl/dt/decision_tree_trainer.hpp`

- [`template <class FeatureType, class DataSet, class LabelType, class ExampleIndex, class NodeType> void pcl::DecisionTreeTrainer<FeatureType, DataSet, LabelType, ExampleIndex, NodeType>::createThresholdsUniform(const std::size_t num_of_thresholds, std::vector<float>& values, std::vector<float>& thresholds)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/dt/decision_tree_trainer.hpp#L258)，代表函数。

`ml/include/pcl/ml/impl/ferns/fern_trainer.hpp`

- [`template <class FeatureType, class DataSet, class LabelType, class ExampleIndex, class NodeType> void pcl::FernTrainer<FeatureType, DataSet, LabelType, ExampleIndex, NodeType>::createThresholdsUniform(const std::size_t num_of_thresholds, std::vector<float>& values, std::vector<float>& thresholds)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/ferns/fern_trainer.hpp#L290)，代表函数。

`ml/include/pcl/ml/kmeans.h`

- [`float pcl::Kmeans::distance(const Point& x, const Point& y)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/kmeans.h#L129)，代表函数。

`ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h`

- [`inline void pcl::MultiChannel2DComparisonFeatureHandler::evaluateFeature(const MultiChannel2DComparisonFeature<PointXY32i>& feature, MultiChannel2DDataSet<DATA_TYPE, NUM_OF_CHANNELS>& data_set, std::vector<MultipleData2DExampleIndex>& examples, std::vector<float>& results, std::vector<unsigned char>& flags) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h#L116)，代表函数。
- [`inline void pcl::ScaledMultiChannel2DComparisonFeatureHandler::evaluateFeature(const MultiChannel2DComparisonFeature<PointXY32f>& feature, MultiChannel2DDataSet<DATA_TYPE, NUM_OF_CHANNELS>& data_set, std::vector<MultipleData2DExampleIndex>& examples, std::vector<float>& results, std::vector<unsigned char>& flags) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h#L265)，代表函数。

`ml/include/pcl/ml/regression_variance_stats_estimator.h`

- [`float pcl::RegressionVarianceStatsEstimator::computeInformationGain(DataSet& data_set, std::vector<ExampleIndex>& examples, std::vector<LabelDataType>& label_data, std::vector<float>& results, std::vector<unsigned char>& flags, const float threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/regression_variance_stats_estimator.h#L158)，代表函数。
- [`void pcl::RegressionVarianceStatsEstimator::computeBranchIndices(std::vector<float>& results, std::vector<unsigned char>& flags, const float threshold, std::vector<unsigned char>& branch_indices) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/regression_variance_stats_estimator.h#L226)，代表函数。
- [`void pcl::RegressionVarianceStatsEstimator::computeAndSetNodeStats(DataSet& data_set, std::vector<ExampleIndex>& examples, std::vector<LabelDataType>& label_data, NodeType& node) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/regression_variance_stats_estimator.h#L269)，代表函数。
