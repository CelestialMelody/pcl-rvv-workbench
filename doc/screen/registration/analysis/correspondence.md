# 对应关系的统计和选择

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

以 Correspondences 的记录数为上限，按原始顺序读匹配下标和距离域。

用空表、单条、等距、无效匹配及重复匹配对照输出顺序、个数和分数。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `registration::DefaultConvergenceCriteria::calculateMSE`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/default_convergence_criteria.h#L261) · 推荐优化

对应表步长固定，计算可跳过不相关字段。

源码中的遍历范围为 `correspondences`。

**批量操作**　批量读取距离并归约均值或二阶矩。

**验收**　保留 distance 本身的语义，均方项不额外平方，检查样本方差分母。

## `registration::CorrespondenceRejectorPoly::getRemainingCorrespondences`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/correspondence_rejection_poly.hpp#L47) · 推荐优化

随机阶段结束后两组计数连续，阈值确定后可再次压缩。

源码中的主要遍历范围为 `i < iterations_`、`j < cardinality_`、`i < nr_correspondences`。

**批量操作**　对采样计数求接受率并按分割阈值筛选。

**相关计算**　[`registration::CorrespondenceRejectorPoly::findThresholdOtsu`](correspondence.md#registrationcorrespondencerejectorpolyfindthresholdotsu)。

**验收**　零分母置零，保留直方图投票与 Otsu 阈值，严格大于才收集。

## `registration::CorrespondenceRejectorPoly::findThresholdOtsu`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/correspondence_rejection_poly.hpp#L176) · 推荐优化

输入箱数来自对应数的一半，第一遍两路归约独立。

源码中的遍历范围为 `i < nbins`。

**批量操作**　同批计算各箱频数和与加权均值。

**验收**　第二遍类概率递推照旧，检查空箱和方差并列。

## `registration::getCorDistMeanStd`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/correspondence_types.hpp#L50) · 推荐优化

对应表步长固定，计算可跳过不相关字段。

源码中的遍历范围为 `correspondences`。

**批量操作**　批量读取距离并归约均值或二阶矩。

**验收**　保留 distance 本身的语义，均方项不额外平方，检查样本方差分母。

## `registration::getQueryIndices`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/correspondence_types.hpp#L70) · 推荐优化

从固定步长记录到连续整数数组，可减少逐条寻址。

源码中的遍历范围为 `i < correspondences.size()`。

**批量操作**　分段抽取查询或匹配下标。

**验收**　保留负下标、重复值和输入顺序。

## `registration::getMatchIndices`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/correspondence_types.hpp#L78) · 推荐优化

从固定步长记录到连续整数数组，可减少逐条寻址。

源码中的遍历范围为 `i < correspondences.size()`。

**批量操作**　分段抽取查询或匹配下标。

**验收**　保留负下标、重复值和输入顺序。

## `PyramidFeatureHistogram::comparePyramidFeatureHistograms`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/pyramid_feature_matching.hpp#L52) · 推荐优化

箱内访问连续，层间差值只在归约后使用。

源码中的主要遍历范围为 `bin_i < pyramid_a->hist_levels[0].hist.size()`、`level_i < pyramid_a->nr_levels`、`bin_i < pyramid_a->hist_levels[level_i].hist.size()`。

**批量操作**　每层并行求对应箱最小值之和。

**验收**　保持层权和自相似归一，核对层数和形状校验。

## `Registration::getFitnessScore`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/registration.hpp#L136) · 推荐优化

两个 VectorXf 接收 Map 时拥有各自存储，可直接从较短公共区间加载并归约差值。

计算位置见[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/registration.hpp#L136)。

**批量操作**　从两个距离缓冲直接归约差值。

**验收**　较短长度、零长度行为与精度，单独比较仅改 Map 的基线。

## `registration::CorrespondenceRejectorDistance::getRemainingCorrespondences`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/src/correspondence_rejection_distance.cpp#L43) · 推荐优化

未绑定数据容器时直接读取记录即可判断。

源码中的遍历范围为 `original_correspondences`。

**批量操作**　同批比较距离并稳定压缩对应记录。

**验收**　严格小于最大距离，动态评分保留原调用。

## `registration::CorrespondenceRejectorMedianDistance::getRemainingCorrespondences`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/src/correspondence_rejection_median_distance.cpp#L43) · 推荐优化

求阈值之外有两次规则扫描，后一次输入距离已固定。

源码中的遍历范围为 `i < original_correspondences.size()`。

**批量操作**　批量整理评分并在阈值确定后压缩记录。

**验收**　中位数在副本上选且等号保留，可变裁剪按重排后的距离严格小于筛选，避免主动修正配对。

## `registration::CorrespondenceRejectorOneToOne::getRemainingCorrespondences`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/src/correspondence_rejection_one_to_one.cpp#L44) · 推荐优化

同一匹配号成组，比较相邻项并携带块末状态即可。

源码中的遍历范围为 `input`。

**批量操作**　排序后并行识别不同匹配号的首条有效记录。

**验收**　保留排序规则，跳过负号，核对跨块重复组。

## `registration::CorrespondenceRejectorSurfaceNormal::getRemainingCorrespondences`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/src/correspondence_rejection_surface_normal.cpp#L43) · 暂缓优化

实际数据容器经虚接口分派，不能假定任意评分等于点积。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/src/correspondence_rejection_surface_normal.cpp#L43)中的 `const auto& original_correspondence : original_correspondences` 核对批量边界。

**批量操作**　按配对索引批读法向并判断评分。

**复筛**　检查是否可识别标准容器，能验证同一打分公式就试，否则保留回调。

## `registration::CorrespondenceRejectorVarTrimmed::getRemainingCorrespondences`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/src/correspondence_rejection_var_trimmed.cpp#L43) · 推荐优化

无数据容器时可直接抽取距离，选位后按已改写的距离表比较并收集原对应。

源码中的遍历范围为 `i < original_correspondences.size()`。

**批量操作**　批量整理评分并在阈值确定后压缩记录。

optimizeInlierRatio 会原地排序，接着 nth_element 又可能重排。

比较的是此时的 dists[i]，通过后写 original_correspondences[i]，不得私自恢复原距离配对。

**相关计算**　[`registration::CorrespondenceRejectorVarTrimmed::optimizeInlierRatio`](correspondence.md#registrationcorrespondencerejectorvartrimmedoptimizeinlierratio)。

**验收**　中位数在副本上选且等号保留，可变裁剪按重排后的距离严格小于筛选，避免主动修正配对。

## `registration::CorrespondenceRejectorVarTrimmed::optimizeInlierRatio`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/src/correspondence_rejection_var_trimmed.cpp#L81) · 推荐优化

排序后多个具名动态数组承接中间值，分块求目标可减少写回和重读，保留最先达到最小值的位置。

**批量操作**　融合比例、幂次缩放及目标最小值定位。

FRMS 使用 lower_sum 加当前位置的值，没有对截取段做前缀和。

最小位置回算比例时用 min_index + min_el，保留幂、截断和首个并列项。

**验收**　排序仍原地执行，保留 lower_sum 加当前元素的公式及首个最小下标，pow 先逐项执行。

## 本页定义

`registration/include/pcl/registration/default_convergence_criteria.h`

- [`inline double pcl::registration::DefaultConvergenceCriteria::calculateMSE(const pcl::Correspondences& correspondences) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/default_convergence_criteria.h#L261)，代表函数。

`registration/include/pcl/registration/impl/correspondence_rejection_poly.hpp`

- [`template <typename SourceT, typename TargetT> void pcl::registration::CorrespondenceRejectorPoly<SourceT, TargetT>::getRemainingCorrespondences( const pcl::Correspondences& original_correspondences, pcl::Correspondences& remaining_correspondences)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/correspondence_rejection_poly.hpp#L47)，代表函数。
- [`template <typename SourceT, typename TargetT> int pcl::registration::CorrespondenceRejectorPoly<SourceT, TargetT>::findThresholdOtsu( const std::vector<int>& histogram)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/correspondence_rejection_poly.hpp#L176)，代表函数。

`registration/include/pcl/registration/impl/correspondence_types.hpp`

- [`inline void pcl::registration::getCorDistMeanStd(const pcl::Correspondences& correspondences, double& mean, double& stddev)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/correspondence_types.hpp#L50)，代表函数。
- [`inline void pcl::registration::getQueryIndices(const pcl::Correspondences& correspondences, pcl::Indices& indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/correspondence_types.hpp#L70)，代表函数。
- [`inline void pcl::registration::getMatchIndices(const pcl::Correspondences& correspondences, pcl::Indices& indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/correspondence_types.hpp#L78)，代表函数。

`registration/include/pcl/registration/impl/pyramid_feature_matching.hpp`

- [`template <typename PointFeature> float pcl::PyramidFeatureHistogram<PointFeature>::comparePyramidFeatureHistograms( const PyramidFeatureHistogramPtr& pyramid_a, const PyramidFeatureHistogramPtr& pyramid_b)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/pyramid_feature_matching.hpp#L52)，代表函数。

`registration/include/pcl/registration/impl/registration.hpp`

- [`template <typename PointSource, typename PointTarget, typename Scalar> inline double pcl::Registration<PointSource, PointTarget, Scalar>::getFitnessScore( const std::vector<float>& distances_a, const std::vector<float>& distances_b)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/registration.hpp#L136)，代表函数。

`registration/src/correspondence_rejection_distance.cpp`

- [`void pcl::registration::CorrespondenceRejectorDistance::getRemainingCorrespondences( const pcl::Correspondences& original_correspondences, pcl::Correspondences& remaining_correspondences)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/src/correspondence_rejection_distance.cpp#L43)，代表函数。

`registration/src/correspondence_rejection_median_distance.cpp`

- [`void pcl::registration::CorrespondenceRejectorMedianDistance::getRemainingCorrespondences( const pcl::Correspondences& original_correspondences, pcl::Correspondences& remaining_correspondences)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/src/correspondence_rejection_median_distance.cpp#L43)，代表函数。

`registration/src/correspondence_rejection_one_to_one.cpp`

- [`void pcl::registration::CorrespondenceRejectorOneToOne::getRemainingCorrespondences( const pcl::Correspondences& original_correspondences, pcl::Correspondences& remaining_correspondences)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/src/correspondence_rejection_one_to_one.cpp#L44)，代表函数。

`registration/src/correspondence_rejection_surface_normal.cpp`

- [`void pcl::registration::CorrespondenceRejectorSurfaceNormal::getRemainingCorrespondences( const pcl::Correspondences& original_correspondences, pcl::Correspondences& remaining_correspondences)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/src/correspondence_rejection_surface_normal.cpp#L43)，代表函数。

`registration/src/correspondence_rejection_var_trimmed.cpp`

- [`void pcl::registration::CorrespondenceRejectorVarTrimmed::getRemainingCorrespondences( const pcl::Correspondences& original_correspondences, pcl::Correspondences& remaining_correspondences)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/src/correspondence_rejection_var_trimmed.cpp#L43)，代表函数。
- [`float pcl::registration::CorrespondenceRejectorVarTrimmed::optimizeInlierRatio( std::vector<double>& dists) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/src/correspondence_rejection_var_trimmed.cpp#L81)，代表函数。
