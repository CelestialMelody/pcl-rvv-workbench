# 采样与网格编码

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

按一轮或一个网格固定的参数批量生成距离、矩阵列或体素键，保留跨轮状态。

比较所选原下标、排序前键值、最终点数及重复点的处理。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `ApproximateVoxelGrid::applyFilter`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/approximate_voxel_grid.hpp#L65) · 暂缓优化

哈希冲突、驱逐或树节点插入可能吞掉键生成节省。

源码中的主要遍历范围为 `i < histsize_`、`*input_`。

**批量操作**　批算网格坐标后按原序提交桶更新。

**复筛**　对照真实桶冲突和更新顺序，测一块键计算与暂存加顺序提交的成本。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `CovarianceSampling::initCompute`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/covariance_sampling.hpp#L49) · 推荐优化

三遍访问在各自的公共尺度确定后可并行。

源码中的主要遍历范围为 `p_i < indices_->size()`、`scaled_points_`。

**批量操作**　归约索引点质心、偏移长度及归一化坐标。

**验收**　平均范数为零时保持原行为，核对中间 scaled_points_ 与采样输出。

## `CovarianceSampling::computeCovarianceMatrix`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/covariance_sampling.hpp#L108) · 推荐优化

固定六行的矩阵可按多个点同时填列。

源码中的遍历范围为 `p_i < scaled_points_.size()`。

**批量操作**　批量形成缩放点与法向的叉积及矩阵列。

**相关计算**　[`CovarianceSampling::initCompute`](sampling.md#covariancesamplinginitcompute)。

**验收**　后续矩阵乘法沿用 Eigen，核对完整六阶矩阵。

## `CovarianceSampling::applyFilter`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/covariance_sampling.hpp#L130) · 推荐优化

按轴排序前各点投影独立，选样迭代保序，末尾可按样本位置批量映回原索引。

源码中的主要遍历范围为 `p_i < candidate_indices.size()`、`i < 6`、`sample_i < num_samples_`、`point_sampled [L[min_t_i].front().first]`、`sampled_indices`。

**批量操作**　批算六维候选向量和各轴投影并映回原下标。

**相关计算**　[`CovarianceSampling::computeCovarianceMatrix`](sampling.md#covariancesamplingcomputecovariancematrix)。

**验收**　保留各轴排序、逐轮选点和权重反馈，核对并列及最终双重下标。

## `FarthestPointSampling::applyFilter`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/farthest_point_sampling.hpp#L20) · 推荐优化

随机性只决定首点，轮内基点固定且距离数组连续。

源码中的主要遍历范围为 `j < sample_size_`、`i < static_cast<std::ptrdiff_t>(size)`、`k < distances_to_selected_points.size()`。

[最远点用例](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/test/filters/test_farthest_point_sampling.cpp#L22)构造 10 点，先采一个，再用同一种子采 9 个，检查数量和后续顺序，未覆盖长数组或移除表。

整取时直接复制，下标数不足时报错，首点取自随机分布，随后每轮只依赖前一轮的获胜位置。

**批量操作**　每轮更新最小距离、定位最远点并整理余项。

选中位置用 −1 标记。

每轮先按点更新最小距离，再按严格大于保留首个最大者，最后仅在请求移除表时按原下标次序收集未标位置。

固定首点，专门构造跨块等距和乱序子集，比较整条选点序列与补集。

**验收**　跳过负一哨兵，保留距离开方和严格大于的首胜规则，轮末标记后再继续，最后按非负一掩码收集移除项。

## `GridMinimum::applyFilterIndices`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/grid_minimum.hpp#L80) · 推荐优化

排序或按组聚合前，坐标筛选、缩放和网格键生成只读当前点，保留相同键的后续次序。

源码中的主要遍历范围为 `(*indices_)`、`index < index_vector.size()`、`first_and_last_indices_vector`、`i < last_index`。

**批量操作**　批量过滤并量化坐标生成网格键与原下标。

**验收**　按原 floor 和整数范围处理负坐标，保持排序与分组，组内最小值、质心或标签票数照旧，单查阈值和溢出退出。

## `RandomSample::applyFilter（PointT）`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/random_sample.hpp#L46) · 暂缓优化

随机选取后可以压缩未选下标，但 added 是 vector<bool>，不能直接视为连续字节。

遍历范围见 `n > 0`、`i < added.size ()`。

**批量操作**　分块读取选中标志并收集补集。

**复筛**　固定种子开启移除表，比较可移植解包或显式字节表的总成本，含建表仍省时且顺序一致才做，否则保留原实现。

## `SamplingSurfaceNormal::findXYZMaxMin`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/sampling_surface_normal.hpp#L78) · 推荐优化

分区一旦指定即可共享多组归约的读点成本。

源码中的遍历范围为 `cloud`。

**批量操作**　对分区点成批求界或一二阶统计。

**验收**　检查分区端点、零有效数及退化平面。

## `SamplingSurfaceNormal::computeMeanAndCovarianceMatrix`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/sampling_surface_normal.hpp#L206) · 推荐优化

分区一旦指定即可共享多组归约的读点成本。

源码中的遍历范围为 `cloud`。

**批量操作**　对分区点成批求界或一二阶统计。

**验收**　检查分区端点、零有效数及退化平面。

## `UniformSampling::applyFilter`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/uniform_sampling.hpp#L46) · 暂缓优化

哈希冲突、驱逐或树节点插入可能吞掉键生成节省。

源码中的主要遍历范围为 `*indices_`、`leaves_`。

**批量操作**　批算网格坐标后按原序提交桶更新。

**复筛**　对照真实桶冲突和更新顺序，测一块键计算与暂存加顺序提交的成本。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `VoxelGrid::applyFilter(PointCloud &output)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid.hpp#L596) · 推荐优化

排序或按组聚合前，坐标筛选、缩放和网格键生成只读当前点，保留相同键的后续次序。

源码中的主要遍历范围为 `i < 3`、`(*indices_)`、`index < index_vector.size()`、`i < reinit_size`、`first_and_last_indices_vector`。

**批量操作**　批量过滤并量化坐标生成网格键与原下标。

**相关计算**　[`getMinMax3D(PointT, indices, distance_field_name)`](bounds.md#getminmax3dpointt-indices-distance_field_name)、[`getMinMax3D(cloud, indices)`](../../common/analysis/bounds.md#getminmax3dcloud-indices)。

**验收**　按原 floor 和整数范围处理负坐标，保持排序与分组，组内最小值、质心或标签票数照旧，单查阈值和溢出退出。

## `VoxelGridCovariance::applyFilter`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid_covariance.hpp#L52) · 暂缓优化

哈希冲突、驱逐或树节点插入可能吞掉键生成节省。

源码中的主要遍历范围为 `i < 3`、`*input_`、`it != leaves_.end()`。

**批量操作**　批算网格坐标后按原序提交桶更新。

**复筛**　对照真实桶冲突和更新顺序，测一块键计算与暂存加顺序提交的成本。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `RandomSample::applyFilter（PCLPointCloud2）`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/random_sample.cpp#L99) · 暂缓优化

随机选取后可以压缩未选下标，但 added 是 vector<bool>，不能直接视为连续字节。

遍历范围见 `n > 0`、`i < added.size ()`。

**批量操作**　分块读取选中标志并收集补集。

**复筛**　固定种子开启移除表，比较可移植解包或显式字节表的总成本，含建表仍省时且顺序一致才做，否则保留原实现。

## `VoxelGrid::applyFilter(PCLPointCloud2 &output)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/voxel_grid.cpp#L51) · 推荐优化

排序或按组聚合前，坐标筛选、缩放和网格键生成只读当前点，保留相同键的后续次序。

源码中的主要遍历范围为 `d < centroid_size`、`*indices_`、`index < index_vector.size()`、`i < reinit_size`、`first_and_last_indices_vector`。

**批量操作**　批量过滤并量化坐标生成网格键与原下标。

**相关计算**　[`getMinMax3D(PCLPointCloud2, indices, XYZ)`](bounds.md#getminmax3dpclpointcloud2-indices-xyz)、[`getMinMax3D(PCLPointCloud2, indices, XYZ, distance_field_name)`](bounds.md#getminmax3dpclpointcloud2-indices-xyz-distance_field_name)。

**验收**　按原 floor 和整数范围处理负坐标，保持排序与分组，组内最小值、质心或标签票数照旧，单查阈值和溢出退出。

## `VoxelGridLabel::applyFilter`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/voxel_grid_label.cpp#L45) · 推荐优化

排序或按组聚合前，坐标筛选、缩放和网格键生成只读当前点，保留相同键的后续次序。

源码中的主要遍历范围为 `cp < static_cast<unsigned int>(input_->size())`、`index < index_vector.size()`、`i < reinit_size`、`cp < index_vector.size()`、`labels`。

**批量操作**　批量过滤并量化坐标生成网格键与原下标。

**验收**　按原 floor 和整数范围处理负坐标，保持排序与分组，组内最小值、质心或标签票数照旧，单查阈值和溢出退出。

## 本页定义

`filters/include/pcl/filters/impl/approximate_voxel_grid.hpp`

- [`template <typename PointT> void pcl::ApproximateVoxelGrid<PointT>::applyFilter (PointCloud &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/approximate_voxel_grid.hpp#L65)，代表函数。

`filters/include/pcl/filters/impl/covariance_sampling.hpp`

- [`template<typename PointT, typename PointNT> bool pcl::CovarianceSampling<PointT, PointNT>::initCompute ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/covariance_sampling.hpp#L49)，代表函数。
- [`template<typename PointT, typename PointNT> bool pcl::CovarianceSampling<PointT, PointNT>::computeCovarianceMatrix (Eigen::Matrix<double, 6, 6> &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/covariance_sampling.hpp#L108)，代表函数。
- [`template<typename PointT, typename PointNT> void pcl::CovarianceSampling<PointT, PointNT>::applyFilter (Indices &sampled_indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/covariance_sampling.hpp#L130)，代表函数。

`filters/include/pcl/filters/impl/farthest_point_sampling.hpp`

- [`template<typename PointT> void pcl::FarthestPointSampling<PointT>::applyFilter (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/farthest_point_sampling.hpp#L20)，代表函数。

`filters/include/pcl/filters/impl/grid_minimum.hpp`

- [`template <typename PointT> void pcl::GridMinimum<PointT>::applyFilterIndices (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/grid_minimum.hpp#L80)，代表函数。

`filters/include/pcl/filters/impl/random_sample.hpp`

- [`template<typename PointT> void pcl::RandomSample<PointT>::applyFilter (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/random_sample.hpp#L46)，代表函数。

`filters/include/pcl/filters/impl/sampling_surface_normal.hpp`

- [`template<typename PointT> void pcl::SamplingSurfaceNormal<PointT>::findXYZMaxMin (const PointCloud& cloud, Vector& max_vec, Vector& min_vec)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/sampling_surface_normal.hpp#L78)，代表函数。
- [`template <typename PointT> inline unsigned int pcl::SamplingSurfaceNormal<PointT>::computeMeanAndCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, Eigen::Matrix3f &covariance_matrix, Eigen::Vector4f &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/sampling_surface_normal.hpp#L206)，代表函数。

`filters/include/pcl/filters/impl/uniform_sampling.hpp`

- [`template <typename PointT> void pcl::UniformSampling<PointT>::applyFilter (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/uniform_sampling.hpp#L46)，代表函数。

`filters/include/pcl/filters/impl/voxel_grid.hpp`

- [`template <typename PointT> void pcl::VoxelGrid<PointT>::applyFilter (PointCloud &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid.hpp#L596)，代表函数。

`filters/include/pcl/filters/impl/voxel_grid_covariance.hpp`

- [`template<typename PointT> void pcl::VoxelGridCovariance<PointT>::applyFilter (PointCloud &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid_covariance.hpp#L52)，代表函数。

`filters/src/random_sample.cpp`

- [`void pcl::RandomSample<pcl::PCLPointCloud2>::applyFilter (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/random_sample.cpp#L99)，代表函数。

`filters/src/voxel_grid.cpp`

- [`void pcl::VoxelGrid<pcl::PCLPointCloud2>::applyFilter (PCLPointCloud2 &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/voxel_grid.cpp#L51)，代表函数。

`filters/src/voxel_grid_label.cpp`

- [`void pcl::VoxelGridLabel::applyFilter (PointCloud &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/voxel_grid_label.cpp#L45)，代表函数。
