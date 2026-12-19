# 建树输入与查询结果映射

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

仅处理 PCL 自有的数组转换，搜索树遍历归后端。

核对默认与自定义表示、无效点、乱序重复索引、零结果及原序映射。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `search::FlannSearch::nearestKSearch(point)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/flann_search.hpp#L105) · 暂缓优化

只有非恒等映射或需要转换的后端结果有额外工作。

源码中的遍历范围为 `i < static_cast<unsigned int>(k)`。

**批量操作**　批量重映射近邻下标或解交错返回对。

只在非恒等映射分支整理返回下标。

短表可直接回退，不要把 FLANN 树搜索或宽度转换计入此处。

**相关计算**　[`detail::knn_search(C&)`](../../kdtree/analysis/index.md#detailknn_searchc)。

**复筛**　按后端与索引类型记录实际返回长度和转换分支，比较聚集开销及可省的逐项复制。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `search::FlannSearch::nearestKSearch(cloud, indices)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/flann_search.hpp#L149) · 暂缓优化

只有非恒等映射或需要转换的后端结果有额外工作。

源码中的主要遍历范围为 `i < cloud.size()`、`i < indices.size()`、`k_indices`、`k_index`。

**批量操作**　批量重映射近邻下标或解交错返回对。

**相关计算**　[`detail::knn_search(vector<Indices>&)`](../../kdtree/analysis/index.md#detailknn_searchvectorindices)。

**复筛**　按后端与索引类型记录实际返回长度和转换分支，比较聚集开销及可省的逐项复制。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `search::FlannSearch::radiusSearch(point)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/flann_search.hpp#L239) · 暂缓优化

只有非恒等映射或需要转换的后端结果有额外工作。

源码中的遍历范围为 `indices`。

**批量操作**　批量重映射近邻下标或解交错返回对。

**相关计算**　[`detail::radius_search(C&)`](../../kdtree/analysis/index.md#detailradius_searchc)。

**复筛**　按后端与索引类型记录实际返回长度和转换分支，比较聚集开销及可省的逐项复制。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `search::FlannSearch::radiusSearch(cloud, indices)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/flann_search.hpp#L281) · 暂缓优化

只有非恒等映射或需要转换的后端结果有额外工作。

源码中的主要遍历范围为 `i < cloud.size()`、`i < indices.size()`、`k_indices`、`k_index`。

**批量操作**　批量重映射近邻下标或解交错返回对。

**相关计算**　[`detail::radius_search(vector<Indices>&)`](../../kdtree/analysis/index.md#detailradius_searchvectorindices)。

**复筛**　按后端与索引类型记录实际返回长度和转换分支，比较聚集开销及可省的逐项复制。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `search::FlannSearch::convertInputToFlannMatrix`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/flann_search.hpp#L371) · 推荐优化

常用点型输入可识别，批检有限性并按原位置写入掩码或映射，用户表示回退。

源码中的主要遍历范围为 `i < original_no_of_points`、`indices_index < original_no_of_points`。

**批量操作**　并行检验默认表示并压缩有效坐标和映射。

**相关计算**　[`PointRepresentation::isValid`](../../common/analysis/representation.md#pointrepresentationisvalid)、[`PointRepresentation::vectorize(const PointT &p, float* out)`](../../common/analysis/representation.md#pointrepresentationvectorizeconst-pointt-p-float-out)。

**验收**　已有直接映射保留，非平凡缩放和自定义表示回退，核对 identity_mapping 与有效行数。

## `search::KdTreeNanoflann::nearestKSearch`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L442) · 暂缓优化

只有非恒等映射或需要转换的后端结果有额外工作。

源码中的遍历范围为 `k_indices`。

**批量操作**　批量重映射近邻下标或解交错返回对。

**复筛**　按后端与索引类型记录实际返回长度和转换分支，比较聚集开销及可省的逐项复制。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `search::KdTreeNanoflann::radiusSearch`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L493) · 暂缓优化

只有非恒等映射或需要转换的后端结果有额外工作。

源码中的主要遍历范围为 `i < IndicesDists.size()`、`k_indices`。

**批量操作**　批量重映射近邻下标或解交错返回对。

**复筛**　按后端与索引类型记录实际返回长度和转换分支，比较聚集开销及可省的逐项复制。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `search::KdTreeNanoflann::setUpTree`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L663) · 推荐优化

常用点型输入可识别，批检有限性并按原位置写入掩码或映射，用户表示回退。

源码中的主要遍历范围为 `*indices_`、`index < input_->size()`、`index_mapping_`。

**批量操作**　并行检验默认表示并压缩有效坐标和映射。

**相关计算**　[`PointRepresentation::isValid`](../../common/analysis/representation.md#pointrepresentationisvalid)、[`PointRepresentation::vectorize(const PointT &p, float* out)`](../../common/analysis/representation.md#pointrepresentationvectorizeconst-pointt-p-float-out)。

**验收**　已有直接映射保留，非平凡缩放和自定义表示回退，核对 identity_mapping 与有效行数。

## 本页定义

`search/include/pcl/search/impl/flann_search.hpp`

- [`template <typename PointT, typename FlannDistance> int pcl::search::FlannSearch<PointT, FlannDistance>::nearestKSearch (const PointT &point, int k, Indices &indices, std::vector<float> &dists) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/flann_search.hpp#L105)，代表函数。
- [`template <typename PointT, typename FlannDistance> void pcl::search::FlannSearch<PointT, FlannDistance>::nearestKSearch ( const PointCloud& cloud, const Indices& indices, int k, std::vector<Indices>& k_indices, std::vector< std::vector<float> >& k_sqr_distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/flann_search.hpp#L149)，代表函数。
- [`template <typename PointT, typename FlannDistance> int pcl::search::FlannSearch<PointT, FlannDistance>::radiusSearch (const PointT& point, double radius, Indices &indices, std::vector<float> &distances, unsigned int max_nn) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/flann_search.hpp#L239)，代表函数。
- [`template <typename PointT, typename FlannDistance> void pcl::search::FlannSearch<PointT, FlannDistance>::radiusSearch ( const PointCloud& cloud, const Indices& indices, double radius, std::vector<Indices>& k_indices, std::vector< std::vector<float> >& k_sqr_distances, unsigned int max_nn) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/flann_search.hpp#L281)，代表函数。
- [`template <typename PointT, typename FlannDistance> void pcl::search::FlannSearch<PointT, FlannDistance>::convertInputToFlannMatrix ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/flann_search.hpp#L371)，代表函数。

`search/include/pcl/search/kdtree_nanoflann.h`

- [`bool pcl::search::KdTreeNanoflann::setInputCloud(const PointCloudConstPtr& cloud, const IndicesConstPtr& indices = IndicesConstPtr()) override`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L415)，参数适配或转发，共用同一结果。
- [`int pcl::search::KdTreeNanoflann::nearestKSearch(const PointT& point, int k, Indices& k_indices, std::vector<float>& k_sqr_distances) const override`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L442)，代表函数。
- [`int pcl::search::KdTreeNanoflann::radiusSearch(const PointT& point, double radius, Indices& k_indices, std::vector<float>& k_sqr_distances, unsigned int max_nn = 0) const override`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L493)，代表函数。
- [`bool pcl::search::KdTreeNanoflann::setUpTree()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L663)，代表函数。
