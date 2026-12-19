# 局部直方图与描述子归一化

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

从描述子 compute 进入邻域或箱维循环，先保留搜索、索引顺序与直方图冲突更新。

逐箱比较空邻域、同箱碰撞、零距离及非默认分箱数。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `ShapeContext3DEstimation::computePoint`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/3dsc.hpp#L132) · 推荐优化

搜索、投票或变换给定输入后，数值数组上的独立计算仍可分块，终值按普通次序核对。

源码中的遍历范围为 `ne < neighb_cnt`。

**批量操作**　成批求邻距最小和最大值及描述子分量。

**验收**　保持最近下标并列的选择次序，保留邻域密度搜索、方向生成和冲突投票。

## `FPFHEstimation::computePointSPFHSignature`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/fpfh.hpp#L63) · 推荐优化

点对助手完成后，尺度换算、取整和边界裁剪可分块执行，冲突箱仍逐项提交。

源码中的遍历范围为 `indices`。

[默认分箱](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/fpfh.h#L201)为 11、11、11，[普通特征入口](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/fpfh.hpp#L237)和 [OMP 入口](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/fpfh_omp.hpp#L65)要分别核对检索和重映射后传入的列表。

增量固定为 100 / (indices.size() − 1)，跳过与中心同号的下标，三段分别向下取整和钳位，不能改用实际投票数重算增量。

**批量操作**　按点对批算特征对应的整数箱和截断。

**相关计算**　[`computePairFeatures`](pairs.md#computepairfeatures)。

**验收**　缓存查找与投票按原顺序提交，检查重复箱、有效对数及端点夹紧。

## `FPFHEstimation::weightPointSPFHSignature`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/fpfh.hpp#L109) · 推荐优化

单个距离倒数作用于同一行的所有箱，末尾三次 transform 也能成批缩放。

源码中的主要遍历范围为 `idx < indices.size()`、`f1_i < nr_bins_f1`、`f2_i < nr_bins_f2`、`f3_i < nr_bins_f3`。

[默认分箱](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/fpfh.h#L201)为 11、11、11，[普通特征入口](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/fpfh.hpp#L237)和 [OMP 入口](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/fpfh_omp.hpp#L65)要分别核对检索和重映射后传入的列表。

[加权用例](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/test/features/test_pfh_estimation.cpp#L347)给距离数组填入从零开始的递增数并直接校验若干箱值，行数来自[外部 PCD 文件](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/test/features/test_pfh_estimation.cpp#L527)，不能当成实际邻居数。

先试跨箱乘加，按原邻居次序更新同一箱，再独立验证三次 std::transform 的缩放，不能用同一归一系数覆盖三段。

**批量操作**　逐邻居并行加权三段箱值并归一化。

零段和保持零因子并照常执行末尾缩放。

分别测三段加权、三段变换和完整调用，禁止先倒置整个输入矩阵再只计主体。

**验收**　跳过零距离，MatrixXf 默认列主序须跨步取行，保留 float 累计箱、double 分段和及非零时按 100 缩放。

## `FPFHEstimation::computeFeature`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/fpfh.hpp#L237) · 暂缓优化

查询成本之外能省多少取决于邻接表长度与查表局部性。

源码中的主要遍历范围为 `idx < indices_->size()`、`d < fpfh_histogram_.size()`、`nn_indices`。

**批量操作**　批量重映射搜索返回的邻居编号。

**相关计算**　[`FPFHEstimation::weightPointSPFHSignature`](histogram.md#fpfhestimationweightpointspfhsignature)、[`FPFHEstimation::computePointSPFHSignature`](histogram.md#fpfhestimationcomputepointspfhsignature)。

**复筛**　排除共享 SPFH 及加权耗时，统计有效重映射长度并比较聚集成本。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `FPFHEstimationOMP::computeFeature`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/fpfh_omp.hpp#L65) · 暂缓优化

查询成本之外能省多少取决于邻接表长度与查表局部性。

源码中的主要遍历范围为 `idx < indices_->size()`、`i < static_cast<std::ptrdiff_t>(spfh_indices_vec.size())`、`idx < static_cast<std::ptrdiff_t>(indices_->size())`、`d < nr_bins`、`nn_indices`。

**批量操作**　批量重映射搜索返回的邻居编号。

**相关计算**　[`FPFHEstimation::weightPointSPFHSignature`](histogram.md#fpfhestimationweightpointspfhsignature)、[`FPFHEstimation::computePointSPFHSignature`](histogram.md#fpfhestimationcomputepointspfhsignature)。

**复筛**　排除共享 SPFH 及加权耗时，统计有效重映射长度并比较聚集成本。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `GFPFHEstimation::computeDistanceHistogram`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/gfpfh.hpp#L195) · 推荐优化

搜索、投票或变换给定输入后，数值数组上的独立计算仍可分块，终值按普通次序核对。

源码中的遍历范围为 `distances`。

**批量操作**　先并行求距离范围再量化箱号。

**验收**　上端截到末箱，重复箱按序更新，常值范围沿用原路径。

## `GFPFHEstimation::computeMeanHistogram`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/gfpfh.hpp#L222) · 推荐优化

同维分量可同步相加或取小，维度由输入直方图决定。

源码中的主要遍历范围为 `histograms`、`j < histogram.size()`、`mean_histogram`。

**批量操作**　按直方图维度求均值或交集分数。

**验收**　保持归约顺序和长度分母，外层仅分发距离时复用内层实现。

## `GFPFHEstimation::computeHIKDistance`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/gfpfh.hpp#L238) · 推荐优化

同维分量可同步相加或取小，维度由输入直方图决定。

源码中的遍历范围为 `i < histogram.size()`。

**批量操作**　按直方图维度求均值或交集分数。

**验收**　保持归约顺序和长度分母，外层仅分发距离时复用内层实现。

## `GFPFHEstimation::getDominantLabel`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/gfpfh.hpp#L253) · 推荐优化

搜索、投票或变换给定输入后，数值数组上的独立计算仍可分块，终值按普通次序核对。

源码中的遍历范围为 `indices`。

**批量操作**　投票结束后批量寻找最大计数标签。

**验收**　保留计票，等频时取第一个，包含空标签槽。

## `GRSDEstimation::computeFeature`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/grsd.hpp#L64) · 推荐优化

RSD 之后 transform 的分类规则固定，与后续邻接计票分离。

源码中的主要遍历范围为 `idx < cloud_downsampled->size()`、`neighbors`、`i < NR_CLASS + 1`、`j < NR_CLASS + 1`。

**批量操作**　成批比较两个半径并生成简单类型。

**验收**　核对各门槛及类型编号，保留体素邻接更新。

## `IntensitySpinEstimation::computeIntensitySpinImage`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/intensity_spin.hpp#L47) · 推荐优化

搜索、投票或变换给定输入后，数值数组上的独立计算仍可分块，终值按普通次序核对。

源码中的主要遍历范围为 `idx < k`、`i_idx <= i_idx_max`、`d_idx <= d_idx_max`。

**批量操作**　归约邻点强度范围并批量生成距离及强度箱坐标。

**验收**　平滑开关分别测试，保留同箱写入次序、常值强度和指数计算。

## `MultiscaleFeaturePersistence::calculateMeanFeature`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/multiscale_feature_persistence.hpp#L134) · 推荐优化

同一尺度内均值或阈值对所有描述子固定。

源码中的主要遍历范围为 `features_at_scale_vectorized_`、`scale`。

**批量操作**　沿特征维度累计均值或按尺度筛选偏差。

**验收**　距离函数复用 common，保留标准差定义、尺度边界和索引顺序。

## `MultiscaleFeaturePersistence::extractUniqueFeatures`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/multiscale_feature_persistence.hpp#L160) · 推荐优化

同一尺度内均值或阈值对所有描述子固定。

源码中的主要遍历范围为 `features_at_scale_vectorized_`、`scale_i < features_at_scale_vectorized_.size()`、`features_at_scale_vectorized_[scale_i]`、`point_i < features_at_scale_vectorized_[scale_i].size()`。

**批量操作**　沿特征维度累计均值或按尺度筛选偏差。

**相关计算**　[`L1_Norm`](../../common/analysis/norms.md#l1_norm)、[`L2_Norm_SQR`](../../common/analysis/norms.md#l2_norm_sqr)。

**验收**　距离函数复用 common，保留标准差定义、尺度边界和索引顺序。

## `PFHEstimation::computePointPFHSignature`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/pfh.hpp#L60) · 推荐优化

关闭缓存时点对序列可直接按块量化，保持原序更新重复箱，开缓存时保留查找与淘汰。

源码中的主要遍历范围为 `i_idx < indices.size()`、`j_idx < i_idx`、`f_index_`。

**批量操作**　按点对批算特征对应的整数箱和截断。

**相关计算**　[`computePairFeatures`](pairs.md#computepairfeatures)。

**验收**　缓存查找与投票按原顺序提交，检查重复箱、有效对数及端点夹紧。

## `PFHRGBEstimation::computePointPFHRGBSignature`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/pfhrgb.hpp#L63) · 推荐优化

点对助手完成后，尺度换算、取整和边界裁剪可分块执行，冲突箱仍逐项提交。

源码中的主要遍历范围为 `indices`、`i < 3`、`i < 7`、`f_index_`、`d < 3`。

**批量操作**　按点对批算特征对应的整数箱和截断。

**相关计算**　[`computeRGBPairFeatures`](pairs.md#computergbpairfeatures)。

**验收**　缓存查找与投票按原顺序提交，检查重复箱、有效对数及端点夹紧。

## `ROPSEstimation::computeFeature`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rops_estimation.hpp#L132) · 推荐优化

搜索、投票或变换给定输入后，数值数组上的独立计算仍可分块，终值按普通次序核对。

源码中的主要遍历范围为 `*indices_`、`axes`、`i_proj < 3`、`theta < 90.0f`、`i_dim < feature_size`。

**批量操作**　批量求描述子绝对值和并归一化。

**相关计算**　[`ROPSEstimation::transformCloud`](moments.md#ropsestimationtransformcloud)、[`ROPSEstimation::rotateCloud`](moments.md#ropsestimationrotatecloud)。

**验收**　保留三角面查找和逐轴投影，验证近零范数与各维顺序。

## `SHOTEstimationBase::createBinDistanceShape`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/shot.hpp#L175) · 推荐优化

一个局部方向供全部邻居共用，有限检查和截断可合并。

源码中的遍历范围为 `i_idx < indices.size()`。

**批量操作**　以局部轴点乘邻居法向并换算箱位置。

**验收**　余弦限制在正负一，核对 NaN 槽位及计数。

## `SHOTEstimationBase::normalizeHistogram`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/shot.hpp#L219) · 推荐优化

连续描述子由同一范数归一，两个扫描都可跨箱执行。

源码中的遍历范围为 `j < desc_length`。

**批量操作**　成批求描述子平方和并在第二遍缩放。

**验收**　检查 double 累加、转回 float 的位置及零范数结果。

## `VFHEstimation::computePointSPFHSignature`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/vfh.hpp#L91) · 推荐优化

点对助手完成后，尺度换算、取整和边界裁剪可分块执行，冲突箱仍逐项提交。

源码中的主要遍历范围为 `i < 4`、`indices`、`i < 3`。

**批量操作**　按点对批算特征对应的整数箱和截断。

**相关计算**　[`computePairFeatures`](pairs.md#computepairfeatures)。

**验收**　缓存查找与投票按原顺序提交，检查重复箱、有效对数及端点夹紧。

## `Narf::extractFromRangeImageWithBestRotation`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L249) · 暂缓优化

方向抑制后可能只剩一两项。

**批量操作**　从方向强度中分块选首个最大值。

**复筛**　记录 getRotations 输出数量并测归约相对方向构造及重新提取描述子的开销。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## 本页定义

`features/include/pcl/features/impl/3dsc.hpp`

- [`template <typename PointInT, typename PointNT, typename PointOutT> bool pcl::ShapeContext3DEstimation<PointInT, PointNT, PointOutT>::computePoint ( std::size_t index, const pcl::PointCloud<PointNT> &normals, float rf[9], std::vector<float> &desc)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/3dsc.hpp#L132)，代表函数。

`features/include/pcl/features/impl/fpfh.hpp`

- [`template <typename PointInT, typename PointNT, typename PointOutT> void pcl::FPFHEstimation<PointInT, PointNT, PointOutT>::computePointSPFHSignature ( const pcl::PointCloud<PointInT> &cloud, const pcl::PointCloud<PointNT> &normals, pcl::index_t p_idx, int row, const pcl::Indices &indices, Eigen::MatrixXf &hist_f1, Eigen::MatrixXf &hist_f2, Eigen::MatrixXf &hist_f3)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/fpfh.hpp#L63)，代表函数。
- [`template <typename PointInT, typename PointNT, typename PointOutT> void pcl::FPFHEstimation<PointInT, PointNT, PointOutT>::weightPointSPFHSignature ( const Eigen::MatrixXf &hist_f1, const Eigen::MatrixXf &hist_f2, const Eigen::MatrixXf &hist_f3, const pcl::Indices &indices, const std::vector<float> &dists, Eigen::VectorXf &fpfh_histogram)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/fpfh.hpp#L109)，代表函数。
- [`template <typename PointInT, typename PointNT, typename PointOutT> void pcl::FPFHEstimation<PointInT, PointNT, PointOutT>::computeFeature (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/fpfh.hpp#L237)，代表函数。

`features/include/pcl/features/impl/fpfh_omp.hpp`

- [`template <typename PointInT, typename PointNT, typename PointOutT> void pcl::FPFHEstimationOMP<PointInT, PointNT, PointOutT>::computeFeature (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/fpfh_omp.hpp#L65)，代表函数。

`features/include/pcl/features/impl/gfpfh.hpp`

- [`template <typename PointInT, typename PointNT, typename PointOutT> void pcl::GFPFHEstimation<PointInT, PointNT, PointOutT>::computeDistancesToMean (const std::vector< std::vector<int> >& transition_histograms, std::vector<float>& distances)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/gfpfh.hpp#L178)，遍历直方图调用距离计算。
- [`template <typename PointInT, typename PointNT, typename PointOutT> void pcl::GFPFHEstimation<PointInT, PointNT, PointOutT>::computeDistanceHistogram (const std::vector<float>& distances, std::vector<float>& histogram)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/gfpfh.hpp#L195)，代表函数。
- [`template <typename PointInT, typename PointNT, typename PointOutT> void pcl::GFPFHEstimation<PointInT, PointNT, PointOutT>::computeMeanHistogram (const std::vector< std::vector<int> >& histograms, std::vector<float>& mean_histogram)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/gfpfh.hpp#L222)，代表函数。
- [`template <typename PointInT, typename PointNT, typename PointOutT> float pcl::GFPFHEstimation<PointInT, PointNT, PointOutT>::computeHIKDistance (const std::vector<int>& histogram, const std::vector<float>& mean_histogram)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/gfpfh.hpp#L238)，代表函数。
- [`template <typename PointInT, typename PointNT, typename PointOutT> std::uint32_t pcl::GFPFHEstimation<PointInT, PointNT, PointOutT>::getDominantLabel (const pcl::Indices& indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/gfpfh.hpp#L253)，代表函数。

`features/include/pcl/features/impl/grsd.hpp`

- [`template <typename PointInT, typename PointNT, typename PointOutT> void pcl::GRSDEstimation<PointInT, PointNT, PointOutT>::computeFeature (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/grsd.hpp#L64)，代表函数。

`features/include/pcl/features/impl/intensity_spin.hpp`

- [`template <typename PointInT, typename PointOutT> void pcl::IntensitySpinEstimation<PointInT, PointOutT>::computeIntensitySpinImage ( const PointCloudIn &cloud, float radius, float sigma, int k, const pcl::Indices &indices, const std::vector<float> &squared_distances, Eigen::MatrixXf &intensity_spin_image)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/intensity_spin.hpp#L47)，代表函数。

`features/include/pcl/features/impl/multiscale_feature_persistence.hpp`

- [`template <typename PointSource, typename PointFeature> void pcl::MultiscaleFeaturePersistence<PointSource, PointFeature>::calculateMeanFeature ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/multiscale_feature_persistence.hpp#L134)，代表函数。
- [`template <typename PointSource, typename PointFeature> void pcl::MultiscaleFeaturePersistence<PointSource, PointFeature>::extractUniqueFeatures ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/multiscale_feature_persistence.hpp#L160)，代表函数。

`features/include/pcl/features/impl/pfh.hpp`

- [`template <typename PointInT, typename PointNT, typename PointOutT> void pcl::PFHEstimation<PointInT, PointNT, PointOutT>::computePointPFHSignature ( const pcl::PointCloud<PointInT> &cloud, const pcl::PointCloud<PointNT> &normals, const pcl::Indices &indices, int nr_split, Eigen::VectorXf &pfh_histogram)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/pfh.hpp#L60)，代表函数。

`features/include/pcl/features/impl/pfhrgb.hpp`

- [`template <typename PointInT, typename PointNT, typename PointOutT> void pcl::PFHRGBEstimation<PointInT, PointNT, PointOutT>::computePointPFHRGBSignature ( const pcl::PointCloud<PointInT> &cloud, const pcl::PointCloud<PointNT> &normals, const pcl::Indices &indices, int nr_split, Eigen::VectorXf &pfhrgb_histogram)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/pfhrgb.hpp#L63)，代表函数。

`features/include/pcl/features/impl/rops_estimation.hpp`

- [`template <typename PointInT, typename PointOutT> void pcl::ROPSEstimation <PointInT, PointOutT>::computeFeature (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rops_estimation.hpp#L132)，代表函数。

`features/include/pcl/features/impl/shot.hpp`

- [`template <typename PointInT, typename PointNT, typename PointOutT, typename PointRFT> void pcl::SHOTEstimationBase<PointInT, PointNT, PointOutT, PointRFT>::createBinDistanceShape ( int index, const pcl::Indices &indices, std::vector<double> &bin_distance_shape)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/shot.hpp#L175)，代表函数。
- [`template <typename PointInT, typename PointNT, typename PointOutT, typename PointRFT> void pcl::SHOTEstimationBase<PointInT, PointNT, PointOutT, PointRFT>::normalizeHistogram ( Eigen::VectorXf &shot, int desc_length)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/shot.hpp#L219)，代表函数。

`features/include/pcl/features/impl/vfh.hpp`

- [`template<typename PointInT, typename PointNT, typename PointOutT> void pcl::VFHEstimation<PointInT, PointNT, PointOutT>::computePointSPFHSignature (const Eigen::Vector4f &centroid_p, const Eigen::Vector4f &centroid_n, const pcl::PointCloud<PointInT> &cloud, const pcl::PointCloud<PointNT> &normals, const pcl::Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/vfh.hpp#L91)，代表函数。

`features/src/narf.cpp`

- [`bool pcl::Narf::extractFromRangeImageWithBestRotation (const RangeImage& range_image, const Eigen::Vector3f& interest_point, int descriptor_size, float support_size)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L249)，代表函数。
