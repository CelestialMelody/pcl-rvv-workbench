# 一致性估计的距离评分

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

采样、模型生成与迭代上限按原顺序推进，批处理仅作用于本次已经固定的样本或距离。

固定随机种子，比较获胜模型、迭代数、内点序列与阈值等号。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `LeastMedianSquares::computeModel`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/lmeds.hpp#L48) · 推荐优化

中位数选模后仍有连续距离筛选。

源码中的主要遍历范围为 `(iterations_ < max_iterations_) &&(skipped_count < max_skip)`、`i < distances.size()`。

**批量操作**　对最终距离表并行比较并压缩内点。

非稠密输入在各次试模时通过 std::partition 将非 NaN 放在前面，不能改成过滤所有非有限值。

中位数只用有效前缀，按原顺序处理 sqrt 回调。

若分区重排改变并列或浮点行为则只做最终筛选。

复核分区前后 NaN 数量及中位数，只有能保留选模结果且快于普通分区才合批。

**相关计算**　[`computeMedian`](../../common/analysis/order.md#computemedian)。

**验收**　保留原中位数选择，终筛按小于等于阈值。

## `MaximumLikelihoodSampleConsensus::computeModel`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/mlesac.hpp#L49) · 推荐优化

每轮混合比例固定后，各点概率项相互独立。

源码中的主要遍历范围为 `iterations_ < k && skipped_count < max_skip`、`j < iterations_EM_`、`i < indices_size`、`distances`、`i < distances.size()`。

**批量操作**　按块计算似然输入、更新后验和并收集最终内点。

EM 每轮先用固定 gamma 写入内点概率，再对后验求和更新 gamma。

末轮保留概率表供对数惩罚读取，模型改善才统计距离不超过两倍 sigma 的点，最终收集另验。

**相关计算**　[`MaximumLikelihoodSampleConsensus::computeMedianAbsoluteDeviation`](consensus.md#maximumlikelihoodsampleconsensuscomputemedianabsolutedeviation)、[`MaximumLikelihoodSampleConsensus::getMinMax`](consensus.md#maximumlikelihoodsampleconsensusgetminmax)。

**验收**　保留迭代间比例更新与逐项 exp、log，按两倍 sigma 的闭界核对内点。

## `MaximumLikelihoodSampleConsensus::computeMedianAbsoluteDeviation`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/mlesac.hpp#L211) · 推荐优化

坐标中位数确定后同一中心供全表复用。

源码中的遍历范围为 `i < indices->size()`。

**批量操作**　以中位点为中心成批生成距离平方。

**相关计算**　[`MaximumLikelihoodSampleConsensus::computeMedian`](consensus.md#maximumlikelihoodsampleconsensuscomputemedian)、[`computeMedian`](../../common/analysis/order.md#computemedian)。

**验收**　保持第四分量清零和中位数的开方转换。

## `MaximumLikelihoodSampleConsensus::getMinMax`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/mlesac.hpp#L236) · 推荐优化

抽样范围在本次扫描中不改变。

源码中的遍历范围为 `i < indices->size()`。

**批量操作**　聚集索引点同步求三轴边界。

**验收**　保留无效值比较与初始极值。

## `MaximumLikelihoodSampleConsensus::computeMedian`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/mlesac.hpp#L260) · 推荐优化

同一索引只需生成一次地址，三个分量可直接分流到连续输出。

源码中的遍历范围为 `i < indices->size()`。

**批量操作**　并行拆出三个坐标数组。

**相关计算**　[`computeMedian`](../../common/analysis/order.md#computemedian)。

**验收**　中位数仍按各轴分别选取，检查齐次零。

## `MEstimatorSampleConsensus::computeModel`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/msac.hpp#L47) · 推荐优化

评分数组已连续，改进模型的重扫和收尾都能按块比较。

源码中的主要遍历范围为 `iterations_ < k && skipped_count < max_skip`、`distances`、`i < distances.size()`。

**批量操作**　对距离截断求和、按需计数并压缩最终下标。

直接对本次完整距离表累计截断惩罚，改善才重扫统计小于等于阈值的数量。

最后按相同闭边界写入原索引，不引入随机子集预检。

**验收**　检查闭边界、模型更新次数、最终内点顺序和惩罚的浮点累加顺序。

## `RandomizedMEstimatorSampleConsensus::computeModel`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/rmsac.hpp#L47) · 推荐优化

评分数组已连续，改进模型的重扫和收尾都能按块比较。

源码中的主要遍历范围为 `iterations_ < k && skipped_count < max_skip`、`distances`、`i < distances.size()`。

**批量操作**　对距离截断求和、按需计数并压缩最终下标。

[随机预检](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/rmsac.hpp#L98)失败时，`k == 1` 仍继续获取完整距离，和预检通过走同一路径。

此处判断当前迭代上限，不按轮次判断。

距离为空只增加 `skipped_count` 并继续，否则按原序累加截断惩罚，严格改善才按闭界重计内点并更新 k。

预检失败且 `k != 1` 时递增 `iterations_` 后直接继续，不取本次全量距离、不评分、不改变最佳模型或 k。

循环结束后有最佳模型才重新求距并按原下标收集。

**验收**　固定样本序列，分别强制两种 k 下预检失败，另以通过为对照。

核对逐轮求距次数、空距离跳过数、迭代数、惩罚与并列、内点计数、k 和获胜模型。

终筛另查长度不符返回失败及等号命中的下标顺序。

## 本页定义

`sample_consensus/include/pcl/sample_consensus/impl/lmeds.hpp`

- [`template <typename PointT> bool pcl::LeastMedianSquares<PointT>::computeModel (int debug_verbosity_level)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/lmeds.hpp#L48)，代表函数。

`sample_consensus/include/pcl/sample_consensus/impl/mlesac.hpp`

- [`template <typename PointT> bool pcl::MaximumLikelihoodSampleConsensus<PointT>::computeModel (int debug_verbosity_level)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/mlesac.hpp#L49)，代表函数。
- [`template <typename PointT> double pcl::MaximumLikelihoodSampleConsensus<PointT>::computeMedianAbsoluteDeviation ( const PointCloudConstPtr &cloud, const IndicesPtr &indices, double sigma) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/mlesac.hpp#L211)，代表函数。
- [`template <typename PointT> void pcl::MaximumLikelihoodSampleConsensus<PointT>::getMinMax ( const PointCloudConstPtr &cloud, const IndicesPtr &indices, Eigen::Vector4f &min_p, Eigen::Vector4f &max_p) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/mlesac.hpp#L236)，代表函数。
- [`template <typename PointT> void pcl::MaximumLikelihoodSampleConsensus<PointT>::computeMedian ( const PointCloudConstPtr &cloud, const IndicesPtr &indices, Eigen::Vector4f &median) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/mlesac.hpp#L260)，代表函数。

`sample_consensus/include/pcl/sample_consensus/impl/msac.hpp`

- [`template <typename PointT> bool pcl::MEstimatorSampleConsensus<PointT>::computeModel (int debug_verbosity_level)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/msac.hpp#L47)，代表函数。

`sample_consensus/include/pcl/sample_consensus/impl/rmsac.hpp`

- [`template <typename PointT> bool pcl::RandomizedMEstimatorSampleConsensus<PointT>::computeModel (int debug_verbosity_level)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/rmsac.hpp#L47)，代表函数。
