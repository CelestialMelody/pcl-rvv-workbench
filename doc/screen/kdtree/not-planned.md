# 不做优化

本组共 36 个函数定义

[模块总览](report.md) · [逐文件覆盖](coverage.md)

## kdtree/include/pcl/kdtree/impl/io.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename Point1T, typename Point2T> void pcl::getApproximateIndices ( const typename pcl::PointCloud<Point1T>::ConstPtr &cloud_in, const typename pcl::PointCloud<Point2T>::ConstPtr &cloud_ref, Indices &indices)` | [`kdtree/include/pcl/kdtree/impl/io.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/io.hpp#L46) | — | 按 `i < cloud_in->size()` 调用 `nearestKSearchT`，暂未识别出可省去的独立数值操作或数据重排。 |
| `template <typename PointT> void pcl::getApproximateIndices ( const typename pcl::PointCloud<PointT>::ConstPtr &cloud_in, const typename pcl::PointCloud<PointT>::ConstPtr &cloud_ref, Indices &indices)` | [`kdtree/include/pcl/kdtree/impl/io.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/io.hpp#L66) | — | 循环围绕 `nearestKSearch` 的逐项结果组织，未识别出可单独合批的后处理。 |

## kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT, typename Dist> pcl::KdTreeFLANN<PointT, Dist>::KdTreeFLANN (bool sorted)` | [`kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L49) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `template <typename PointT, typename Dist> pcl::KdTreeFLANN<PointT, Dist>::KdTreeFLANN (const KdTreeFLANN<PointT, Dist> &k)` | [`kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L70) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `template <typename PointT, typename Dist> void pcl::KdTreeFLANN<PointT, Dist>::setEpsilon (float eps)` | [`kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L81) | — | 本层调用 `SearchParams`，没有独立的批量读写。 |
| `template <typename PointT, typename Dist> void pcl::KdTreeFLANN<PointT, Dist>::setSortedResults (bool sorted)` | [`kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L90) | — | 本层调用 `SearchParams`，没有独立的批量读写。 |
| `template <typename PointT, typename Dist> void pcl::KdTreeFLANN<PointT, Dist>::setInputCloud (const PointCloudConstPtr &cloud, const IndicesConstPtr &indices)` | [`kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L99) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <class IndexT, class A, class B, class C, class D, class F, CompatWithFlann<IndexT> = true> int pcl::detail::knn_search(A& index, B& query, C& k_indices, D& dists, unsigned int k, F& params)` | [`kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L149) | — | 本层调用 `k_indices_mat`，没有独立的批量读写。 |
| `template <class IndexT, class A, class B, class F, CompatWithFlann<IndexT> = true> int pcl::detail::knn_search(A& index, B& query, std::vector<Indices>& k_indices, std::vector<std::vector<float>>& dists, unsigned int k, F& params)` | [`kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L181) | — | 本层调用 `knnSearch`，没有独立的批量读写。 |
| `template <class FlannIndex, class Query, class Indices, class Distances, class SearchParams> int pcl::knn_search(const FlannIndex& index, const Query& query, Indices& indices, Distances& dists, unsigned int k, const SearchParams& params)` | [`kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L222) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <class IndexT, class A, class B, class C, class D, class F, CompatWithFlann<IndexT> = true> int pcl::detail::radius_search(A& index, B& query, C& k_indices, D& dists, float radius, F& params)` | [`kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L287) | — | 本层调用 `indices`，没有独立的批量读写。 |
| `template <class IndexT, class A, class B, class F, CompatWithFlann<IndexT> = true> int pcl::detail::radius_search(A& index, B& query, std::vector<Indices>& k_indices, std::vector<std::vector<float>>& dists, float radius, F& params)` | [`kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L318) | — | 本层调用 `radiusSearch`，没有独立的批量读写。 |
| `template <class FlannIndex, class Query, class Indices, class Distances, class SearchParams> int pcl::radius_search(const FlannIndex& index, const Query& query, Indices& indices, Distances& dists, float radius, const SearchParams& params)` | [`kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L359) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <typename PointT, typename Dist> void pcl::KdTreeFLANN<PointT, Dist>::cleanup ()` | [`kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/impl/kdtree_flann.hpp#L417) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |

## kdtree/include/pcl/kdtree/kdtree.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::KdTree::KdTree (bool sorted = true)` | [`kdtree/include/pcl/kdtree/kdtree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/kdtree.h#L75) | — | 函数体为空，仅保留接口或初始化列表。 |
| `virtual void pcl::KdTree::setInputCloud (const PointCloudConstPtr &cloud, const IndicesConstPtr &indices = IndicesConstPtr ())` | [`kdtree/include/pcl/kdtree/kdtree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/kdtree.h#L85) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline IndicesConstPtr pcl::KdTree::getIndices () const` | [`kdtree/include/pcl/kdtree/kdtree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/kdtree.h#L93) | — | 仅返回 `indices_` 的当前值。 |
| `inline PointCloudConstPtr pcl::KdTree::getInputCloud () const` | [`kdtree/include/pcl/kdtree/kdtree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/kdtree.h#L100) | — | 仅返回 `input_` 的当前值。 |
| `inline void pcl::KdTree::setPointRepresentation (const PointRepresentationConstPtr &point_representation)` | [`kdtree/include/pcl/kdtree/kdtree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/kdtree.h#L109) | — | 本层调用 `setInputCloud`，没有独立的批量读写。 |
| `inline PointRepresentationConstPtr pcl::KdTree::getPointRepresentation () const` | [`kdtree/include/pcl/kdtree/kdtree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/kdtree.h#L118) | — | 仅返回 `point_representation_` 的当前值。 |
| `virtual pcl::KdTree::~KdTree () = default` | [`kdtree/include/pcl/kdtree/kdtree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/kdtree.h#L125) | — | 显式默认定义，未提供自有计算体。 |
| `virtual int pcl::KdTree::nearestKSearch (const PointCloud &cloud, int index, unsigned int k, Indices &k_indices, std::vector<float> &k_sqr_distances) const` | [`kdtree/include/pcl/kdtree/kdtree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/kdtree.h#L155) | — | 本层调用 `size`，没有独立的批量读写。 |
| `template <typename PointTDiff> inline int pcl::KdTree::nearestKSearchT (const PointTDiff &point, unsigned int k, Indices &k_indices, std::vector<float> &k_sqr_distances) const` | [`kdtree/include/pcl/kdtree/kdtree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/kdtree.h#L172) | — | 本层调用 `copyPoint`，没有独立的批量读写。 |
| `virtual int pcl::KdTree::nearestKSearch (int index, unsigned int k, Indices &k_indices, std::vector<float> &k_sqr_distances) const` | [`kdtree/include/pcl/kdtree/kdtree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/kdtree.h#L198) | — | 本层调用 `size`，没有独立的批量读写。 |
| `virtual int pcl::KdTree::radiusSearch (const PointCloud &cloud, int index, double radius, Indices &k_indices, std::vector<float> &k_sqr_distances, unsigned int max_nn = 0) const` | [`kdtree/include/pcl/kdtree/kdtree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/kdtree.h#L243) | — | 本层调用 `size`，没有独立的批量读写。 |
| `template <typename PointTDiff> inline int pcl::KdTree::radiusSearchT (const PointTDiff &point, double radius, Indices &k_indices, std::vector<float> &k_sqr_distances, unsigned int max_nn = 0) const` | [`kdtree/include/pcl/kdtree/kdtree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/kdtree.h#L262) | — | 本层调用 `copyPoint`，没有独立的批量读写。 |
| `virtual int pcl::KdTree::radiusSearch (int index, double radius, Indices &k_indices, std::vector<float> &k_sqr_distances, unsigned int max_nn = 0) const` | [`kdtree/include/pcl/kdtree/kdtree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/kdtree.h#L290) | — | 本层调用 `size`，没有独立的批量读写。 |
| `virtual inline void pcl::KdTree::setEpsilon (float eps)` | [`kdtree/include/pcl/kdtree/kdtree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/kdtree.h#L306) | — | 仅更新 `epsilon_`，无逐项遍历。 |
| `inline float pcl::KdTree::getEpsilon () const` | [`kdtree/include/pcl/kdtree/kdtree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/kdtree.h#L313) | — | 仅返回 `epsilon_` 的当前值。 |
| `inline void pcl::KdTree::setMinPts (int min_pts)` | [`kdtree/include/pcl/kdtree/kdtree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/kdtree.h#L322) | — | 仅更新 `min_pts_`，无逐项遍历。 |
| `inline int pcl::KdTree::getMinPts () const` | [`kdtree/include/pcl/kdtree/kdtree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/kdtree.h#L329) | — | 仅返回 `min_pts_` 的当前值。 |
| `inline bool pcl::KdTree::getSortedResults () const` | [`kdtree/include/pcl/kdtree/kdtree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/kdtree.h#L338) | — | 仅返回 `sorted_` 的当前值。 |

## kdtree/include/pcl/kdtree/kdtree_flann.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline KdTreeFLANN<PointT, Dist>& pcl::KdTreeFLANN::operator=(const KdTreeFLANN<PointT, Dist>& k)` | [`kdtree/include/pcl/kdtree/kdtree_flann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/kdtree_flann.h#L170) | — | 逐成员复制单个对象，容器成员沿用原赋值操作。 |
| `inline Ptr pcl::KdTreeFLANN::makeShared()` | [`kdtree/include/pcl/kdtree/kdtree_flann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/kdtree_flann.h#L197) | — | 本层调用 `Ptr`，没有独立的批量读写。 |
| `pcl::KdTreeFLANN::~KdTreeFLANN() override` | [`kdtree/include/pcl/kdtree/kdtree_flann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/kdtree_flann.h#L206) | — | 释放对象资源，未承担逐元素数值变换。 |
| `std::string pcl::KdTreeFLANN::getName() const override` | [`kdtree/include/pcl/kdtree/kdtree_flann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/include/pcl/kdtree/kdtree_flann.h#L285) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
