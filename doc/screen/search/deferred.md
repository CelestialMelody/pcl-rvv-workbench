# 暂缓优化

本组共 7 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 暂缓原因 |
| --- | --- | --- | --- |
| [`search::FlannSearch::nearestKSearch(point)`](analysis/index.md#searchflannsearchnearestksearchpoint) | [`search/include/pcl/search/impl/flann_search.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/flann_search.hpp#L105) | 批量重映射近邻下标或解交错返回对 | 只有非恒等映射或需要转换的后端结果有额外工作。 |
| [`search::FlannSearch::nearestKSearch(cloud, indices)`](analysis/index.md#searchflannsearchnearestksearchcloud-indices) | [`search/include/pcl/search/impl/flann_search.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/flann_search.hpp#L149) | 批量重映射近邻下标或解交错返回对 | 只有非恒等映射或需要转换的后端结果有额外工作。 |
| [`search::FlannSearch::radiusSearch(point)`](analysis/index.md#searchflannsearchradiussearchpoint) | [`search/include/pcl/search/impl/flann_search.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/flann_search.hpp#L239) | 批量重映射近邻下标或解交错返回对 | 只有非恒等映射或需要转换的后端结果有额外工作。 |
| [`search::FlannSearch::radiusSearch(cloud, indices)`](analysis/index.md#searchflannsearchradiussearchcloud-indices) | [`search/include/pcl/search/impl/flann_search.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/flann_search.hpp#L281) | 批量重映射近邻下标或解交错返回对 | 只有非恒等映射或需要转换的后端结果有额外工作。 |
| [`search::OrganizedNeighbor::nearestKSearch`](analysis/organized.md#searchorganizedneighbornearestksearch) | [`search/include/pcl/search/impl/organized.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/organized.hpp#L113) | 在当前扩展边上批算候选距离 | 队列更新可能改变后续应检查的范围。 |
| [`search::KdTreeNanoflann::nearestKSearch`](analysis/index.md#searchkdtreenanoflannnearestksearch) | [`search/include/pcl/search/kdtree_nanoflann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L442) | 批量重映射近邻下标或解交错返回对 | 只有非恒等映射或需要转换的后端结果有额外工作。 |
| [`search::KdTreeNanoflann::radiusSearch`](analysis/index.md#searchkdtreenanoflannradiussearch) | [`search/include/pcl/search/kdtree_nanoflann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L493) | 批量重映射近邻下标或解交错返回对 | 只有非恒等映射或需要转换的后端结果有额外工作。 |

## 定义归属

### `search::FlannSearch::nearestKSearch(point)`

`search/include/pcl/search/impl/flann_search.hpp`

- 代表函数　[`template <typename PointT, typename FlannDistance> int pcl::search::FlannSearch<PointT, FlannDistance>::nearestKSearch (const PointT &point, int k, Indices &indices, std::vector<float> &dists) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/flann_search.hpp#L105)

### `search::FlannSearch::nearestKSearch(cloud, indices)`

`search/include/pcl/search/impl/flann_search.hpp`

- 代表函数　[`template <typename PointT, typename FlannDistance> void pcl::search::FlannSearch<PointT, FlannDistance>::nearestKSearch ( const PointCloud& cloud, const Indices& indices, int k, std::vector<Indices>& k_indices, std::vector< std::vector<float> >& k_sqr_distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/flann_search.hpp#L149)

### `search::FlannSearch::radiusSearch(point)`

`search/include/pcl/search/impl/flann_search.hpp`

- 代表函数　[`template <typename PointT, typename FlannDistance> int pcl::search::FlannSearch<PointT, FlannDistance>::radiusSearch (const PointT& point, double radius, Indices &indices, std::vector<float> &distances, unsigned int max_nn) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/flann_search.hpp#L239)

### `search::FlannSearch::radiusSearch(cloud, indices)`

`search/include/pcl/search/impl/flann_search.hpp`

- 代表函数　[`template <typename PointT, typename FlannDistance> void pcl::search::FlannSearch<PointT, FlannDistance>::radiusSearch ( const PointCloud& cloud, const Indices& indices, double radius, std::vector<Indices>& k_indices, std::vector< std::vector<float> >& k_sqr_distances, unsigned int max_nn) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/flann_search.hpp#L281)

### `search::OrganizedNeighbor::nearestKSearch`

`search/include/pcl/search/impl/organized.hpp`

- 代表函数　[`template<typename PointT> int pcl::search::OrganizedNeighbor<PointT>::nearestKSearch (const PointT &query, int k, Indices &k_indices, std::vector<float> &k_sqr_distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/organized.hpp#L113)

### `search::KdTreeNanoflann::nearestKSearch`

`search/include/pcl/search/kdtree_nanoflann.h`

- 代表函数　[`int pcl::search::KdTreeNanoflann::nearestKSearch(const PointT& point, int k, Indices& k_indices, std::vector<float>& k_sqr_distances) const override`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L442)

### `search::KdTreeNanoflann::radiusSearch`

`search/include/pcl/search/kdtree_nanoflann.h`

- 代表函数　[`int pcl::search::KdTreeNanoflann::radiusSearch(const PointT& point, double radius, Indices& k_indices, std::vector<float>& k_sqr_distances, unsigned int max_nn = 0) const override`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L493)
