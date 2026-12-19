# 暂缓优化

本组共 4 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 暂缓原因 |
| --- | --- | --- | --- |
| [`RegressionVarianceStatsEstimator::computeInformationGain`](analysis/learning.md#regressionvariancestatsestimatorcomputeinformationgain) | [`ml/include/pcl/ml/regression_variance_stats_estimator.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/regression_variance_stats_estimator.h#L158) | 批量判断特征分支或统计节点样本 | 分支估计器可替换，先验证分支判定能否与统计阶段分开。 |
| [`RegressionVarianceStatsEstimator::computeBranchIndices`](analysis/learning.md#regressionvariancestatsestimatorcomputebranchindices) | [`ml/include/pcl/ml/regression_variance_stats_estimator.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/regression_variance_stats_estimator.h#L226) | 按响应与阈值成批生成分支号 | 分支估计器可替换，结果约定与副作用未确定。 |
| [`Kmeans::kMeans`](analysis/cluster.md#kmeanskmeans) | [`ml/src/kmeans.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/kmeans.cpp#L121) | 按样本并行比较候选中心 | 中心固定的一轮可合批算距离，但数据布局与更新时点决定是否能复用中心 |
| [`Permutohedral::computeOLD`](analysis/crf.md#permutohedralcomputeold) | [`ml/src/permutohedral.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/permutohedral.cpp#L484) | 沿值维度并行做格点加权累积 | 格点索引会冲突，同一位置的连续通道可合批，但 value_size 可能很小 |

## 定义归属

### `RegressionVarianceStatsEstimator::computeInformationGain`

`ml/include/pcl/ml/regression_variance_stats_estimator.h`

- 代表函数　[`float pcl::RegressionVarianceStatsEstimator::computeInformationGain(DataSet& data_set, std::vector<ExampleIndex>& examples, std::vector<LabelDataType>& label_data, std::vector<float>& results, std::vector<unsigned char>& flags, const float threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/regression_variance_stats_estimator.h#L158)

### `RegressionVarianceStatsEstimator::computeBranchIndices`

`ml/include/pcl/ml/regression_variance_stats_estimator.h`

- 代表函数　[`void pcl::RegressionVarianceStatsEstimator::computeBranchIndices(std::vector<float>& results, std::vector<unsigned char>& flags, const float threshold, std::vector<unsigned char>& branch_indices) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/include/pcl/ml/regression_variance_stats_estimator.h#L226)

### `Kmeans::kMeans`

`ml/src/kmeans.cpp`

- 代表函数　[`void pcl::Kmeans::kMeans()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/kmeans.cpp#L121)

### `Permutohedral::computeOLD`

`ml/src/permutohedral.cpp`

- 代表函数　[`void pcl::Permutohedral::computeOLD(std::vector<float>& out, const std::vector<float>& in, int value_size, int in_offset, int out_offset, int in_size, int out_size) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/permutohedral.cpp#L484)
