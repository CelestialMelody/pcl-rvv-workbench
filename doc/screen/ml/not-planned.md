# 不做优化

本组共 223 个函数定义

[模块总览](report.md) · [逐文件覆盖](coverage.md)

## ml/include/pcl/ml/branch_estimator.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `virtual pcl::BranchEstimator::~BranchEstimator() = default` | [`ml/include/pcl/ml/branch_estimator.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/branch_estimator.h#L50) | — | 显式默认定义，未提供自有计算体。 |
| `inline pcl::BinaryTreeThresholdBasedBranchEstimator::BinaryTreeThresholdBasedBranchEstimator() = default` | [`ml/include/pcl/ml/branch_estimator.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/branch_estimator.h#L75) | — | 显式默认定义，未提供自有计算体。 |
| `inline pcl::BinaryTreeThresholdBasedBranchEstimator::~BinaryTreeThresholdBasedBranchEstimator() override = default` | [`ml/include/pcl/ml/branch_estimator.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/branch_estimator.h#L77) | — | 显式默认定义，未提供自有计算体。 |
| `inline std::size_t pcl::BinaryTreeThresholdBasedBranchEstimator::getNumOfBranches() const override` | [`ml/include/pcl/ml/branch_estimator.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/branch_estimator.h#L80) | — | 仅返回 `2` 的当前值。 |
| `inline void pcl::BinaryTreeThresholdBasedBranchEstimator::computeBranchIndex(const float result, const unsigned char flag, const float threshold, unsigned char& branch_index) const override` | [`ml/include/pcl/ml/branch_estimator.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/branch_estimator.h#L93) | — | 本层调用 `ignore`，没有独立的批量读写。 |
| `inline pcl::TernaryTreeMissingDataBranchEstimator::TernaryTreeMissingDataBranchEstimator() = default` | [`ml/include/pcl/ml/branch_estimator.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/branch_estimator.h#L109) | — | 显式默认定义，未提供自有计算体。 |
| `inline pcl::TernaryTreeMissingDataBranchEstimator::~TernaryTreeMissingDataBranchEstimator() override = default` | [`ml/include/pcl/ml/branch_estimator.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/branch_estimator.h#L111) | — | 显式默认定义，未提供自有计算体。 |
| `inline std::size_t pcl::TernaryTreeMissingDataBranchEstimator::getNumOfBranches() const override` | [`ml/include/pcl/ml/branch_estimator.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/branch_estimator.h#L114) | — | 仅返回 `3` 的当前值。 |
| `inline void pcl::TernaryTreeMissingDataBranchEstimator::computeBranchIndex(const float result, const unsigned char flag, const float threshold, unsigned char& branch_index) const override` | [`ml/include/pcl/ml/branch_estimator.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/branch_estimator.h#L127) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## ml/include/pcl/ml/dt/decision_forest.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::DecisionForest::DecisionForest() = default` | [`ml/include/pcl/ml/dt/decision_forest.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_forest.h#L54) | — | 显式默认定义，未提供自有计算体。 |
| `virtual pcl::DecisionForest::~DecisionForest() = default` | [`ml/include/pcl/ml/dt/decision_forest.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_forest.h#L57) | — | 显式默认定义，未提供自有计算体。 |
| `void pcl::DecisionForest::serialize(::std::ostream& stream) const` | [`ml/include/pcl/ml/dt/decision_forest.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_forest.h#L63) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `void pcl::DecisionForest::deserialize(::std::istream& stream)` | [`ml/include/pcl/ml/dt/decision_forest.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_forest.h#L87) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |

## ml/include/pcl/ml/dt/decision_forest_trainer.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline void pcl::DecisionForestTrainer::setNumberOfTreesToTrain(const std::size_t num_of_trees)` | [`ml/include/pcl/ml/dt/decision_forest_trainer.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_forest_trainer.h#L70) | — | 仅更新 `num_of_trees_to_train_`，无逐项遍历。 |
| `inline void pcl::DecisionForestTrainer::setFeatureHandler( pcl::FeatureHandler<FeatureType, DataSet, ExampleIndex>& feature_handler)` | [`ml/include/pcl/ml/dt/decision_forest_trainer.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_forest_trainer.h#L80) | — | 本层调用 `setFeatureHandler`，没有独立的批量读写。 |
| `inline void pcl::DecisionForestTrainer::setStatsEstimator( pcl::StatsEstimator<LabelType, NodeType, DataSet, ExampleIndex>& stats_estimator)` | [`ml/include/pcl/ml/dt/decision_forest_trainer.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_forest_trainer.h#L91) | — | 本层调用 `setStatsEstimator`，没有独立的批量读写。 |
| `inline void pcl::DecisionForestTrainer::setMaxTreeDepth(const std::size_t max_tree_depth)` | [`ml/include/pcl/ml/dt/decision_forest_trainer.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_forest_trainer.h#L102) | — | 本层调用 `setMaxTreeDepth`，没有独立的批量读写。 |
| `inline void pcl::DecisionForestTrainer::setNumOfFeatures(const std::size_t num_of_features)` | [`ml/include/pcl/ml/dt/decision_forest_trainer.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_forest_trainer.h#L112) | — | 本层调用 `setNumOfFeatures`，没有独立的批量读写。 |
| `inline void pcl::DecisionForestTrainer::setNumOfThresholds(const std::size_t num_of_threshold)` | [`ml/include/pcl/ml/dt/decision_forest_trainer.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_forest_trainer.h#L123) | — | 本层调用 `setNumOfThresholds`，没有独立的批量读写。 |
| `inline void pcl::DecisionForestTrainer::setTrainingDataSet(DataSet& data_set)` | [`ml/include/pcl/ml/dt/decision_forest_trainer.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_forest_trainer.h#L133) | — | 本层调用 `setTrainingDataSet`，没有独立的批量读写。 |
| `inline void pcl::DecisionForestTrainer::setExamples(std::vector<ExampleIndex>& examples)` | [`ml/include/pcl/ml/dt/decision_forest_trainer.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_forest_trainer.h#L143) | — | 本层调用 `setExamples`，没有独立的批量读写。 |
| `inline void pcl::DecisionForestTrainer::setLabelData(std::vector<LabelType>& label_data)` | [`ml/include/pcl/ml/dt/decision_forest_trainer.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_forest_trainer.h#L153) | — | 本层调用 `setLabelData`，没有独立的批量读写。 |
| `inline void pcl::DecisionForestTrainer::setMinExamplesForSplit(std::size_t n)` | [`ml/include/pcl/ml/dt/decision_forest_trainer.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_forest_trainer.h#L163) | — | 本层调用 `setMinExamplesForSplit`，没有独立的批量读写。 |
| `void pcl::DecisionForestTrainer::setThresholds(std::vector<float>& thres)` | [`ml/include/pcl/ml/dt/decision_forest_trainer.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_forest_trainer.h#L173) | — | 本层调用 `setThresholds`，没有独立的批量读写。 |
| `void pcl::DecisionForestTrainer::setDecisionTreeDataProvider( typename pcl::DecisionTreeTrainerDataProvider<FeatureType, DataSet, LabelType, ExampleIndex, NodeType>::Ptr& dtdp)` | [`ml/include/pcl/ml/dt/decision_forest_trainer.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_forest_trainer.h#L184) | — | 本层调用 `setDecisionTreeDataProvider`，没有独立的批量读写。 |
| `void pcl::DecisionForestTrainer::setRandomFeaturesAtSplitNode(bool b)` | [`ml/include/pcl/ml/dt/decision_forest_trainer.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_forest_trainer.h#L199) | — | 本层调用 `setRandomFeaturesAtSplitNode`，没有独立的批量读写。 |

## ml/include/pcl/ml/dt/decision_tree.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::DecisionTree::DecisionTree()` | [`ml/include/pcl/ml/dt/decision_tree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_tree.h#L52) | — | 函数体为空，仅保留接口或初始化列表。 |
| `virtual pcl::DecisionTree::~DecisionTree() = default` | [`ml/include/pcl/ml/dt/decision_tree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_tree.h#L55) | — | 显式默认定义，未提供自有计算体。 |
| `void pcl::DecisionTree::setRoot(const NodeType& root)` | [`ml/include/pcl/ml/dt/decision_tree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_tree.h#L61) | — | 仅更新 `root_`，无逐项遍历。 |
| `NodeType& pcl::DecisionTree::getRoot()` | [`ml/include/pcl/ml/dt/decision_tree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_tree.h#L68) | — | 仅返回 `root_` 的当前值。 |
| `void pcl::DecisionTree::serialize(::std::ostream& stream) const` | [`ml/include/pcl/ml/dt/decision_tree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_tree.h#L78) | — | 本层调用 `serialize`，没有独立的批量读写。 |
| `void pcl::DecisionTree::deserialize(::std::istream& stream)` | [`ml/include/pcl/ml/dt/decision_tree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_tree.h#L88) | — | 本层调用 `deserialize`，没有独立的批量读写。 |

## ml/include/pcl/ml/dt/decision_tree_data_provider.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::DecisionTreeTrainerDataProvider::DecisionTreeTrainerDataProvider() = default` | [`ml/include/pcl/ml/dt/decision_tree_data_provider.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_tree_data_provider.h#L70) | — | 显式默认定义，未提供自有计算体。 |
| `virtual pcl::DecisionTreeTrainerDataProvider::~DecisionTreeTrainerDataProvider() = default` | [`ml/include/pcl/ml/dt/decision_tree_data_provider.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_tree_data_provider.h#L73) | — | 显式默认定义，未提供自有计算体。 |

## ml/include/pcl/ml/dt/decision_tree_trainer.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline void pcl::DecisionTreeTrainer::setFeatureHandler( pcl::FeatureHandler<FeatureType, DataSet, ExampleIndex>& feature_handler)` | [`ml/include/pcl/ml/dt/decision_tree_trainer.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_tree_trainer.h#L69) | — | 仅更新 `feature_handler_`，无逐项遍历。 |
| `inline void pcl::DecisionTreeTrainer::setStatsEstimator( pcl::StatsEstimator<LabelType, NodeType, DataSet, ExampleIndex>& stats_estimator)` | [`ml/include/pcl/ml/dt/decision_tree_trainer.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_tree_trainer.h#L80) | — | 仅更新 `stats_estimator_`，无逐项遍历。 |
| `inline void pcl::DecisionTreeTrainer::setMaxTreeDepth(const std::size_t max_tree_depth)` | [`ml/include/pcl/ml/dt/decision_tree_trainer.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_tree_trainer.h#L91) | — | 仅更新 `max_tree_depth_`，无逐项遍历。 |
| `inline void pcl::DecisionTreeTrainer::setNumOfFeatures(const std::size_t num_of_features)` | [`ml/include/pcl/ml/dt/decision_tree_trainer.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_tree_trainer.h#L101) | — | 仅更新 `num_of_features_`，无逐项遍历。 |
| `inline void pcl::DecisionTreeTrainer::setNumOfThresholds(const std::size_t num_of_threshold)` | [`ml/include/pcl/ml/dt/decision_tree_trainer.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_tree_trainer.h#L112) | — | 仅更新 `num_of_thresholds_`，无逐项遍历。 |
| `inline void pcl::DecisionTreeTrainer::setTrainingDataSet(DataSet& data_set)` | [`ml/include/pcl/ml/dt/decision_tree_trainer.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_tree_trainer.h#L122) | — | 仅更新 `data_set_`，无逐项遍历。 |
| `inline void pcl::DecisionTreeTrainer::setExamples(std::vector<ExampleIndex>& examples)` | [`ml/include/pcl/ml/dt/decision_tree_trainer.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_tree_trainer.h#L132) | — | 仅更新 `examples_`，无逐项遍历。 |
| `inline void pcl::DecisionTreeTrainer::setLabelData(std::vector<LabelType>& label_data)` | [`ml/include/pcl/ml/dt/decision_tree_trainer.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_tree_trainer.h#L142) | — | 仅更新 `label_data_`，无逐项遍历。 |
| `inline void pcl::DecisionTreeTrainer::setMinExamplesForSplit(std::size_t n)` | [`ml/include/pcl/ml/dt/decision_tree_trainer.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_tree_trainer.h#L152) | — | 仅更新 `min_examples_for_split_`，无逐项遍历。 |
| `void pcl::DecisionTreeTrainer::setThresholds(std::vector<float>& thres)` | [`ml/include/pcl/ml/dt/decision_tree_trainer.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_tree_trainer.h#L162) | — | 仅更新 `thresholds_`，无逐项遍历。 |
| `void pcl::DecisionTreeTrainer::setDecisionTreeDataProvider( typename pcl::DecisionTreeTrainerDataProvider<FeatureType, DataSet, LabelType, ExampleIndex, NodeType>::Ptr& dtdp)` | [`ml/include/pcl/ml/dt/decision_tree_trainer.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_tree_trainer.h#L173) | — | 仅更新 `decision_tree_trainer_data_provider_`，无逐项遍历。 |
| `void pcl::DecisionTreeTrainer::setRandomFeaturesAtSplitNode(bool b)` | [`ml/include/pcl/ml/dt/decision_tree_trainer.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/dt/decision_tree_trainer.h#L188) | — | 仅更新 `random_features_at_split_node_`，无逐项遍历。 |

## ml/include/pcl/ml/feature_handler.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `virtual pcl::FeatureHandler::~FeatureHandler() = default` | [`ml/include/pcl/ml/feature_handler.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/feature_handler.h#L52) | — | 显式默认定义，未提供自有计算体。 |

## ml/include/pcl/ml/ferns/fern.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::Fern::Fern()` | [`ml/include/pcl/ml/ferns/fern.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/ferns/fern.h#L52) | — | 函数体为空，仅保留接口或初始化列表。 |
| `void pcl::Fern::initialize(const std::size_t num_of_decisions)` | [`ml/include/pcl/ml/ferns/fern.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/ferns/fern.h#L58) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `inline std::size_t pcl::Fern::getNumOfNodes()` | [`ml/include/pcl/ml/ferns/fern.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/ferns/fern.h#L68) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline std::size_t pcl::Fern::getNumOfFeatures()` | [`ml/include/pcl/ml/ferns/fern.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/ferns/fern.h#L75) | — | 仅返回 `num_of_decisions_` 的当前值。 |
| `void pcl::Fern::serialize(::std::ostream& stream) const` | [`ml/include/pcl/ml/ferns/fern.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/ferns/fern.h#L85) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `void pcl::Fern::deserialize(::std::istream& stream)` | [`ml/include/pcl/ml/ferns/fern.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/ferns/fern.h#L110) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `inline NodeType& pcl::Fern::operator[](const std::size_t node_index)` | [`ml/include/pcl/ml/ferns/fern.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/ferns/fern.h#L136) | — | 一次处理一组操作数，批次及访问次序由外层决定。 |
| `inline const NodeType& pcl::Fern::operator[](const std::size_t node_index) const` | [`ml/include/pcl/ml/ferns/fern.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/ferns/fern.h#L146) | — | 一次处理一组操作数，批次及访问次序由外层决定。 |
| `inline FeatureType& pcl::Fern::accessFeature(const std::size_t feature_index)` | [`ml/include/pcl/ml/ferns/fern.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/ferns/fern.h#L156) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `inline const FeatureType& pcl::Fern::accessFeature(const std::size_t feature_index) const` | [`ml/include/pcl/ml/ferns/fern.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/ferns/fern.h#L166) | — | 仅管理单个对象的局部状态。 |
| `inline float& pcl::Fern::accessThreshold(const std::size_t threshold_index)` | [`ml/include/pcl/ml/ferns/fern.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/ferns/fern.h#L176) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `inline const float& pcl::Fern::accessThreshold(const std::size_t threshold_index) const` | [`ml/include/pcl/ml/ferns/fern.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/ferns/fern.h#L186) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## ml/include/pcl/ml/ferns/fern_trainer.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline void pcl::FernTrainer::setFeatureHandler( pcl::FeatureHandler<FeatureType, DataSet, ExampleIndex>& feature_handler)` | [`ml/include/pcl/ml/ferns/fern_trainer.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/ferns/fern_trainer.h#L65) | — | 仅更新 `feature_handler_`，无逐项遍历。 |
| `inline void pcl::FernTrainer::setStatsEstimator( pcl::StatsEstimator<LabelType, NodeType, DataSet, ExampleIndex>& stats_estimator)` | [`ml/include/pcl/ml/ferns/fern_trainer.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/ferns/fern_trainer.h#L76) | — | 仅更新 `stats_estimator_`，无逐项遍历。 |
| `inline void pcl::FernTrainer::setFernDepth(const std::size_t fern_depth)` | [`ml/include/pcl/ml/ferns/fern_trainer.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/ferns/fern_trainer.h#L87) | — | 仅更新 `fern_depth_`，无逐项遍历。 |
| `inline void pcl::FernTrainer::setNumOfFeatures(const std::size_t num_of_features)` | [`ml/include/pcl/ml/ferns/fern_trainer.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/ferns/fern_trainer.h#L97) | — | 仅更新 `num_of_features_`，无逐项遍历。 |
| `inline void pcl::FernTrainer::setNumOfThresholds(const std::size_t num_of_threshold)` | [`ml/include/pcl/ml/ferns/fern_trainer.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/ferns/fern_trainer.h#L108) | — | 仅更新 `num_of_thresholds_`，无逐项遍历。 |
| `inline void pcl::FernTrainer::setTrainingDataSet(DataSet& data_set)` | [`ml/include/pcl/ml/ferns/fern_trainer.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/ferns/fern_trainer.h#L118) | — | 仅更新 `data_set_`，无逐项遍历。 |
| `inline void pcl::FernTrainer::setExamples(std::vector<ExampleIndex>& examples)` | [`ml/include/pcl/ml/ferns/fern_trainer.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/ferns/fern_trainer.h#L128) | — | 仅更新 `examples_`，无逐项遍历。 |
| `inline void pcl::FernTrainer::setLabelData(std::vector<LabelType>& label_data)` | [`ml/include/pcl/ml/ferns/fern_trainer.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/ferns/fern_trainer.h#L138) | — | 仅更新 `label_data_`，无逐项遍历。 |

## ml/include/pcl/ml/impl/dt/decision_forest_evaluator.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <class FeatureType, class DataSet, class LabelType, class ExampleIndex, class NodeType> pcl::DecisionForestEvaluator<FeatureType, DataSet, LabelType, ExampleIndex, NodeType>::DecisionForestEvaluator()` | [`ml/include/pcl/ml/impl/dt/decision_forest_evaluator.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/dt/decision_forest_evaluator.hpp#L53) | — | 函数体为空，仅保留接口或初始化列表。 |
| `template <class FeatureType, class DataSet, class LabelType, class ExampleIndex, class NodeType> pcl::DecisionForestEvaluator<FeatureType, DataSet, LabelType, ExampleIndex, NodeType>::~DecisionForestEvaluator() = default` | [`ml/include/pcl/ml/impl/dt/decision_forest_evaluator.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/dt/decision_forest_evaluator.hpp#L63) | — | 显式默认定义，未提供自有计算体。 |
| `template <class FeatureType, class DataSet, class LabelType, class ExampleIndex, class NodeType> void pcl::DecisionForestEvaluator<FeatureType, DataSet, LabelType, ExampleIndex, NodeType>::evaluate(pcl::DecisionForest<NodeType>& forest, pcl::FeatureHandler<FeatureType, DataSet, ExampleIndex>& feature_handler, pcl::StatsEstimator<LabelType, NodeType, DataSet, ExampleIndex>& stats_estimator, DataSet& data_set, ExampleIndex example, std::vector<NodeType>& leaves)` | [`ml/include/pcl/ml/impl/dt/decision_forest_evaluator.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/dt/decision_forest_evaluator.hpp#L104) | — | 按 `forest_index < forest.size()` 调用 `evaluate`，暂未识别出可省去的独立数值操作或数据重排。 |

## ml/include/pcl/ml/impl/dt/decision_forest_trainer.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <class FeatureType, class DataSet, class LabelType, class ExampleIndex, class NodeType> pcl::DecisionForestTrainer<FeatureType, DataSet, LabelType, ExampleIndex, NodeType>::DecisionForestTrainer()` | [`ml/include/pcl/ml/impl/dt/decision_forest_trainer.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/dt/decision_forest_trainer.hpp#L47) | — | 函数体为空，仅保留接口或初始化列表。 |
| `template <class FeatureType, class DataSet, class LabelType, class ExampleIndex, class NodeType> pcl::DecisionForestTrainer<FeatureType, DataSet, LabelType, ExampleIndex, NodeType>::~DecisionForestTrainer() = default` | [`ml/include/pcl/ml/impl/dt/decision_forest_trainer.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/dt/decision_forest_trainer.hpp#L57) | — | 显式默认定义，未提供自有计算体。 |
| `template <class FeatureType, class DataSet, class LabelType, class ExampleIndex, class NodeType> void pcl::DecisionForestTrainer<FeatureType, DataSet, LabelType, ExampleIndex, NodeType>::train( pcl::DecisionForest<NodeType>& forest)` | [`ml/include/pcl/ml/impl/dt/decision_forest_trainer.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/dt/decision_forest_trainer.hpp#L65) | — | 按 `tree_index < num_of_trees_to_train_` 调用 `train`，暂未识别出可省去的独立数值操作或数据重排。 |

## ml/include/pcl/ml/impl/dt/decision_tree_evaluator.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <class FeatureType, class DataSet, class LabelType, class ExampleIndex, class NodeType> pcl::DecisionTreeEvaluator<FeatureType, DataSet, LabelType, ExampleIndex, NodeType>::DecisionTreeEvaluator() = default` | [`ml/include/pcl/ml/impl/dt/decision_tree_evaluator.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/dt/decision_tree_evaluator.hpp#L54) | — | 显式默认定义，未提供自有计算体。 |
| `template <class FeatureType, class DataSet, class LabelType, class ExampleIndex, class NodeType> pcl::DecisionTreeEvaluator<FeatureType, DataSet, LabelType, ExampleIndex, NodeType>::~DecisionTreeEvaluator() = default` | [`ml/include/pcl/ml/impl/dt/decision_tree_evaluator.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/dt/decision_tree_evaluator.hpp#L62) | — | 显式默认定义，未提供自有计算体。 |
| `template <class FeatureType, class DataSet, class LabelType, class ExampleIndex, class NodeType> void pcl::DecisionTreeEvaluator<FeatureType, DataSet, LabelType, ExampleIndex, NodeType>::evaluate(pcl::DecisionTree<NodeType>& tree, pcl::FeatureHandler<FeatureType, DataSet, ExampleIndex>& feature_handler, pcl::StatsEstimator<LabelType, NodeType, DataSet, ExampleIndex>& stats_estimator, DataSet& data_set, std::vector<ExampleIndex>& examples, std::vector<LabelType>& label_data)` | [`ml/include/pcl/ml/impl/dt/decision_tree_evaluator.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/dt/decision_tree_evaluator.hpp#L70) | — | 循环围绕 `evaluateFeature` 的逐项结果组织，未识别出可单独合批的后处理。 |
| `template <class FeatureType, class DataSet, class LabelType, class ExampleIndex, class NodeType> void pcl::DecisionTreeEvaluator<FeatureType, DataSet, LabelType, ExampleIndex, NodeType>::evaluateAndAdd( pcl::DecisionTree<NodeType>& tree, pcl::FeatureHandler<FeatureType, DataSet, ExampleIndex>& feature_handler, pcl::StatsEstimator<LabelType, NodeType, DataSet, ExampleIndex>& stats_estimator, DataSet& data_set, std::vector<ExampleIndex>& examples, std::vector<LabelType>& label_data)` | [`ml/include/pcl/ml/impl/dt/decision_tree_evaluator.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/dt/decision_tree_evaluator.hpp#L107) | — | 循环围绕 `evaluateFeature` 的逐项结果组织，未识别出可单独合批的后处理。 |
| `template <class FeatureType, class DataSet, class LabelType, class ExampleIndex, class NodeType> void pcl::DecisionTreeEvaluator<FeatureType, DataSet, LabelType, ExampleIndex, NodeType>::evaluate(pcl::DecisionTree<NodeType>& tree, pcl::FeatureHandler<FeatureType, DataSet, ExampleIndex>& feature_handler, pcl::StatsEstimator<LabelType, NodeType, DataSet, ExampleIndex>& stats_estimator, DataSet& data_set, ExampleIndex example, NodeType& leave)` | [`ml/include/pcl/ml/impl/dt/decision_tree_evaluator.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/dt/decision_tree_evaluator.hpp#L144) | — | 循环围绕 `evaluateFeature` 的逐项结果组织，未识别出可单独合批的后处理。 |
| `template <class FeatureType, class DataSet, class LabelType, class ExampleIndex, class NodeType> void pcl::DecisionTreeEvaluator<FeatureType, DataSet, LabelType, ExampleIndex, NodeType>::getNodes(pcl::DecisionTree<NodeType>& tree, pcl::FeatureHandler<FeatureType, DataSet, ExampleIndex>& feature_handler, pcl::StatsEstimator<LabelType, NodeType, DataSet, ExampleIndex>& stats_estimator, DataSet& data_set, std::vector<ExampleIndex>& examples, std::vector<NodeType*>& nodes)` | [`ml/include/pcl/ml/impl/dt/decision_tree_evaluator.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/dt/decision_tree_evaluator.hpp#L177) | — | 循环围绕 `evaluateFeature` 的逐项结果组织，未识别出可单独合批的后处理。 |

## ml/include/pcl/ml/impl/dt/decision_tree_trainer.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <class FeatureType, class DataSet, class LabelType, class ExampleIndex, class NodeType> pcl::DecisionTreeTrainer<FeatureType, DataSet, LabelType, ExampleIndex, NodeType>::DecisionTreeTrainer() = default` | [`ml/include/pcl/ml/impl/dt/decision_tree_trainer.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/dt/decision_tree_trainer.hpp#L47) | — | 显式默认定义，未提供自有计算体。 |
| `template <class FeatureType, class DataSet, class LabelType, class ExampleIndex, class NodeType> pcl::DecisionTreeTrainer<FeatureType, DataSet, LabelType, ExampleIndex, NodeType>::~DecisionTreeTrainer() = default` | [`ml/include/pcl/ml/impl/dt/decision_tree_trainer.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/dt/decision_tree_trainer.hpp#L55) | — | 显式默认定义，未提供自有计算体。 |
| `template <class FeatureType, class DataSet, class LabelType, class ExampleIndex, class NodeType> void pcl::DecisionTreeTrainer<FeatureType, DataSet, LabelType, ExampleIndex, NodeType>::train( pcl::DecisionTree<NodeType>& tree)` | [`ml/include/pcl/ml/impl/dt/decision_tree_trainer.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/dt/decision_tree_trainer.hpp#L63) | — | 按流或文件接口处理单次输入输出，顺序由格式约定决定。 |
| `template <class FeatureType, class DataSet, class LabelType, class ExampleIndex, class NodeType> void pcl::DecisionTreeTrainer<FeatureType, DataSet, LabelType, ExampleIndex, NodeType>::trainDecisionTreeNode(std::vector<FeatureType>& features, std::vector<ExampleIndex>& examples, std::vector<LabelType>& label_data, const std::size_t max_depth, NodeType& node)` | [`ml/include/pcl/ml/impl/dt/decision_tree_trainer.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/dt/decision_tree_trainer.hpp#L99) | — | 逐项维护邻接或分组状态，下一次访问随已有结果变化。 |

## ml/include/pcl/ml/impl/ferns/fern_evaluator.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <class FeatureType, class DataSet, class LabelType, class ExampleIndex, class NodeType> pcl::FernEvaluator<FeatureType, DataSet, LabelType, ExampleIndex, NodeType>::FernEvaluator()` | [`ml/include/pcl/ml/impl/ferns/fern_evaluator.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/ferns/fern_evaluator.hpp#L54) | — | 函数体为空，仅保留接口或初始化列表。 |
| `template <class FeatureType, class DataSet, class LabelType, class ExampleIndex, class NodeType> void pcl::FernEvaluator<FeatureType, DataSet, LabelType, ExampleIndex, NodeType>::evaluate( pcl::Fern<FeatureType, NodeType>& fern, pcl::FeatureHandler<FeatureType, DataSet, ExampleIndex>& feature_handler, pcl::StatsEstimator<LabelType, NodeType, DataSet, ExampleIndex>& stats_estimator, DataSet& data_set, std::vector<ExampleIndex>& examples, std::vector<LabelType>& label_data)` | [`ml/include/pcl/ml/impl/ferns/fern_evaluator.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/ferns/fern_evaluator.hpp#L62) | — | 循环围绕 `evaluateFeature` 的逐项结果组织，未识别出可单独合批的后处理。 |
| `template <class FeatureType, class DataSet, class LabelType, class ExampleIndex, class NodeType> void pcl::FernEvaluator<FeatureType, DataSet, LabelType, ExampleIndex, NodeType>::evaluateAndAdd( pcl::Fern<FeatureType, NodeType>& fern, pcl::FeatureHandler<FeatureType, DataSet, ExampleIndex>& feature_handler, pcl::StatsEstimator<LabelType, NodeType, DataSet, ExampleIndex>& stats_estimator, DataSet& data_set, std::vector<ExampleIndex>& examples, std::vector<LabelType>& label_data)` | [`ml/include/pcl/ml/impl/ferns/fern_evaluator.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/ferns/fern_evaluator.hpp#L116) | — | 循环围绕 `evaluateFeature` 的逐项结果组织，未识别出可单独合批的后处理。 |
| `template <class FeatureType, class DataSet, class LabelType, class ExampleIndex, class NodeType> void pcl::FernEvaluator<FeatureType, DataSet, LabelType, ExampleIndex, NodeType>::getNodes( pcl::Fern<FeatureType, NodeType>& fern, pcl::FeatureHandler<FeatureType, DataSet, ExampleIndex>& feature_handler, pcl::StatsEstimator<LabelType, NodeType, DataSet, ExampleIndex>& stats_estimator, DataSet& data_set, std::vector<ExampleIndex>& examples, std::vector<NodeType*>& nodes)` | [`ml/include/pcl/ml/impl/ferns/fern_evaluator.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/ferns/fern_evaluator.hpp#L168) | — | 循环围绕 `evaluateFeature` 的逐项结果组织，未识别出可单独合批的后处理。 |

## ml/include/pcl/ml/impl/ferns/fern_trainer.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <class FeatureType, class DataSet, class LabelType, class ExampleIndex, class NodeType> pcl::FernTrainer<FeatureType, DataSet, LabelType, ExampleIndex, NodeType>::FernTrainer()` | [`ml/include/pcl/ml/impl/ferns/fern_trainer.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/ferns/fern_trainer.hpp#L47) | — | 函数体为空，仅保留接口或初始化列表。 |
| `template <class FeatureType, class DataSet, class LabelType, class ExampleIndex, class NodeType> void pcl::FernTrainer<FeatureType, DataSet, LabelType, ExampleIndex, NodeType>::train( pcl::Fern<FeatureType, NodeType>& fern)` | [`ml/include/pcl/ml/impl/ferns/fern_trainer.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/ferns/fern_trainer.hpp#L63) | — | 循环围绕 `evaluateFeature` 的逐项结果组织，未识别出可单独合批的后处理。 |

## ml/include/pcl/ml/impl/kmeans.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> pcl::Kmeans<PointT>::Kmeans()` | [`ml/include/pcl/ml/impl/kmeans.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/kmeans.hpp#L52) | — | 函数体为空，仅保留接口或初始化列表。 |
| `template <typename PointT> void pcl::Kmeans<PointT>::cluster(std::vector<PointIndices>& clusters)` | [`ml/include/pcl/ml/impl/kmeans.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/impl/kmeans.hpp#L56) | — | 按流或文件接口处理单次输入输出，顺序由格式约定决定。 |

## ml/include/pcl/ml/kmeans.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `void pcl::Kmeans::setClusterSize(unsigned int k)` | [`ml/include/pcl/ml/kmeans.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/kmeans.h#L80) | — | 仅更新 `num_clusters_`，无逐项遍历。 |
| `void pcl::Kmeans::setInputData(std::vector<Point>& data)` | [`ml/include/pcl/ml/kmeans.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/kmeans.h#L103) | — | 按流或文件接口处理单次输入输出，顺序由格式约定决定。 |
| `void pcl::Kmeans::addDataPoint(Point& data_point)` | [`ml/include/pcl/ml/kmeans.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/kmeans.h#L112) | — | 按流或文件接口处理单次输入输出，顺序由格式约定决定。 |
| `Centroids pcl::Kmeans::get_centroids()` | [`ml/include/pcl/ml/kmeans.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/kmeans.h#L143) | — | 仅返回 `centroids_` 的当前值。 |

## ml/include/pcl/ml/multi_channel_2d_comparison_feature.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::MultiChannel2DComparisonFeature::MultiChannel2DComparisonFeature()` | [`ml/include/pcl/ml/multi_channel_2d_comparison_feature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_comparison_feature.h#L52) | — | 函数体为空，仅保留接口或初始化列表。 |
| `virtual pcl::MultiChannel2DComparisonFeature::~MultiChannel2DComparisonFeature() = default` | [`ml/include/pcl/ml/multi_channel_2d_comparison_feature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_comparison_feature.h#L55) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::MultiChannel2DComparisonFeature::serialize(std::ostream& stream) const` | [`ml/include/pcl/ml/multi_channel_2d_comparison_feature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_comparison_feature.h#L61) | — | 本层调用 `serialize`，没有独立的批量读写。 |
| `inline void pcl::MultiChannel2DComparisonFeature::deserialize(std::istream& stream)` | [`ml/include/pcl/ml/multi_channel_2d_comparison_feature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_comparison_feature.h#L73) | — | 本层调用 `deserialize`，没有独立的批量读写。 |

## ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::MultiChannel2DComparisonFeatureHandler::MultiChannel2DComparisonFeatureHandler(const int feature_window_width, const int feature_window_height)` | [`ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h#L63) | — | 函数体为空，仅保留接口或初始化列表。 |
| `inline void pcl::MultiChannel2DComparisonFeatureHandler::setFeatureWindowSize(int width, int height)` | [`ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h#L74) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::MultiChannel2DComparisonFeatureHandler::createRandomFeatures( const std::size_t num_of_features, std::vector<MultiChannel2DComparisonFeature<PointXY32i>>& features)` | [`ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h#L86) | — | 抽样次序及状态影响下一次选择，未分离出另一个规整扫描。 |
| `inline void pcl::MultiChannel2DComparisonFeatureHandler::evaluateFeature(const MultiChannel2DComparisonFeature<PointXY32i>& feature, MultiChannel2DDataSet<DATA_TYPE, NUM_OF_CHANNELS>& data_set, const MultipleData2DExampleIndex& example, float& result, unsigned char& flag) const` | [`ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h#L142) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::MultiChannel2DComparisonFeatureHandler::generateCodeForEvaluation(const MultiChannel2DComparisonFeature<PointXY32i>& feature, std::ostream& stream) const` | [`ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h#L178) | — | 按流或文件接口处理单次输入输出，顺序由格式约定决定。 |
| `pcl::ScaledMultiChannel2DComparisonFeatureHandler::ScaledMultiChannel2DComparisonFeatureHandler(const int feature_window_width, const int feature_window_height)` | [`ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h#L212) | — | 函数体为空，仅保留接口或初始化列表。 |
| `inline void pcl::ScaledMultiChannel2DComparisonFeatureHandler::setFeatureWindowSize(int width, int height)` | [`ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h#L223) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::ScaledMultiChannel2DComparisonFeatureHandler::createRandomFeatures( const std::size_t num_of_features, std::vector<MultiChannel2DComparisonFeature<PointXY32f>>& features)` | [`ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h#L235) | — | 抽样次序及状态影响下一次选择，未分离出另一个规整扫描。 |
| `inline void pcl::ScaledMultiChannel2DComparisonFeatureHandler::evaluateFeature(const MultiChannel2DComparisonFeature<PointXY32f>& feature, MultiChannel2DDataSet<DATA_TYPE, NUM_OF_CHANNELS>& data_set, const MultipleData2DExampleIndex& example, float& result, unsigned char& flag) const` | [`ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h#L291) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::ScaledMultiChannel2DComparisonFeatureHandler::generateCodeForEvaluation(const MultiChannel2DComparisonFeature<PointXY32f>& feature, std::ostream& stream) const` | [`ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h#L336) | — | 按流或文件接口处理单次输入输出，顺序由格式约定决定。 |
| `pcl::ScaledMultiChannel2DComparisonFeatureHandlerCCodeGenerator::ScaledMultiChannel2DComparisonFeatureHandlerCCodeGenerator()` | [`ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h#L375) | — | 函数体为空，仅保留接口或初始化列表。 |
| `template <class DATA_TYPE, std::size_t NUM_OF_CHANNELS, std::size_t SCALE_CHANNEL, bool INVERT_SCALE> void pcl::ScaledMultiChannel2DComparisonFeatureHandlerCCodeGenerator< DATA_TYPE, NUM_OF_CHANNELS, SCALE_CHANNEL, INVERT_SCALE>::generateEvalFunctionCode(std::ostream& stream) const` | [`ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h#L389) | — | 按流或文件接口处理单次输入输出，顺序由格式约定决定。 |
| `template <class DATA_TYPE, std::size_t NUM_OF_CHANNELS, std::size_t SCALE_CHANNEL, bool INVERT_SCALE> void pcl::ScaledMultiChannel2DComparisonFeatureHandlerCCodeGenerator<DATA_TYPE, NUM_OF_CHANNELS, SCALE_CHANNEL, INVERT_SCALE>::generateEvalCode(const MultiChannel2DComparisonFeature<PointXY32f>& feature, std::ostream& stream) const` | [`ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_comparison_feature_handler.h#L424) | — | 按流或文件接口处理单次输入输出，顺序由格式约定决定。 |

## ml/include/pcl/ml/multi_channel_2d_data_set.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline pcl::MultiChannel2DData::MultiChannel2DData()` | [`ml/include/pcl/ml/multi_channel_2d_data_set.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_data_set.h#L52) | — | 函数体为空，仅保留接口或初始化列表。 |
| `inline void pcl::MultiChannel2DData::resize(std::size_t width, std::size_t height)` | [`ml/include/pcl/ml/multi_channel_2d_data_set.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_data_set.h#L59) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `void pcl::MultiChannel2DData::clear()` | [`ml/include/pcl/ml/multi_channel_2d_data_set.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_data_set.h#L68) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `inline DATA_TYPE* pcl::MultiChannel2DData::operator()(const std::size_t col_index, const std::size_t row_index)` | [`ml/include/pcl/ml/multi_channel_2d_data_set.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_data_set.h#L81) | — | 一次处理一组操作数，批次及访问次序由外层决定。 |
| `inline const DATA_TYPE* pcl::MultiChannel2DData::operator()(const std::size_t col_index, const std::size_t row_index) const` | [`ml/include/pcl/ml/multi_channel_2d_data_set.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_data_set.h#L92) | — | 一次处理一组操作数，批次及访问次序由外层决定。 |
| `inline DATA_TYPE& pcl::MultiChannel2DData::operator()(const std::size_t col_index, const std::size_t row_index, const std::size_t channel)` | [`ml/include/pcl/ml/multi_channel_2d_data_set.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_data_set.h#L104) | — | 一次处理一组操作数，批次及访问次序由外层决定。 |
| `inline const DATA_TYPE& pcl::MultiChannel2DData::operator()(const std::size_t col_index, const std::size_t row_index, const std::size_t channel) const` | [`ml/include/pcl/ml/multi_channel_2d_data_set.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_data_set.h#L118) | — | 一次处理一组操作数，批次及访问次序由外层决定。 |
| `inline pcl::MultiChannel2DDataSet::MultiChannel2DDataSet()` | [`ml/include/pcl/ml/multi_channel_2d_data_set.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_data_set.h#L140) | — | 函数体为空，仅保留接口或初始化列表。 |
| `void pcl::MultiChannel2DDataSet::addData(const std::size_t width, const std::size_t height)` | [`ml/include/pcl/ml/multi_channel_2d_data_set.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_data_set.h#L147) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `void pcl::MultiChannel2DDataSet::releaseDataSet()` | [`ml/include/pcl/ml/multi_channel_2d_data_set.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_data_set.h#L158) | — | 按 `data_set_index < data_set_.size()` 逐项处理，暂未识别出可省去的独立数值操作或数据重排。 |
| `void pcl::MultiChannel2DDataSet::clear()` | [`ml/include/pcl/ml/multi_channel_2d_data_set.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_data_set.h#L168) | — | 本层调用 `releaseDataSet`，没有独立的批量读写。 |
| `inline DATA_TYPE* pcl::MultiChannel2DDataSet::operator()(const std::size_t data_set_id, const std::size_t col, const std::size_t row)` | [`ml/include/pcl/ml/multi_channel_2d_data_set.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_data_set.h#L180) | — | 一次处理一组操作数，批次及访问次序由外层决定。 |
| `inline const DATA_TYPE* pcl::MultiChannel2DDataSet::operator()(const std::size_t data_set_id, const std::size_t col, const std::size_t row) const` | [`ml/include/pcl/ml/multi_channel_2d_data_set.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_data_set.h#L194) | — | 一次处理一组操作数，批次及访问次序由外层决定。 |
| `inline DATA_TYPE& pcl::MultiChannel2DDataSet::operator()(const std::size_t data_set_id, const std::size_t col, const std::size_t row, const std::size_t channel)` | [`ml/include/pcl/ml/multi_channel_2d_data_set.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_data_set.h#L209) | — | 一次处理一组操作数，批次及访问次序由外层决定。 |
| `inline const DATA_TYPE& pcl::MultiChannel2DDataSet::operator()(const std::size_t data_set_id, const std::size_t col, const std::size_t row, const std::size_t channel) const` | [`ml/include/pcl/ml/multi_channel_2d_data_set.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/multi_channel_2d_data_set.h#L225) | — | 一次处理一组操作数，批次及访问次序由外层决定。 |

## ml/include/pcl/ml/pairwise_potential.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::PairwisePotential::~PairwisePotential() = default` | [`ml/include/pcl/ml/pairwise_potential.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/pairwise_potential.h#L57) | — | 显式默认定义，未提供自有计算体。 |

## ml/include/pcl/ml/permutohedral.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::Permutohedral::Neighbors::Neighbors(int n1 = 0, int n2 = 0)` | [`ml/include/pcl/ml/permutohedral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/permutohedral.h#L70) | — | 函数体为空，仅保留接口或初始化列表。 |
| `inline std::size_t pcl::Permutohedral::generateHashKey(const std::vector<short>& k)` | [`ml/include/pcl/ml/permutohedral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/permutohedral.h#L106) | — | 按数据选择邻域或桶位置，同址更新和边界分支限制直接合批。 |
| `HashTableOLD(const pcl::HashTableOLD::HashTableOLD& o)` | [`ml/include/pcl/ml/permutohedral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/permutohedral.h#L145) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `void pcl::HashTableOLD::grow()` | [`ml/include/pcl/ml/permutohedral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/permutohedral.h#L158) | — | 逐项维护邻接或分组状态，下一次访问随已有结果变化。 |
| `std::size_t pcl::HashTableOLD::hash(const short* k)` | [`ml/include/pcl/ml/permutohedral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/permutohedral.h#L188) | — | 按数据选择邻域或桶位置，同址更新和边界分支限制直接合批。 |
| `explicit pcl::HashTableOLD::HashTableOLD(int key_size, int n_elements)` | [`ml/include/pcl/ml/permutohedral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/permutohedral.h#L200) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::HashTableOLD::~HashTableOLD()` | [`ml/include/pcl/ml/permutohedral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/permutohedral.h#L208) | — | 释放对象资源，未承担逐元素数值变换。 |
| `int pcl::HashTableOLD::size() const` | [`ml/include/pcl/ml/permutohedral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/permutohedral.h#L214) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::HashTableOLD::reset()` | [`ml/include/pcl/ml/permutohedral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/permutohedral.h#L220) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `int pcl::HashTableOLD::find(const short* k, bool create = false)` | [`ml/include/pcl/ml/permutohedral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/permutohedral.h#L227) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `const short* pcl::HashTableOLD::getKey(int i) const` | [`ml/include/pcl/ml/permutohedral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/permutohedral.h#L261) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |

## ml/include/pcl/ml/point_xy_32f.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline pcl::PointXY32f::PointXY32f() = default` | [`ml/include/pcl/ml/point_xy_32f.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/point_xy_32f.h#L50) | — | 显式默认定义，未提供自有计算体。 |
| `inline virtual pcl::PointXY32f::~PointXY32f() = default` | [`ml/include/pcl/ml/point_xy_32f.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/point_xy_32f.h#L52) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::PointXY32f::serialize(std::ostream& stream) const` | [`ml/include/pcl/ml/point_xy_32f.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/point_xy_32f.h#L58) | — | 本层调用 `write`，没有独立的批量读写。 |
| `inline void pcl::PointXY32f::deserialize(std::istream& stream)` | [`ml/include/pcl/ml/point_xy_32f.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/point_xy_32f.h#L69) | — | 本层调用 `read`，没有独立的批量读写。 |

## ml/include/pcl/ml/point_xy_32i.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline pcl::PointXY32i::PointXY32i() = default` | [`ml/include/pcl/ml/point_xy_32i.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/point_xy_32i.h#L50) | — | 显式默认定义，未提供自有计算体。 |
| `inline virtual pcl::PointXY32i::~PointXY32i() = default` | [`ml/include/pcl/ml/point_xy_32i.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/point_xy_32i.h#L53) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::PointXY32i::serialize(std::ostream& stream) const` | [`ml/include/pcl/ml/point_xy_32i.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/point_xy_32i.h#L59) | — | 本层调用 `write`，没有独立的批量读写。 |
| `inline void pcl::PointXY32i::deserialize(std::istream& stream)` | [`ml/include/pcl/ml/point_xy_32i.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/point_xy_32i.h#L70) | — | 本层调用 `read`，没有独立的批量读写。 |

## ml/include/pcl/ml/regression_variance_stats_estimator.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::RegressionVarianceNode::RegressionVarianceNode()` | [`ml/include/pcl/ml/regression_variance_stats_estimator.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/regression_variance_stats_estimator.h#L54) | — | 函数体为空，仅保留接口或初始化列表。 |
| `inline void pcl::RegressionVarianceNode::serialize(std::ostream& stream) const` | [`ml/include/pcl/ml/regression_variance_stats_estimator.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/regression_variance_stats_estimator.h#L60) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `inline void pcl::RegressionVarianceNode::deserialize(std::istream& stream)` | [`ml/include/pcl/ml/regression_variance_stats_estimator.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/regression_variance_stats_estimator.h#L82) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `pcl::RegressionVarianceStatsEstimator::RegressionVarianceStatsEstimator(BranchEstimator* branch_estimator)` | [`ml/include/pcl/ml/regression_variance_stats_estimator.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/regression_variance_stats_estimator.h#L127) | — | 函数体为空，仅保留接口或初始化列表。 |
| `inline std::size_t pcl::RegressionVarianceStatsEstimator::getNumOfBranches() const` | [`ml/include/pcl/ml/regression_variance_stats_estimator.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/regression_variance_stats_estimator.h#L132) | — | 本层调用 `getNumOfBranches`，没有独立的批量读写。 |
| `inline LabelDataType pcl::RegressionVarianceStatsEstimator::getLabelOfNode(NodeType& node) const` | [`ml/include/pcl/ml/regression_variance_stats_estimator.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/regression_variance_stats_estimator.h#L143) | — | 仅返回 `node.value` 的当前值。 |
| `inline void pcl::RegressionVarianceStatsEstimator::computeBranchIndex(const float result, const unsigned char flag, const float threshold, unsigned char& branch_index) const` | [`ml/include/pcl/ml/regression_variance_stats_estimator.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/regression_variance_stats_estimator.h#L251) | — | 本层调用 `computeBranchIndex`，没有独立的批量读写。 |
| `void pcl::RegressionVarianceStatsEstimator::generateCodeForBranchIndexComputation(NodeType& node, std::ostream& stream) const` | [`ml/include/pcl/ml/regression_variance_stats_estimator.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/regression_variance_stats_estimator.h#L301) | — | 按流或文件接口处理单次输入输出，顺序由格式约定决定。 |
| `void pcl::RegressionVarianceStatsEstimator::generateCodeForOutput(NodeType& node, std::ostream& stream) const` | [`ml/include/pcl/ml/regression_variance_stats_estimator.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/regression_variance_stats_estimator.h#L313) | — | 按流或文件接口处理单次输入输出，顺序由格式约定决定。 |

## ml/include/pcl/ml/stats_estimator.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `virtual pcl::StatsEstimator::~StatsEstimator() = default` | [`ml/include/pcl/ml/stats_estimator.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/stats_estimator.h#L53) | — | 显式默认定义，未提供自有计算体。 |

## ml/include/pcl/ml/svm_wrapper.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::SVMParam::SVMParam()` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L63) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SVMModel::SVMModel()` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L89) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SVMDataPoint::SVMDataPoint() = default` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L106) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::SVMData::SVMData()` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L118) | — | 函数体为空，仅保留接口或初始化列表。 |
| `static void pcl::SVM::printNull(const char*)` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L138) | — | 函数体为空，仅保留接口或初始化列表。 |
| `void pcl::SVM::exitInputError(int line_num)` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L146) | — | 按流或文件接口处理单次输入输出，顺序由格式约定决定。 |
| `inline const std::string& pcl::SVM::getClassName() const` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L154) | — | 仅返回 `class_name_` 的当前值。 |
| `pcl::SVM::SVM()` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L182) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::SVM::~SVM()` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L185) | — | 释放对象资源，未承担逐元素数值变换。 |
| `void pcl::SVM::getLabel(std::vector<int>& labels)` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L200) | — | 逐条适配稀疏样本和模型接口，非零字段及外部分类调用控制遍历。 |
| `void pcl::SVM::saveClassifierModel(const char* filename)` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L214) | — | 按流或文件接口处理单次输入输出，顺序由格式约定决定。 |
| `pcl::SVMTrain::SVMTrain()` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L268) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SVMTrain::~SVMTrain()` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L276) | — | 释放对象资源，未承担逐元素数值变换。 |
| `void pcl::SVMTrain::setParameters(SVMParam param)` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L283) | — | 仅更新 `param_`，无逐项遍历。 |
| `SVMParam pcl::SVMTrain::getParameters()` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L290) | — | 仅返回 `param_` 的当前值。 |
| `SVMModel pcl::SVMTrain::getClassifierModel()` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L297) | — | 仅返回 `model_` 的当前值。 |
| `void pcl::SVMTrain::setInputTrainingSet(std::vector<SVMData> training_set)` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L304) | — | 本层调用 `insert`，没有独立的批量读写。 |
| `std::vector<SVMData> pcl::SVMTrain::getInputTrainingSet()` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L311) | — | 仅返回 `training_set_` 的当前值。 |
| `void pcl::SVMTrain::resetTrainingSet()` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L318) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `bool pcl::SVMTrain::loadProblem(const char* filename)` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L335) | — | 本层调用 `loadProblem`，没有独立的批量读写。 |
| `void pcl::SVMTrain::setDebugMode(bool in)` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L342) | — | 本层调用 `svm_set_print_string_function`，没有独立的批量读写。 |
| `bool pcl::SVMTrain::saveTrainingSet(const char* filename)` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L357) | — | 本层调用 `saveProblem`，没有独立的批量读写。 |
| `bool pcl::SVMTrain::saveNormTrainingSet(const char* filename)` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L367) | — | 本层调用 `saveProblemNorm`，没有独立的批量读写。 |
| `pcl::SVMClassify::SVMClassify()` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L401) | — | 仅更新 `class_name_`，无逐项遍历。 |
| `pcl::SVMClassify::~SVMClassify()` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L404) | — | 释放对象资源，未承担逐元素数值变换。 |
| `void pcl::SVMClassify::setInputTrainingSet(std::vector<SVMData> training_set)` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L411) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `std::vector<SVMData> pcl::SVMClassify::getInputTrainingSet()` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L428) | — | 仅返回 `training_set_` 的当前值。 |
| `void pcl::SVMClassify::resetTrainingSet()` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L435) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `void pcl::SVMClassify::getClassificationResult(std::vector<std::vector<double>>& out)` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L449) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `void pcl::SVMClassify::setClassifierModel(SVMModel model)` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L461) | — | 逐条适配稀疏样本和模型接口，非零字段及外部分类调用控制遍历。 |
| `bool pcl::SVMClassify::loadClassProblem(const char* filename)` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L489) | — | 本层调用 `loadProblem`，没有独立的批量读写。 |
| `bool pcl::SVMClassify::loadNormClassProblem(const char* filename)` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L506) | — | 本层调用 `loadProblem`，没有独立的批量读写。 |
| `void pcl::SVMClassify::setProbabilityEstimates(bool set)` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L516) | — | 仅更新 `predict_probability_`，无逐项遍历。 |
| `bool pcl::SVMClassify::saveClassProblem(const char* filename)` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L549) | — | 本层调用 `saveProblem`，没有独立的批量读写。 |
| `bool pcl::SVMClassify::saveNormClassProblem(const char* filename)` | [`ml/include/pcl/ml/svm_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/svm_wrapper.h#L559) | — | 本层调用 `saveProblemNorm`，没有独立的批量读写。 |

## ml/src/densecrf.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::DenseCrf::DenseCrf(int N, int m)` | [`ml/src/densecrf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/densecrf.cpp#L42) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::DenseCrf::~DenseCrf()` | [`ml/src/densecrf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/densecrf.cpp#L49) | — | 按 `auto& p : pairwise_potential_` 逐项处理，暂未识别出可省去的独立数值操作或数据重排。 |
| `void pcl::DenseCrf::setDataVector( const std::vector<Eigen::Vector3i, Eigen::aligned_allocator<Eigen::Vector3i>> data)` | [`ml/src/densecrf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/densecrf.cpp#L55) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::DenseCrf::setColorVector( const std::vector<Eigen::Vector3i, Eigen::aligned_allocator<Eigen::Vector3i>> color)` | [`ml/src/densecrf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/densecrf.cpp#L63) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::DenseCrf::setUnaryEnergy(const std::vector<float> unary)` | [`ml/src/densecrf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/densecrf.cpp#L71) | — | 仅更新 `unary_`，无逐项遍历。 |
| `void pcl::DenseCrf::addPairwiseEnergy(const std::vector<float>& feature, const int feature_dimension, const float w)` | [`ml/src/densecrf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/densecrf.cpp#L77) | — | 本层调用 `push_back`，没有独立的批量读写。 |
| `void pcl::DenseCrf::inference(int n_iterations, std::vector<float>& result, float relax)` | [`ml/src/densecrf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/densecrf.cpp#L174) | — | 每轮 runInference 依赖前轮状态，归一化和能量计算分别归入共享函数。 |
| `void pcl::DenseCrf::getBarycentric(int idx, std::vector<float>& bary)` | [`ml/src/densecrf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/densecrf.cpp#L281) | — | 仅更新 `bary`，无逐项遍历。 |
| `void pcl::DenseCrf::getFeatures(int idx, std::vector<float>& features)` | [`ml/src/densecrf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/densecrf.cpp#L287) | — | 仅更新 `features`，无逐项遍历。 |

## ml/src/kmeans.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::Kmeans::Kmeans(unsigned int num_points, unsigned int num_dimensions)` | [`ml/src/kmeans.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/kmeans.cpp#L53) | — | 函数体为空，仅保留接口或初始化列表。 |
| `void pcl::Kmeans::initialClusterPoints()` | [`ml/src/kmeans.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/kmeans.cpp#L61) | — | 逐项维护邻接或分组状态，下一次访问随已有结果变化。 |

## ml/src/permutohedral.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::Permutohedral::Permutohedral()` | [`ml/src/permutohedral.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/permutohedral.cpp#L43) | — | 函数体为空，仅保留接口或初始化列表。 |
| `void pcl::Permutohedral::init(const std::vector<float>& feature, const int feature_dimension, const int N)` | [`ml/src/permutohedral.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/permutohedral.cpp#L52) | — | 循环围绕 `find` 的逐项结果组织，未识别出可单独合批的后处理。 |
| `void pcl::Permutohedral::initOLD(const std::vector<float>& feature, const int feature_dimension, const int N)` | [`ml/src/permutohedral.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/permutohedral.cpp#L321) | — | 循环围绕 `find` 的逐项结果组织，未识别出可单独合批的后处理。 |
| `void pcl::Permutohedral::debug()` | [`ml/src/permutohedral.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/permutohedral.cpp#L554) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |

## ml/src/point_xy_32f.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::PointXY32f pcl::PointXY32f::randomPoint(const int min_x, const int max_x, const int min_y, const int max_y)` | [`ml/src/point_xy_32f.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/point_xy_32f.cpp#L40) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## ml/src/point_xy_32i.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::PointXY32i pcl::PointXY32i::randomPoint(const int min_x, const int max_x, const int min_y, const int max_y)` | [`ml/src/point_xy_32i.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/point_xy_32i.cpp#L40) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## ml/src/svm_wrapper.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `char* pcl::SVM::readline(FILE* input)` | [`ml/src/svm_wrapper.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/svm_wrapper.cpp#L49) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `void pcl::SVMTrain::scaleFactors(std::vector<SVMData> training_set, svm_scaling& scaling)` | [`ml/src/svm_wrapper.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/svm_wrapper.cpp#L120) | — | 逐条适配稀疏样本和模型接口，非零字段及外部分类调用控制遍历。 |
| `void pcl::SVM::adaptLibSVMToInput(std::vector<SVMData>& training_set, svm_problem prob) const` | [`ml/src/svm_wrapper.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/svm_wrapper.cpp#L151) | — | 逐条适配稀疏样本和模型接口，非零字段及外部分类调用控制遍历。 |
| `void pcl::SVM::adaptInputToLibSVM(std::vector<SVMData> training_set, svm_problem& prob)` | [`ml/src/svm_wrapper.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/svm_wrapper.cpp#L180) | — | 逐条适配稀疏样本和模型接口，非零字段及外部分类调用控制遍历。 |
| `bool pcl::SVMTrain::trainClassifier()` | [`ml/src/svm_wrapper.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/svm_wrapper.cpp#L225) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool pcl::SVM::loadProblem(const char* filename, svm_problem& prob)` | [`ml/src/svm_wrapper.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/svm_wrapper.cpp#L270) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `bool pcl::SVM::saveProblem(const char* filename, bool labelled = false)` | [`ml/src/svm_wrapper.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/svm_wrapper.cpp#L423) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `bool pcl::SVM::saveProblemNorm(const char* filename, svm_problem prob_, bool labelled = false)` | [`ml/src/svm_wrapper.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/svm_wrapper.cpp#L456) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `bool pcl::SVMClassify::loadClassifierModel(const char* filename)` | [`ml/src/svm_wrapper.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/svm_wrapper.cpp#L499) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `bool pcl::SVMClassify::classificationTest()` | [`ml/src/svm_wrapper.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/svm_wrapper.cpp#L532) | — | 逐条适配稀疏样本和模型接口，非零字段及外部分类调用控制遍历。 |
| `bool pcl::SVMClassify::classification()` | [`ml/src/svm_wrapper.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/svm_wrapper.cpp#L654) | — | 逐条适配稀疏样本和模型接口，非零字段及外部分类调用控制遍历。 |
| `std::vector<double> pcl::SVMClassify::classification(pcl::SVMData in)` | [`ml/src/svm_wrapper.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/svm_wrapper.cpp#L736) | — | 逐条适配稀疏样本和模型接口，非零字段及外部分类调用控制遍历。 |
| `void pcl::SVMClassify::scaleProblem(svm_problem& input, svm_scaling scaling)` | [`ml/src/svm_wrapper.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/svm_wrapper.cpp#L821) | — | 逐条适配稀疏样本和模型接口，非零字段及外部分类调用控制遍历。 |
| `void pcl::SVMClassify::saveClassificationResult(const char* filename)` | [`ml/src/svm_wrapper.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/svm_wrapper.cpp#L842) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
