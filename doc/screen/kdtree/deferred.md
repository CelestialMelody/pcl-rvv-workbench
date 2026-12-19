# 暂缓优化

本组共 2 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 暂缓原因 |
| --- | --- | --- | --- |
| [`KdTreeFLANN::nearestKSearch`](analysis/index.md#kdtreeflannnearestksearch) | [`kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L234) | 批量重映射近邻下标或解交错返回对 | 只有非恒等映射或需要转换的后端结果有额外工作。 |
| [`KdTreeFLANN::radiusSearch`](analysis/index.md#kdtreeflannradiussearch) | [`kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L372) | 批量重映射近邻下标或解交错返回对 | 只有非恒等映射或需要转换的后端结果有额外工作。 |

## 定义归属

### `KdTreeFLANN::nearestKSearch`

`kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp`

- 代表函数　[`template <typename PointT, typename Dist> int pcl::KdTreeFLANN<PointT, Dist>::nearestKSearch (const PointT &point, unsigned int k, Indices &k_indices, std::vector<float> &k_distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L234)

### `KdTreeFLANN::radiusSearch`

`kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp`

- 代表函数　[`template <typename PointT, typename Dist> int pcl::KdTreeFLANN<PointT, Dist>::radiusSearch (const PointT &point, double radius, Indices &k_indices, std::vector<float> &k_sqr_dists, unsigned int max_nn) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L372)
