# 暂缓优化

本组共 18 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 暂缓原因 |
| --- | --- | --- | --- |
| [`experimental::advanced::FunctorFilter::applyFilter`](analysis/clip.md#experimentaladvancedfunctorfilterapplyfilter) | [`filters/include/pcl/filters/experimental/functor_filter.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/experimental/functor_filter.h#L87) | 对已知谓词分批量判断再压缩 | 用户函数或条件树可能有副作用或依赖短路次序。 |
| [`ApproximateVoxelGrid::applyFilter`](analysis/sampling.md#approximatevoxelgridapplyfilter) | [`filters/include/pcl/filters/impl/approximate_voxel_grid.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/approximate_voxel_grid.hpp#L65) | 批算网格坐标后按原序提交桶更新 | 哈希冲突、驱逐或树节点插入可能吞掉键生成节省。 |
| [`BilateralFilter::computePointWeight`](analysis/neighbors.md#bilateralfiltercomputepointweight) | [`filters/include/pcl/filters/impl/bilateral.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/bilateral.hpp#L48) | 并行算邻点高斯权重与加权和 | 邻点间接读取且逐项指数运算可能主导。 |
| [`ConditionalRemoval::applyFilter`](analysis/clip.md#conditionalremovalapplyfilter) | [`filters/include/pcl/filters/impl/conditional_removal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/conditional_removal.hpp#L624) | 对已知谓词分批量判断再压缩 | 用户函数或条件树可能有副作用或依赖短路次序。 |
| [`filters::GaussianKernel::operator()`](analysis/neighbors.md#filtersgaussiankerneloperator) | [`filters/include/pcl/filters/impl/convolution_3d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution_3d.hpp#L107) | 并行算邻点高斯权重与加权和 | 邻点间接读取且逐项指数运算可能主导。 |
| [`filters::GaussianKernelRGB::operator()`](analysis/neighbors.md#filtersgaussiankernelrgboperator) | [`filters/include/pcl/filters/impl/convolution_3d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution_3d.hpp#L136) | 并行算邻点高斯权重与加权和 | 邻点间接读取且逐项指数运算可能主导。 |
| [`ExtractIndices::applyFilterIndices`](analysis/complement.md#extractindicesapplyfilterindices) | [`filters/include/pcl/filters/impl/extract_indices.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/extract_indices.hpp#L117) | 分块比较已排序下标与连续编号并压缩差集 | 反选或请求移除表才需要补集，全集是连续整数，可用块内命中掩码代替逐号集合差。 |
| [`MedianFilter::applyFilter`](analysis/image.md#medianfilterapplyfilter) | [`filters/include/pcl/filters/impl/median_filter.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/median_filter.hpp#L45) | 对固定小窗口跨像素求中位深度 | 无效邻点改变参与排序的数量，固定比较网络覆盖程度未知。 |
| [`NormalRefinement::applyFilter`](analysis/neighbors.md#normalrefinementapplyfilter) | [`filters/include/pcl/filters/impl/normal_refinement.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/normal_refinement.hpp#L47) | 批量累计新旧法线点积和有效数 | 每轮收敛依赖前轮，逐点 refineNormal 的成功标志必须与向量结果对齐 |
| [`RandomSample::applyFilter（PointT）`](analysis/sampling.md#randomsampleapplyfilterpointt) | [`filters/include/pcl/filters/impl/random_sample.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/random_sample.hpp#L46) | 分块读取选中标志并收集补集 | 随机选取后可以压缩未选下标，但 added 是 vector<bool>，不能直接视为连续字节。 |
| [`UniformSampling::applyFilter`](analysis/sampling.md#uniformsamplingapplyfilter) | [`filters/include/pcl/filters/impl/uniform_sampling.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/uniform_sampling.hpp#L46) | 批算网格坐标后按原序提交桶更新 | 哈希冲突、驱逐或树节点插入可能吞掉键生成节省。 |
| [`VoxelGridCovariance::applyFilter`](analysis/sampling.md#voxelgridcovarianceapplyfilter) | [`filters/include/pcl/filters/impl/voxel_grid_covariance.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid_covariance.hpp#L52) | 批算网格坐标后按原序提交桶更新 | 哈希冲突、驱逐或树节点插入可能吞掉键生成节省。 |
| [`refineNormal`](analysis/neighbors.md#refinenormal) | [`filters/include/pcl/filters/normal_refinement.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/normal_refinement.h#L86) | 批量检查法线并累加有效邻居 | 每个查询的可用法线数和聚集成本未知。 |
| [`ExtractIndices<PCLPointCloud2>::applyFilter(Indices)`](analysis/complement.md#extractindicespclpointcloud2applyfilterindices) | [`filters/src/extract_indices.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/extract_indices.cpp#L146) | 分块比较已排序下标与连续编号并压缩差集 | 反选或请求移除表才需要补集，全集是连续整数，可用块内命中掩码代替逐号集合差。 |
| [`RadiusOutlierRemoval<pcl::PCLPointCloud2>::applyFilter(PCLPointCloud2)`](analysis/neighbors.md#radiusoutlierremovalpclpclpointcloud2applyfilterpclpointcloud2) | [`filters/src/radius_outlier_removal.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/radius_outlier_removal.cpp#L47) | 搜索后将邻居数或已标记结果分批筛出 | 字节云重载边查询边写结果，没有模板版本的整段 to_keep 缓冲。 |
| [`RadiusOutlierRemoval<pcl::PCLPointCloud2>::applyFilter(Indices)`](analysis/neighbors.md#radiusoutlierremovalpclpclpointcloud2applyfilterindices) | [`filters/src/radius_outlier_removal.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/radius_outlier_removal.cpp#L152) | 搜索后将邻居数或已标记结果分批筛出 | 字节云重载边查询边写结果，没有模板版本的整段 to_keep 缓冲。 |
| [`RandomSample::applyFilter（PCLPointCloud2）`](analysis/sampling.md#randomsampleapplyfilterpclpointcloud2) | [`filters/src/random_sample.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/random_sample.cpp#L99) | 分块读取选中标志并收集补集 | 随机选取后可以压缩未选下标，但 added 是 vector<bool>，不能直接视为连续字节。 |
| [`StatisticalOutlierRemoval::applyFilter(Indices& indices)`](analysis/neighbors.md#statisticaloutlierremovalapplyfilterindices-indices) | [`filters/src/statistical_outlier_removal.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/statistical_outlier_removal.cpp#L137) | 按距离批量比较，按输入顺序压缩保留和可选移除下标 | 公开索引入口未保证两张输出表写前有效，移除表末尾又按保留数调整，通用双输出对照尚未成立。 |

## 定义归属

### `experimental::advanced::FunctorFilter::applyFilter`

`filters/include/pcl/filters/experimental/functor_filter.h`

- 代表函数　[`void pcl::experimental::advanced::FunctorFilter::applyFilter(Indices& indices) override`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/experimental/functor_filter.h#L87)

### `ApproximateVoxelGrid::applyFilter`

`filters/include/pcl/filters/impl/approximate_voxel_grid.hpp`

- 代表函数　[`template <typename PointT> void pcl::ApproximateVoxelGrid<PointT>::applyFilter (PointCloud &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/approximate_voxel_grid.hpp#L65)

### `BilateralFilter::computePointWeight`

`filters/include/pcl/filters/impl/bilateral.hpp`

- 代表函数　[`template <typename PointT> double pcl::BilateralFilter<PointT>::computePointWeight (const int pid, const Indices &indices, const std::vector<float> &distances)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/bilateral.hpp#L48)

### `ConditionalRemoval::applyFilter`

`filters/include/pcl/filters/impl/conditional_removal.hpp`

- 代表函数　[`template <typename PointT> void pcl::ConditionalRemoval<PointT>::applyFilter (PointCloud &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/conditional_removal.hpp#L624)

### `filters::GaussianKernel::operator()`

`filters/include/pcl/filters/impl/convolution_3d.hpp`

- 代表函数　[`template<typename PointInT, typename PointOutT> PointOutT pcl::filters::GaussianKernel<PointInT, PointOutT>::operator() (const Indices& indices, const std::vector<float>& distances)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution_3d.hpp#L107)

### `filters::GaussianKernelRGB::operator()`

`filters/include/pcl/filters/impl/convolution_3d.hpp`

- 代表函数　[`template<typename PointInT, typename PointOutT> PointOutT pcl::filters::GaussianKernelRGB<PointInT, PointOutT>::operator() (const Indices& indices, const std::vector<float>& distances)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution_3d.hpp#L136)

### `ExtractIndices::applyFilterIndices`

`filters/include/pcl/filters/impl/extract_indices.hpp`

- 代表函数　[`template <typename PointT> void pcl::ExtractIndices<PointT>::applyFilterIndices (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/extract_indices.hpp#L117)

### `MedianFilter::applyFilter`

`filters/include/pcl/filters/impl/median_filter.hpp`

- 代表函数　[`template <typename PointT> void pcl::MedianFilter<PointT>::applyFilter (PointCloud &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/median_filter.hpp#L45)

### `NormalRefinement::applyFilter`

`filters/include/pcl/filters/impl/normal_refinement.hpp`

- 代表函数　[`template <typename NormalT> void pcl::NormalRefinement<NormalT>::applyFilter (PointCloud &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/normal_refinement.hpp#L47)

### `RandomSample::applyFilter（PointT）`

`filters/include/pcl/filters/impl/random_sample.hpp`

- 代表函数　[`template<typename PointT> void pcl::RandomSample<PointT>::applyFilter (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/random_sample.hpp#L46)

### `UniformSampling::applyFilter`

`filters/include/pcl/filters/impl/uniform_sampling.hpp`

- 代表函数　[`template <typename PointT> void pcl::UniformSampling<PointT>::applyFilter (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/uniform_sampling.hpp#L46)

### `VoxelGridCovariance::applyFilter`

`filters/include/pcl/filters/impl/voxel_grid_covariance.hpp`

- 代表函数　[`template<typename PointT> void pcl::VoxelGridCovariance<PointT>::applyFilter (PointCloud &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid_covariance.hpp#L52)

### `refineNormal`

`filters/include/pcl/filters/normal_refinement.h`

- 代表函数　[`template <typename NormalT> inline bool pcl::refineNormal (const PointCloud<NormalT>& cloud, int index, const Indices& k_indices, const std::vector<float>& k_sqr_distances, NormalT& point)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/normal_refinement.h#L86)

### `ExtractIndices<PCLPointCloud2>::applyFilter(Indices)`

`filters/src/extract_indices.cpp`

- 代表函数　[`void pcl::ExtractIndices<pcl::PCLPointCloud2>::applyFilter (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/extract_indices.cpp#L146)

### `RadiusOutlierRemoval<pcl::PCLPointCloud2>::applyFilter(PCLPointCloud2)`

`filters/src/radius_outlier_removal.cpp`

- 代表函数　[`void pcl::RadiusOutlierRemoval<pcl::PCLPointCloud2>::applyFilter (PCLPointCloud2 &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/radius_outlier_removal.cpp#L47)

### `RadiusOutlierRemoval<pcl::PCLPointCloud2>::applyFilter(Indices)`

`filters/src/radius_outlier_removal.cpp`

- 代表函数　[`void pcl::RadiusOutlierRemoval<pcl::PCLPointCloud2>::applyFilter (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/radius_outlier_removal.cpp#L152)

### `RandomSample::applyFilter（PCLPointCloud2）`

`filters/src/random_sample.cpp`

- 代表函数　[`void pcl::RandomSample<pcl::PCLPointCloud2>::applyFilter (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/random_sample.cpp#L99)

### `StatisticalOutlierRemoval::applyFilter(Indices& indices)`

`filters/src/statistical_outlier_removal.cpp`

- 代表函数　[`void pcl::StatisticalOutlierRemoval<pcl::PCLPointCloud2>::applyFilter (Indices& indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/statistical_outlier_removal.cpp#L137)
