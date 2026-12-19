# RVV 优化待办

[模块总览](report.md) · [推荐清单](recommended.md)

先核实共用计算，再按验证难度安排独立入口，同一行覆盖分析节的全部推荐角度。

| 顺序 | 代表函数 | 排序依据与依赖 | 状态 | 完成说明 |
| --- | --- | --- | --- | --- |
| 1 | [`DecisionTreeTrainer::createThresholdsUniform`](analysis/learning.md#decisiontreetrainercreatethresholdsuniform) | 可独立检查批量归约响应边界并等间隔生成阈值 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 2 | [`FernTrainer::createThresholdsUniform`](analysis/learning.md#ferntrainercreatethresholdsuniform) | 可独立检查批量归约响应边界并等间隔生成阈值 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 3 | [`Kmeans::distance`](analysis/learning.md#kmeansdistance) | 可独立检查跨特征维求平方距离或累加簇中心 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 4 | [`DenseCrf::addPairwiseGaussian`](analysis/crf.md#densecrfaddpairwisegaussian) | 可独立检查批量按轴缩放并交错写入特征 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 5 | [`DenseCrf::addPairwiseBilateral`](analysis/crf.md#densecrfaddpairwisebilateral) | 可独立检查批量按轴缩放并交错写入特征 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 6 | [`DenseCrf::addPairwiseNormals`](analysis/crf.md#densecrfaddpairwisenormals) | 可独立检查批量按轴缩放并交错写入特征 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 7 | [`DenseCrf::mapInference`](analysis/crf.md#densecrfmapinference) | 可独立检查推断后跨位置取最大概率标签 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 8 | [`DenseCrf::expAndNormalize`](analysis/crf.md#densecrfexpandnormalize) | 可独立检查同一批位置按标签求最大值、归一并松弛更新 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 9 | [`DenseCrf::runInference`](analysis/crf.md#densecrfruninference) | 可独立检查成批生成下一轮的一元项初值 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 10 | [`Kmeans::computeCentroids`](analysis/cluster.md#kmeanscomputecentroids) | 可独立检查跨特征维求平方距离或累加簇中心 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 11 | [`PairwisePotential::PairwisePotential`](analysis/crf.md#pairwisepotentialpairwisepotential) | 可独立检查按点批量求归一倒数或累加加权消息 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 12 | [`PairwisePotential::compute`](analysis/crf.md#pairwisepotentialcompute) | 可独立检查按点批量求归一倒数或累加加权消息 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 13 | [`Permutohedral::compute`](analysis/crf.md#permutohedralcompute) | 可独立检查跨格点并行模糊及按权重切片 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 14 | [`DecisionForestEvaluator::evaluate`](analysis/learning.md#decisionforestevaluatorevaluate) | 可独立检查对森林输出的标签分量统一缩放 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 15 | [`MultiChannel2DComparisonFeatureHandler::evaluateFeature`](analysis/learning.md#multichannel2dcomparisonfeaturehandlerevaluatefeature) | 可独立检查对多个样本并行提取两处通道并计算差值 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 16 | [`ScaledMultiChannel2DComparisonFeatureHandler::evaluateFeature`](analysis/learning.md#scaledmultichannel2dcomparisonfeaturehandlerevaluatefeature) | 可独立检查对多个样本并行提取两处通道并计算差值 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 17 | [`RegressionVarianceStatsEstimator::computeAndSetNodeStats`](analysis/learning.md#regressionvariancestatsestimatorcomputeandsetnodestats) | 可独立检查批量累计标签及平方和 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 18 | [`SVMTrain::doCrossValidation`](analysis/validation.md#svmtraindocrossvalidation) | 可独立检查交叉验证后归约误差及相关性统计 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
