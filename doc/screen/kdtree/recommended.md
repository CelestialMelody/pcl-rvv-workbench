# 推荐优化

本组共 6 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 推荐理由 |
| --- | --- | --- | --- |
| [`detail::knn_search(C&)`](analysis/index.md#detailknn_searchc) | [`kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L164) | 将 FLANN 的 size_t 结果按行批量转为点索引 | 非兼容类型会把 size_t 元素转换到 index_t，单行和多行均有实际调用，兼容类型直接转发。 |
| [`detail::knn_search(vector<Indices>&)`](analysis/index.md#detailknn_searchvectorindices) | [`kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L193) | 将 FLANN 的 size_t 结果按行批量转为点索引 | 非兼容类型会把 size_t 元素转换到 index_t，单行和多行均有实际调用，兼容类型直接转发。 |
| [`detail::radius_search(C&)`](analysis/index.md#detailradius_searchc) | [`kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L303) | 将 FLANN 的 size_t 结果按行批量转为点索引 | 非兼容类型会把 size_t 元素转换到 index_t，单行和多行均有实际调用，兼容类型直接转发。 |
| [`detail::radius_search(vector<Indices>&)`](analysis/index.md#detailradius_searchvectorindices) | [`kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L330) | 将 FLANN 的 size_t 结果按行批量转为点索引 | 非兼容类型会把 size_t 元素转换到 index_t，单行和多行均有实际调用，兼容类型直接转发。 |
| [`KdTreeFLANN::convertCloudToArray(const PointCloud &cloud)`](analysis/index.md#kdtreeflannconvertcloudtoarrayconst-pointcloud-cloud) | [`kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L428) | 并行检验默认表示并压缩有效坐标和映射 | 已知 XYZ 表示可绕开逐点虚转换，使用同一有效掩码生成两份输出。 |
| [`KdTreeFLANN::convertCloudToArray(const PointCloud &cloud, const Indices &indices)`](analysis/index.md#kdtreeflannconvertcloudtoarrayconst-pointcloud-cloud-const-indices-indices) | [`kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L462) | 并行检验默认表示并压缩有效坐标和映射 | 已知 XYZ 表示可绕开逐点虚转换，使用同一有效掩码生成两份输出。 |

## 定义归属

### `detail::knn_search(C&)`

`kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp`

- 代表函数　[`template <class IndexT, class A, class B, class C, class D, class F, NotCompatWithFlann<IndexT> = true> int pcl::detail::knn_search(A& index, B& query, C& k_indices, D& dists, unsigned int k, F& params)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L164)

### `detail::knn_search(vector<Indices>&)`

`kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp`

- 代表函数　[`template <class IndexT, class A, class B, class F, NotCompatWithFlann<IndexT> = true> int pcl::detail::knn_search(A& index, B& query, std::vector<Indices>& k_indices, std::vector<std::vector<float>>& dists, unsigned int k, F& params)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L193)

### `detail::radius_search(C&)`

`kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp`

- 代表函数　[`template <class IndexT, class A, class B, class C, class D, class F, NotCompatWithFlann<IndexT> = true> int pcl::detail::radius_search(A& index, B& query, C& k_indices, D& dists, float radius, F& params)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L303)

### `detail::radius_search(vector<Indices>&)`

`kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp`

- 代表函数　[`template <class IndexT, class A, class B, class F, NotCompatWithFlann<IndexT> = true> int pcl::detail::radius_search(A& index, B& query, std::vector<Indices>& k_indices, std::vector<std::vector<float>>& dists, float radius, F& params)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L330)

### `KdTreeFLANN::convertCloudToArray(const PointCloud &cloud)`

`kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp`

- 代表函数　[`template <typename PointT, typename Dist> void pcl::KdTreeFLANN<PointT, Dist>::convertCloudToArray (const PointCloud &cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L428)

### `KdTreeFLANN::convertCloudToArray(const PointCloud &cloud, const Indices &indices)`

`kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp`

- 代表函数　[`template <typename PointT, typename Dist> void pcl::KdTreeFLANN<PointT, Dist>::convertCloudToArray (const PointCloud &cloud, const Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L462)
