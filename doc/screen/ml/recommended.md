# 推荐优化

本组共 18 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 推荐理由 |
| --- | --- | --- | --- |
| [`DecisionForestEvaluator::evaluate`](analysis/learning.md#decisionforestevaluatorevaluate) | [`ml/include/pcl/ml/impl/dt/decision_forest_evaluator.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/dt/decision_forest_evaluator.hpp#L71) | 对森林输出的标签分量统一缩放 | 连续响应或标签可在当前模型固定后按块处理，保持普通精度、分支及归约次序。 |
| [`DecisionTreeTrainer::createThresholdsUniform`](analysis/learning.md#decisiontreetrainercreatethresholdsuniform) | [`ml/include/pcl/ml/impl/dt/decision_tree_trainer.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/dt/decision_tree_trainer.hpp#L258) | 批量归约响应边界并等间隔生成阈值 | 连续响应或标签可在当前模型固定后按块处理，保持普通精度、分支及归约次序。 |
| [`FernTrainer::createThresholdsUniform`](analysis/learning.md#ferntrainercreatethresholdsuniform) | [`ml/include/pcl/ml/impl/ferns/fern_trainer.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/ferns/fern_trainer.hpp#L290) | 批量归约响应边界并等间隔生成阈值 | 连续响应或标签可在当前模型固定后按块处理，保持普通精度、分支及归约次序。 |
| [`Kmeans::distance`](analysis/learning.md#kmeansdistance) | [`ml/include/pcl/ml/kmeans.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/kmeans.h#L129) | 跨特征维求平方距离或累加簇中心 | 向量内部连续，距离或中心各分量无需查树。 |
| [`MultiChannel2DComparisonFeatureHandler::evaluateFeature`](analysis/learning.md#multichannel2dcomparisonfeaturehandlerevaluatefeature) | [`ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h#L116) | 对多个样本并行提取两处通道并计算差值 | 本次特征偏移共享，结果与标志分别连续写出。 |
| [`ScaledMultiChannel2DComparisonFeatureHandler::evaluateFeature`](analysis/learning.md#scaledmultichannel2dcomparisonfeaturehandlerevaluatefeature) | [`ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h#L265) | 对多个样本并行提取两处通道并计算差值 | 本次特征偏移共享，结果与标志分别连续写出。 |
| [`RegressionVarianceStatsEstimator::computeAndSetNodeStats`](analysis/learning.md#regressionvariancestatsestimatorcomputeandsetnodestats) | [`ml/include/pcl/ml/regression_variance_stats_estimator.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/regression_variance_stats_estimator.h#L269) | 批量累计标签及平方和 | 连续响应或标签可在当前模型固定后按块处理，保持普通精度、分支及归约次序。 |
| [`DenseCrf::addPairwiseGaussian`](analysis/crf.md#densecrfaddpairwisegaussian) | [`ml/src/densecrf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/densecrf.cpp#L86) | 批量按轴缩放并交错写入特征 | 各点使用同一组尺度系数，三维或六维输出可以分段写。 |
| [`DenseCrf::addPairwiseBilateral`](analysis/crf.md#densecrfaddpairwisebilateral) | [`ml/src/densecrf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/densecrf.cpp#L104) | 批量按轴缩放并交错写入特征 | 各点使用同一组尺度系数，三维或六维输出可以分段写。 |
| [`DenseCrf::addPairwiseNormals`](analysis/crf.md#densecrfaddpairwisenormals) | [`ml/src/densecrf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/densecrf.cpp#L126) | 批量按轴缩放并交错写入特征 | 各点使用同一组尺度系数，三维或六维输出可以分段写。 |
| [`DenseCrf::mapInference`](analysis/crf.md#densecrfmapinference) | [`ml/src/densecrf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/densecrf.cpp#L190) | 推断后跨位置取最大概率标签 | 迭代完成后概率阵列固定，可同时更新分值和下标。 |
| [`DenseCrf::expAndNormalize`](analysis/crf.md#densecrfexpandnormalize) | [`ml/src/densecrf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/densecrf.cpp#L233) | 同一批位置按标签求最大值、归一并松弛更新 | 连续响应或标签可在当前模型固定后按块处理，保持普通精度、分支及归约次序。 |
| [`DenseCrf::runInference`](analysis/crf.md#densecrfruninference) | [`ml/src/densecrf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/densecrf.cpp#L265) | 成批生成下一轮的一元项初值 | 进入逐势更新前存在独立全数组取负。 |
| [`Kmeans::computeCentroids`](analysis/cluster.md#kmeanscomputecentroids) | [`ml/src/kmeans.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/kmeans.cpp#L89) | 跨特征维求平方距离或累加簇中心 | 向量内部连续，距离或中心各分量无需查树。 |
| [`PairwisePotential::PairwisePotential`](analysis/crf.md#pairwisepotentialpairwisepotential) | [`ml/src/pairwise_potential.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/pairwise_potential.cpp#L42) | 按点批量求归一倒数或累加加权消息 | 格点计算结束后缩放项和输出彼此独立。 |
| [`PairwisePotential::compute`](analysis/crf.md#pairwisepotentialcompute) | [`ml/src/pairwise_potential.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/pairwise_potential.cpp#L113) | 按点批量求归一倒数或累加加权消息 | 格点计算结束后缩放项和输出彼此独立。 |
| [`Permutohedral::compute`](analysis/crf.md#permutohedralcompute) | [`ml/src/permutohedral.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/permutohedral.cpp#L258) | 跨格点并行模糊及按权重切片 | 模糊阶段新旧缓冲分开，按维完成后才交换。 |
| [`SVMTrain::doCrossValidation`](analysis/validation.md#svmtraindocrossvalidation) | [`ml/src/svm_wrapper.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/svm_wrapper.cpp#L69) | 交叉验证后归约误差及相关性统计 | LIBSVM 返回连续预测数组后，分类相等计数和回归误差及五项统计均由 PCL 完成。 |

## 定义归属

### `DecisionForestEvaluator::evaluate`

`ml/include/pcl/ml/impl/dt/decision_forest_evaluator.hpp`

- 代表函数　[`template <class FeatureType, class DataSet, class LabelType, class ExampleIndex, class NodeType> void pcl::DecisionForestEvaluator<FeatureType, DataSet, LabelType, ExampleIndex, NodeType>::evaluate(pcl::DecisionForest<NodeType>& forest, pcl::FeatureHandler<FeatureType, DataSet, ExampleIndex>& feature_handler, pcl::StatsEstimator<LabelType, NodeType, DataSet, ExampleIndex>& stats_estimator, DataSet& data_set, std::vector<ExampleIndex>& examples, std::vector<LabelType>& label_data)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/dt/decision_forest_evaluator.hpp#L71)

### `DecisionTreeTrainer::createThresholdsUniform`

`ml/include/pcl/ml/impl/dt/decision_tree_trainer.hpp`

- 代表函数　[`template <class FeatureType, class DataSet, class LabelType, class ExampleIndex, class NodeType> void pcl::DecisionTreeTrainer<FeatureType, DataSet, LabelType, ExampleIndex, NodeType>::createThresholdsUniform(const std::size_t num_of_thresholds, std::vector<float>& values, std::vector<float>& thresholds)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/dt/decision_tree_trainer.hpp#L258)

### `FernTrainer::createThresholdsUniform`

`ml/include/pcl/ml/impl/ferns/fern_trainer.hpp`

- 代表函数　[`template <class FeatureType, class DataSet, class LabelType, class ExampleIndex, class NodeType> void pcl::FernTrainer<FeatureType, DataSet, LabelType, ExampleIndex, NodeType>::createThresholdsUniform(const std::size_t num_of_thresholds, std::vector<float>& values, std::vector<float>& thresholds)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/ferns/fern_trainer.hpp#L290)

### `Kmeans::distance`

`ml/include/pcl/ml/kmeans.h`

- 代表函数　[`float pcl::Kmeans::distance(const Point& x, const Point& y)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/kmeans.h#L129)

### `MultiChannel2DComparisonFeatureHandler::evaluateFeature`

`ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h`

- 代表函数　[`inline void pcl::MultiChannel2DComparisonFeatureHandler::evaluateFeature(const MultiChannel2DComparisonFeature<PointXY32i>& feature, MultiChannel2DDataSet<DATA_TYPE, NUM_OF_CHANNELS>& data_set, std::vector<MultipleData2DExampleIndex>& examples, std::vector<float>& results, std::vector<unsigned char>& flags) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h#L116)

### `ScaledMultiChannel2DComparisonFeatureHandler::evaluateFeature`

`ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h`

- 代表函数　[`inline void pcl::ScaledMultiChannel2DComparisonFeatureHandler::evaluateFeature(const MultiChannel2DComparisonFeature<PointXY32f>& feature, MultiChannel2DDataSet<DATA_TYPE, NUM_OF_CHANNELS>& data_set, std::vector<MultipleData2DExampleIndex>& examples, std::vector<float>& results, std::vector<unsigned char>& flags) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h#L265)

### `RegressionVarianceStatsEstimator::computeAndSetNodeStats`

`ml/include/pcl/ml/regression_variance_stats_estimator.h`

- 代表函数　[`void pcl::RegressionVarianceStatsEstimator::computeAndSetNodeStats(DataSet& data_set, std::vector<ExampleIndex>& examples, std::vector<LabelDataType>& label_data, NodeType& node) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/regression_variance_stats_estimator.h#L269)

### `DenseCrf::addPairwiseGaussian`

`ml/src/densecrf.cpp`

- 代表函数　[`void pcl::DenseCrf::addPairwiseGaussian(float sx, float sy, float sz, float w)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/densecrf.cpp#L86)

### `DenseCrf::addPairwiseBilateral`

`ml/src/densecrf.cpp`

- 代表函数　[`void pcl::DenseCrf::addPairwiseBilateral( float sx, float sy, float sz, float sr, float sg, float sb, float w)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/densecrf.cpp#L104)

### `DenseCrf::addPairwiseNormals`

`ml/src/densecrf.cpp`

- 代表函数　[`void pcl::DenseCrf::addPairwiseNormals( std::vector<Eigen::Vector3i, Eigen::aligned_allocator<Eigen::Vector3i>>& coord, std::vector<Eigen::Vector3f, Eigen::aligned_allocator<Eigen::Vector3f>>& normals, float sx, float sy, float sz, float snx, float sny, float snz, float w)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/densecrf.cpp#L126)

### `DenseCrf::mapInference`

`ml/src/densecrf.cpp`

- 代表函数　[`void pcl::DenseCrf::mapInference(int n_iterations, std::vector<int>& result, float relax)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/densecrf.cpp#L190)

### `DenseCrf::expAndNormalize`

`ml/src/densecrf.cpp`

- 代表函数　[`void pcl::DenseCrf::expAndNormalize(std::vector<float>& out, const std::vector<float>& in, float scale, float relax) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/densecrf.cpp#L233)

### `DenseCrf::runInference`

`ml/src/densecrf.cpp`

- 代表函数　[`void pcl::DenseCrf::runInference(float relax)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/densecrf.cpp#L265)

### `Kmeans::computeCentroids`

`ml/src/kmeans.cpp`

- 代表函数　[`void pcl::Kmeans::computeCentroids()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/kmeans.cpp#L89)

### `PairwisePotential::PairwisePotential`

`ml/src/pairwise_potential.cpp`

- 代表函数　[`pcl::PairwisePotential::PairwisePotential(const std::vector<float>& feature, const int feature_dimension, const int N, const float w)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/pairwise_potential.cpp#L42)

### `PairwisePotential::compute`

`ml/src/pairwise_potential.cpp`

- 代表函数　[`void pcl::PairwisePotential::compute(std::vector<float>& out, const std::vector<float>& in, std::vector<float>& tmp, int value_size) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/pairwise_potential.cpp#L113)

### `Permutohedral::compute`

`ml/src/permutohedral.cpp`

- 代表函数　[`void pcl::Permutohedral::compute(std::vector<float>& out, const std::vector<float>& in, int value_size, int in_offset, int out_offset, int in_size, int out_size) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/permutohedral.cpp#L258)

### `SVMTrain::doCrossValidation`

`ml/src/svm_wrapper.cpp`

- 代表函数　[`void pcl::SVMTrain::doCrossValidation()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/svm_wrapper.cpp#L69)
