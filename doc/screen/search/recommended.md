# 推荐优化

本组共 8 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 推荐理由 |
| --- | --- | --- | --- |
| [`search::BruteForce::getDistSqr`](analysis/brute.md#searchbruteforcegetdistsqr) | [`search/include/pcl/search/impl/brute_force.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/brute_force.hpp#L45) | 批量求候选与固定查询的平方距离 | 三维平凡表示可以跨候选点求距，长表示可沿维度求平方和，堆维护及半径截断在外层。 |
| [`search::BruteForce::nearestKSearch`](analysis/brute.md#searchbruteforcenearestksearch) | [`search/include/pcl/search/impl/brute_force.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/brute_force.hpp#L72) | 分块筛出可能进入当前堆的候选 | 满堆后块首最差距离可排除整批不可能改进的点。 |
| [`search::BruteForce::radiusSearch`](analysis/brute.md#searchbruteforceradiussearch) | [`search/include/pcl/search/impl/brute_force.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/brute_force.hpp#L356) | 批量比较平方半径并紧凑写距离和下标 | 候选范围固定，两个输出共用同一命中掩码。 |
| [`search::FlannSearch::convertInputToFlannMatrix`](analysis/index.md#searchflannsearchconvertinputtoflannmatrix) | [`search/include/pcl/search/impl/flann_search.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/flann_search.hpp#L371) | 并行检验默认表示并压缩有效坐标和映射 | 常用点型输入可识别，批检有限性并按原位置写入掩码或映射，用户表示回退。 |
| [`search::OrganizedNeighbor::radiusSearch`](analysis/organized.md#searchorganizedneighborradiussearch) | [`search/include/pcl/search/impl/organized.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/organized.hpp#L48) | 批量比较平方半径并紧凑写距离和下标 | 固定查询与投影视窗内可批算距离，按原序截到 max_nn，再按原条件排序。 |
| [`search::Search::sortResults`](analysis/ordering.md#searchsearchsortresults) | [`search/include/pcl/search/impl/search.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/search.hpp#L192) | 按排序给出的置换批量聚集下标 | 半径查询要求有序结果时先构造顺序号，按距离排序后置换表不再改变，可批量读下标并连续写出。 |
| [`search::KdTreeNanoflann::setUpTree`](analysis/index.md#searchkdtreenanoflannsetuptree) | [`search/include/pcl/search/kdtree_nanoflann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L663) | 并行检验默认表示并压缩有效坐标和映射 | 常用点型输入可识别，批检有限性并按原位置写入掩码或映射，用户表示回退。 |
| [`search::OrganizedNeighbor::setInputCloud`](analysis/organized.md#searchorganizedneighborsetinputcloud) | [`search/include/pcl/search/organized.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/organized.h#L129) | 按列批量判断有限坐标并直接生成掩码 | 常用点型输入可识别，批检有限性并按原位置写入掩码或映射，用户表示回退。 |

## 定义归属

### `search::BruteForce::getDistSqr`

`search/include/pcl/search/impl/brute_force.hpp`

- 代表函数　[`template <typename PointT> float pcl::search::BruteForce<PointT>::getDistSqr ( const PointT& point1, const PointT& point2) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/brute_force.hpp#L45)

### `search::BruteForce::nearestKSearch`

`search/include/pcl/search/impl/brute_force.hpp`

- 代表函数　[`template <typename PointT> int pcl::search::BruteForce<PointT>::nearestKSearch ( const PointT& point, int k, Indices& k_indices, std::vector<float>& k_distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/brute_force.hpp#L72)
- 稠密候选遍历　[`template <typename PointT> int pcl::search::BruteForce<PointT>::denseKSearch ( const PointT &point, int k, Indices &k_indices, std::vector<float> &k_distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/brute_force.hpp#L89)
- 非稠密候选遍历　[`template <typename PointT> int pcl::search::BruteForce<PointT>::sparseKSearch ( const PointT &point, int k, Indices &k_indices, std::vector<float> &k_distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/brute_force.hpp#L157)

### `search::BruteForce::radiusSearch`

`search/include/pcl/search/impl/brute_force.hpp`

- 稠密候选遍历　[`template <typename PointT> int pcl::search::BruteForce<PointT>::denseRadiusSearch ( const PointT& point, double radius, Indices &k_indices, std::vector<float> &k_sqr_distances, unsigned int max_nn) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/brute_force.hpp#L240)
- 非稠密候选遍历　[`template <typename PointT> int pcl::search::BruteForce<PointT>::sparseRadiusSearch ( const PointT& point, double radius, Indices &k_indices, std::vector<float> &k_sqr_distances, unsigned int max_nn) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/brute_force.hpp#L295)
- 代表函数　[`template <typename PointT> int pcl::search::BruteForce<PointT>::radiusSearch ( const PointT& point, double radius, Indices &k_indices, std::vector<float> &k_sqr_distances, unsigned int max_nn) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/brute_force.hpp#L356)

### `search::FlannSearch::convertInputToFlannMatrix`

`search/include/pcl/search/impl/flann_search.hpp`

- 代表函数　[`template <typename PointT, typename FlannDistance> void pcl::search::FlannSearch<PointT, FlannDistance>::convertInputToFlannMatrix ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/flann_search.hpp#L371)

### `search::OrganizedNeighbor::radiusSearch`

`search/include/pcl/search/impl/organized.hpp`

- 代表函数　[`template<typename PointT> int pcl::search::OrganizedNeighbor<PointT>::radiusSearch (const PointT &query, const double radius, Indices &k_indices, std::vector<float> &k_sqr_distances, unsigned int max_nn) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/organized.hpp#L48)

### `search::Search::sortResults`

`search/include/pcl/search/impl/search.hpp`

- 代表函数　[`template <typename PointT> void pcl::search::Search<PointT>::sortResults ( Indices& indices, std::vector<float>& distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/search.hpp#L192)

### `search::KdTreeNanoflann::setUpTree`

`search/include/pcl/search/kdtree_nanoflann.h`

- 参数适配或转发，共用同一结果　[`bool pcl::search::KdTreeNanoflann::setInputCloud(const PointCloudConstPtr& cloud, const IndicesConstPtr& indices = IndicesConstPtr()) override`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L415)
- 代表函数　[`bool pcl::search::KdTreeNanoflann::setUpTree()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L663)

### `search::OrganizedNeighbor::setInputCloud`

`search/include/pcl/search/organized.h`

- 代表函数　[`bool pcl::search::OrganizedNeighbor::setInputCloud (const PointCloudConstPtr& cloud, const IndicesConstPtr &indices = IndicesConstPtr ()) override`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/organized.h#L129)
