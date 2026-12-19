# 邻域结果与离群点

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

邻居搜索和索引构建照旧，单独检查搜索之后的连续数组。

对照近邻不足、搜索失败、重复邻居、负向选择及有效分母。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `BilateralFilter::computePointWeight`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/bilateral.hpp#L48) · 暂缓优化

邻点间接读取且逐项指数运算可能主导。

源码中的遍历范围为 `n_id < indices.size()`。

**批量操作**　并行算邻点高斯权重与加权和。

**复筛**　记录搜索实际返回长度，核对指数区间和向量误差，比较聚集与加权节省。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `filters::GaussianKernel::operator()`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution_3d.hpp#L107) · 暂缓优化

邻点间接读取且逐项指数运算可能主导。

源码中的遍历范围为 `idx_it != indices.end()`。

**批量操作**　并行算邻点高斯权重与加权和。

**复筛**　记录搜索实际返回长度，核对指数区间和向量误差，比较聚集与加权节省。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `filters::GaussianKernelRGB::operator()`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution_3d.hpp#L136) · 暂缓优化

邻点间接读取且逐项指数运算可能主导。

源码中的遍历范围为 `idx_it != indices.end()`。

**批量操作**　并行算邻点高斯权重与加权和。

**复筛**　记录搜索实际返回长度，核对指数区间和向量误差，比较聚集与加权节省。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `NormalRefinement::applyFilter`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/normal_refinement.hpp#L47) · 暂缓优化

每轮收敛依赖前轮，逐点 refineNormal 的成功标志必须与向量结果对齐。

遍历范围见 `i < max_iterations_`、`j < size`。

批量累计新旧法线点积和有效数。

每轮收敛依赖前轮，逐点 refineNormal 的成功标志必须与向量结果对齐。

**批量操作**　批量累计新旧法线点积和有效数。

**复筛**　对照暂存有效标记后第二遍归约的代价。

能合并写回且净受益则做，额外扫描占优则关闭。

对照项包括失败邻域、全无效及收敛轮数。

## `RadiusOutlierRemoval::applyFilterIndices`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/radius_outlier_removal.hpp#L48) · 推荐优化

稠密与非稠密搜索都已生成连续字节标志，收尾无需再查询。

源码中的主要遍历范围为 `i < static_cast<ptrdiff_t>(indices_->size())`、`i < static_cast<index_t>(to_keep.size())`。

稠密路径取 K 近邻并检查末个平方距离，另一条路径先验 XYZ 再查限额半径邻居，两者汇合前不改变检索策略。

**批量操作**　分块读取 to_keep 并压缩两组原下标。

**验收**　核对恰好最少邻居数、移除开关与返回顺序。

## `StatisticalOutlierRemoval::applyFilterIndices`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/statistical_outlier_removal.hpp#L47) · 推荐优化

跳过自身后的邻距和全局距离数组均已物化。

源码中的主要遍历范围为 `iii < static_cast<int>(indices_->size())`、`k < nn_dists.size()`、`distances`。

非有限点或失败项以零占位，统计分母仍用 valid_distances，正选排除大于门槛者，反选排除小于等于者。

**批量操作**　批量开方邻距、归约统计并二次筛选。

**验收**　先做连续全局求和及平方和，再按阈值分流，局部只对长邻居表开方，保留失败占位与有效数。

## `refineNormal`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/normal_refinement.h#L86) · 暂缓优化

每个查询的可用法线数和聚集成本未知。

源码中的遍历范围为 `i < k_indices.size()`。

**批量操作**　批量检查法线并累加有效邻居。

**复筛**　统计有效邻接长度和局部性，比较按序归约与地址整理成本。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `RadiusOutlierRemoval<pcl::PCLPointCloud2>::applyFilter(PCLPointCloud2)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/radius_outlier_removal.cpp#L47) · 暂缓优化

字节云重载边查询边写结果，没有模板版本的整段 to_keep 缓冲。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/radius_outlier_removal.cpp#L47)中的 `cp < static_cast<int>(indices_->size())` 核对批量边界。

逐点查询之后立即决定输出。

与模板版独立的末扫不同，批量压缩需要额外暂存。

**批量操作**　搜索后将邻居数或已标记结果分批筛出。

**相关计算**　[`RadiusOutlierRemoval::applyFilterIndices`](neighbors.md#radiusoutlierremovalapplyfilterindices)。

**复筛**　检查搜索器能否直接给出成批结果，能且批次足够才试，若必须另存整段结果则停。

## `RadiusOutlierRemoval<pcl::PCLPointCloud2>::applyFilter(Indices)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/radius_outlier_removal.cpp#L152) · 暂缓优化

字节云重载边查询边写结果，没有模板版本的整段 to_keep 缓冲。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/radius_outlier_removal.cpp#L152)中的 `const auto idx : *indices_` 核对批量边界。

逐点查询之后立即决定输出。

与模板版独立的末扫不同，批量压缩需要额外暂存。

**批量操作**　搜索后将邻居数或已标记结果分批筛出。

**相关计算**　[`RadiusOutlierRemoval::applyFilterIndices`](neighbors.md#radiusoutlierremovalapplyfilterindices)。

**复筛**　检查搜索器能否直接给出成批结果，能且批次足够才试，若必须另存整段结果则停。

## `StatisticalOutlierRemoval::applyFilter(PCLPointCloud2 &output)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/statistical_outlier_removal.cpp#L45) · 推荐优化

消息输出有独立缓冲和移除表准备，统计后可分块比较距离并按点步长复制。

源码中的遍历范围为 `cp < static_cast<int>(indices_->size())`。

**批量操作**　按统计阈值批量筛选距离并搬移输出。

**相关计算**　[`StatisticalOutlierRemoval::generateStatistics`](neighbors.md#statisticaloutlierremovalgeneratestatistics)。

**验收**　对照组织化填 NaN 和紧凑复制、行步长、稠密标志及正反选。

此重载预先按输入数据字节数扩展移除表，开启提取时写位置 cp，末尾按实际写入数收缩，关闭时长度为零。

## `StatisticalOutlierRemoval::applyFilter(Indices& indices)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/statistical_outlier_removal.cpp#L137) · 暂缓优化

公开索引入口未保证两张输出表写前有效，移除表末尾又按保留数调整，通用双输出对照尚未成立。

**批量操作**　按距离批量比较，按输入顺序压缩保留和可选移除下标。

[消息云公开入口](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/filter_indices.cpp#L48)调用 [initCompute](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/pcl_base.cpp#L102)，仅准备输入下标 `indices_`，随后直接分派给此重载。

[构造时](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/filter.h#L200)内部移除表为空，提取默认关闭。

[现有测试](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/test/filters/test_filters.cpp#L1990)调用消息云输出，不能证明索引输出安全。

设输入长度为 N，实际保留 K、移除 R，K + R = N。

统计成功后按 `cp` 读取距离，正常模式移除 `d > T`，反选移除 `d <= T`。

两者分别比较，遇 NaN 都不移除。

两路均写 `(*indices_)[cp]`，保留子集顺序和重复号。

**写入前**　[循环](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/statistical_outlier_removal.cpp#L164)要求外部 `indices.size() >= K`，开启提取还要 `removed_indices_->size() >= R`，仅 reserve 不够。

合法 XYZ、非零倍数、有效索引、足量有效近邻下，用不别名且已 resize 到 N 的输出，关闭提取可安全对照正反选。

开启时新对象只有 R 为零才无需写空移除表。

可先用等距点使正常模式全保留，令移除表在收尾扩至 N，再用同一对象对照不超过 N 项的混合输入，每次重查两表有效长度。

该准备不能保证任意调用安全。

**结束后**　正常完成时两表都 resize 到 K，开关关闭也如此。

开启时只写 R 个移除下标，R 大于 K 会截断，小于 K 时尾部可能留旧值或扩展补零。

关闭时没有移除写入，仍要检查历史内容和长度。

字段缺失或倍数为零只清外部输出，初始化失败直接返回。

**相关计算**　[`StatisticalOutlierRemoval::generateStatistics`](neighbors.md#statisticaloutlierremovalgeneratestatistics)。

**复筛**　先在公开调用前记录两表 size，在每次写入前检查游标，长度不足就停止，不能以越界结果作对照。

正常和反选各用保留多、移除多、两者相等及门限等号样本，交叉检查开关与重复调用。

若可锁定有定义的调用范围和可复现的两表内容，或上游先明确并修复约定，再对该范围试做。

若只能依赖越界或无约定的历史尾值，停止双输出优化，另报接口问题。

## `StatisticalOutlierRemoval::generateStatistics`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/statistical_outlier_removal.cpp#L185) · 推荐优化

两种消息输出均复用同一统计过程。

源码中的主要遍历范围为 `cp < indices_->size()`、`k < nn_dists.size()`、`distances`。

**批量操作**　从邻距生成均值并归约全局距离统计量。

**验收**　保留搜索调用与第零邻点处理，检查有效数小于二的结果和方差。

## 本页定义

`filters/include/pcl/filters/impl/bilateral.hpp`

- [`template <typename PointT> double pcl::BilateralFilter<PointT>::computePointWeight (const int pid, const Indices &indices, const std::vector<float> &distances)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/bilateral.hpp#L48)，代表函数。

`filters/include/pcl/filters/impl/convolution_3d.hpp`

- [`template<typename PointInT, typename PointOutT> PointOutT pcl::filters::GaussianKernel<PointInT, PointOutT>::operator() (const Indices& indices, const std::vector<float>& distances)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution_3d.hpp#L107)，代表函数。
- [`template<typename PointInT, typename PointOutT> PointOutT pcl::filters::GaussianKernelRGB<PointInT, PointOutT>::operator() (const Indices& indices, const std::vector<float>& distances)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution_3d.hpp#L136)，代表函数。

`filters/include/pcl/filters/impl/normal_refinement.hpp`

- [`template <typename NormalT> void pcl::NormalRefinement<NormalT>::applyFilter (PointCloud &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/normal_refinement.hpp#L47)，代表函数。

`filters/include/pcl/filters/impl/radius_outlier_removal.hpp`

- [`template <typename PointT> void pcl::RadiusOutlierRemoval<PointT>::applyFilterIndices (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/radius_outlier_removal.hpp#L48)，代表函数。

`filters/include/pcl/filters/impl/statistical_outlier_removal.hpp`

- [`template <typename PointT> void pcl::StatisticalOutlierRemoval<PointT>::applyFilterIndices (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/statistical_outlier_removal.hpp#L47)，代表函数。

`filters/include/pcl/filters/normal_refinement.h`

- [`template <typename NormalT> inline bool pcl::refineNormal (const PointCloud<NormalT>& cloud, int index, const Indices& k_indices, const std::vector<float>& k_sqr_distances, NormalT& point)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/normal_refinement.h#L86)，代表函数。

`filters/include/pcl/filters/radius_outlier_removal.h`

- [`void pcl::RadiusOutlierRemoval::applyFilter (Indices &indices) override`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/radius_outlier_removal.h#L179)，参数适配或转发入口。

`filters/include/pcl/filters/statistical_outlier_removal.h`

- [`void pcl::StatisticalOutlierRemoval::applyFilter (Indices &indices) override`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/statistical_outlier_removal.h#L165)，参数适配或转发入口。

`filters/src/radius_outlier_removal.cpp`

- [`void pcl::RadiusOutlierRemoval<pcl::PCLPointCloud2>::applyFilter (PCLPointCloud2 &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/radius_outlier_removal.cpp#L47)，代表函数。
- [`void pcl::RadiusOutlierRemoval<pcl::PCLPointCloud2>::applyFilter (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/radius_outlier_removal.cpp#L152)，代表函数。

`filters/src/statistical_outlier_removal.cpp`

- [`void pcl::StatisticalOutlierRemoval<pcl::PCLPointCloud2>::applyFilter (PCLPointCloud2 &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/statistical_outlier_removal.cpp#L45)，代表函数。
- [`void pcl::StatisticalOutlierRemoval<pcl::PCLPointCloud2>::applyFilter (Indices& indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/statistical_outlier_removal.cpp#L137)，代表函数。
- [`void pcl::StatisticalOutlierRemoval<pcl::PCLPointCloud2>::generateStatistics (double& mean, double& variance, double& stddev, std::vector<float>& distances)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/statistical_outlier_removal.cpp#L185)，代表函数。
