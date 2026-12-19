# 不做优化

本组共 119 个函数定义

[模块总览](report.md) · [逐文件覆盖](coverage.md)

## search/include/pcl/search/auto.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template<typename PointT> pcl::search::Search<PointT> * pcl::search::autoSelectMethod(const typename pcl::PointCloud<PointT>::ConstPtr& cloud, bool sorted_results, Purpose purpose = Purpose::undefined)` | [`search/include/pcl/search/auto.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/auto.h#L33) | — | 本层调用 `IndicesConstPtr`，没有独立的批量读写。 |

## search/include/pcl/search/brute_force.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::search::BruteForce::Entry::Entry (index_t idx, float dist)` | [`search/include/pcl/search/brute_force.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/brute_force.h#L67) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::search::BruteForce::Entry::Entry ()` | [`search/include/pcl/search/brute_force.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/brute_force.h#L69) | — | 函数体为空，仅保留接口或初始化列表。 |
| `inline bool pcl::search::BruteForce::Entry::operator < (const Entry& other) const` | [`search/include/pcl/search/brute_force.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/brute_force.h#L73) | — | 一次处理一组操作数，批次及访问次序由外层决定。 |
| `inline bool pcl::search::BruteForce::Entry::operator > (const Entry& other) const` | [`search/include/pcl/search/brute_force.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/brute_force.h#L79) | — | 一次处理一组操作数，批次及访问次序由外层决定。 |
| `pcl::search::BruteForce::BruteForce (bool sorted_results = false)` | [`search/include/pcl/search/brute_force.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/brute_force.h#L90) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::search::BruteForce::~BruteForce () override = default` | [`search/include/pcl/search/brute_force.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/brute_force.h#L98) | — | 显式默认定义，未提供自有计算体。 |
| `bool pcl::search::BruteForce::setPointRepresentation (const PointRepresentationConstPtr &point_representation) override` | [`search/include/pcl/search/brute_force.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/brute_force.h#L104) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline PointRepresentationConstPtr pcl::search::BruteForce::getPointRepresentation () const` | [`search/include/pcl/search/brute_force.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/brute_force.h#L112) | — | 仅返回 `point_representation_` 的当前值。 |

## search/include/pcl/search/flann_search.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `virtual pcl::search::FlannSearch::FlannIndexCreator::~FlannIndexCreator () = default` | [`search/include/pcl/search/flann_search.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/flann_search.h#L139) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::search::FlannSearch::KdTreeIndexCreator::KdTreeIndexCreator (unsigned int max_leaf_size=15)` | [`search/include/pcl/search/flann_search.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/flann_search.h#L152) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::search::FlannSearch::KdTreeIndexCreator::~KdTreeIndexCreator () override = default` | [`search/include/pcl/search/flann_search.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/flann_search.h#L155) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::search::FlannSearch::KMeansIndexCreator::KMeansIndexCreator () = default` | [`search/include/pcl/search/flann_search.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/flann_search.h#L175) | — | 显式默认定义，未提供自有计算体。 |
| `virtual pcl::search::FlannSearch::KMeansIndexCreator::~KMeansIndexCreator () = default` | [`search/include/pcl/search/flann_search.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/flann_search.h#L178) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::search::FlannSearch::KdTreeMultiIndexCreator::KdTreeMultiIndexCreator (int trees = 4)` | [`search/include/pcl/search/flann_search.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/flann_search.h#L197) | — | 函数体为空，仅保留接口或初始化列表。 |
| `virtual pcl::search::FlannSearch::KdTreeMultiIndexCreator::~KdTreeMultiIndexCreator () = default` | [`search/include/pcl/search/flann_search.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/flann_search.h#L200) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::search::FlannSearch::setEpsilon (double eps)` | [`search/include/pcl/search/flann_search.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/flann_search.h#L224) | — | 仅更新 `eps_`，无逐项遍历。 |
| `inline double pcl::search::FlannSearch::getEpsilon ()` | [`search/include/pcl/search/flann_search.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/flann_search.h#L231) | — | 仅返回 `eps_` 的当前值。 |
| `inline void pcl::search::FlannSearch::setChecks (int checks)` | [`search/include/pcl/search/flann_search.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/flann_search.h#L240) | — | 仅更新 `checks_`，无逐项遍历。 |
| `inline int pcl::search::FlannSearch::getChecks ()` | [`search/include/pcl/search/flann_search.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/flann_search.h#L247) | — | 仅返回 `checks_` 的当前值。 |
| `bool pcl::search::FlannSearch::setPointRepresentation (const PointRepresentationConstPtr &point_representation) override` | [`search/include/pcl/search/flann_search.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/flann_search.h#L315) | — | 本层调用 `getNumberOfDimensions`，没有独立的批量读写。 |
| `inline PointRepresentationConstPtr const pcl::search::FlannSearch::getPointRepresentation ()` | [`search/include/pcl/search/flann_search.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/flann_search.h#L326) | — | 仅返回 `point_representation_` 的当前值。 |

## search/include/pcl/search/impl/auto.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template<typename PointT> pcl::search::Search<PointT> * pcl::search::autoSelectMethod(const typename pcl::PointCloud<PointT>::ConstPtr& cloud, const pcl::IndicesConstPtr& indices, bool sorted_results, pcl::search::Purpose purpose)` | [`search/include/pcl/search/impl/auto.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/auto.hpp#L25) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template<typename PointT> pcl::search::Search<PointT> * pcl::search::autoSelectMethod(const typename pcl::PointCloud<PointT>::ConstPtr& cloud, const pcl::IndicesConstPtr& indices, const pcl::shared_ptr<const pcl::PointRepresentation<PointT> >& point_representation, bool sorted_results, pcl::search::Purpose purpose)` | [`search/include/pcl/search/impl/auto.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/auto.hpp#L71) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## search/include/pcl/search/impl/flann_search.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT, typename FlannDistance> typename pcl::search::FlannSearch<PointT, FlannDistance>::IndexPtr pcl::search::FlannSearch<PointT, FlannDistance>::KdTreeIndexCreator::createIndex (MatrixConstPtr data)` | [`search/include/pcl/search/impl/flann_search.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/flann_search.hpp#L54) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <typename PointT, typename FlannDistance> typename pcl::search::FlannSearch<PointT, FlannDistance>::IndexPtr pcl::search::FlannSearch<PointT, FlannDistance>::KMeansIndexCreator::createIndex (MatrixConstPtr data)` | [`search/include/pcl/search/impl/flann_search.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/flann_search.hpp#L62) | — | 本层调用 `KMeansIndexParams`，没有独立的批量读写。 |
| `template <typename PointT, typename FlannDistance> typename pcl::search::FlannSearch<PointT, FlannDistance>::IndexPtr pcl::search::FlannSearch<PointT, FlannDistance>::KdTreeMultiIndexCreator::createIndex (MatrixConstPtr data)` | [`search/include/pcl/search/impl/flann_search.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/flann_search.hpp#L70) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <typename PointT, typename FlannDistance> pcl::search::FlannSearch<PointT, FlannDistance>::FlannSearch(bool sorted, FlannIndexCreatorPtr creator)` | [`search/include/pcl/search/impl/flann_search.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/flann_search.hpp#L78) | — | 仅更新 `dim_`，无逐项遍历。 |
| `template <typename PointT, typename FlannDistance> pcl::search::FlannSearch<PointT, FlannDistance>::~FlannSearch()` | [`search/include/pcl/search/impl/flann_search.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/flann_search.hpp#L86) | — | 释放对象资源，未承担逐元素数值变换。 |
| `template <typename PointT, typename FlannDistance> bool pcl::search::FlannSearch<PointT, FlannDistance>::setInputCloud (const PointCloudConstPtr& cloud, const IndicesConstPtr& indices)` | [`search/include/pcl/search/impl/flann_search.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/flann_search.hpp#L93) | — | 本层调用 `convertInputToFlannMatrix`，没有独立的批量读写。 |

## search/include/pcl/search/impl/kdtree.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT, class Tree> pcl::search::KdTree<PointT,Tree>::KdTree (bool sorted)` | [`search/include/pcl/search/impl/kdtree.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/kdtree.hpp#L45) | — | 函数体为空，仅保留接口或初始化列表。 |
| `template <typename PointT, class Tree> pcl::search::KdTree<PointT,Tree>::KdTree (const std::string& name, bool sorted)` | [`search/include/pcl/search/impl/kdtree.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/kdtree.hpp#L52) | — | 函数体为空，仅保留接口或初始化列表。 |
| `template <typename PointT, class Tree> bool pcl::search::KdTree<PointT,Tree>::setPointRepresentation ( const PointRepresentationConstPtr &point_representation)` | [`search/include/pcl/search/impl/kdtree.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/kdtree.hpp#L58) | — | 本层调用 `setPointRepresentation`，没有独立的批量读写。 |
| `template <typename PointT, class Tree> void pcl::search::KdTree<PointT,Tree>::setSortedResults (bool sorted_results)` | [`search/include/pcl/search/impl/kdtree.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/kdtree.hpp#L72) | — | 本层调用 `setSortedResults`，没有独立的批量读写。 |
| `template <typename PointT, class Tree> void pcl::search::KdTree<PointT,Tree>::setEpsilon (float eps)` | [`search/include/pcl/search/impl/kdtree.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/kdtree.hpp#L80) | — | 本层调用 `setEpsilon`，没有独立的批量读写。 |
| `template <typename PointT, class Tree> bool pcl::search::KdTree<PointT,Tree>::setInputCloud ( const PointCloudConstPtr& cloud, const IndicesConstPtr& indices)` | [`search/include/pcl/search/impl/kdtree.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/kdtree.hpp#L90) | — | 本层调用 `setInputCloud`，没有独立的批量读写。 |
| `template <typename PointT, class Tree> int pcl::search::KdTree<PointT,Tree>::nearestKSearch ( const PointT &point, int k, Indices &k_indices, std::vector<float> &k_sqr_distances) const` | [`search/include/pcl/search/impl/kdtree.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/kdtree.hpp#L102) | — | 本层调用 `nearestKSearch`，没有独立的批量读写。 |
| `template <typename PointT, class Tree> int pcl::search::KdTree<PointT,Tree>::radiusSearch ( const PointT& point, double radius, Indices &k_indices, std::vector<float> &k_sqr_distances, unsigned int max_nn) const` | [`search/include/pcl/search/impl/kdtree.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/kdtree.hpp#L111) | — | 本层调用 `radiusSearch`，没有独立的批量读写。 |

## search/include/pcl/search/impl/organized.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template<typename PointT> void pcl::search::OrganizedNeighbor<PointT>::getProjectedRadiusSearchBox (const PointT& point, float squared_radius, unsigned &minX, unsigned &maxX, unsigned &minY, unsigned &maxY) const` | [`search/include/pcl/search/impl/organized.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/organized.hpp#L268) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template<typename PointT> void pcl::search::OrganizedNeighbor<PointT>::computeCameraMatrix (Eigen::Matrix3f& camera_matrix) const` | [`search/include/pcl/search/impl/organized.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/organized.hpp#L325) | — | 本层调用 `getCameraMatrixFromProjectionMatrix`，没有独立的批量读写。 |
| `template<typename PointT> bool pcl::search::OrganizedNeighbor<PointT>::estimateProjectionMatrix ()` | [`search/include/pcl/search/impl/organized.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/organized.hpp#L332) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `template<typename PointT> bool pcl::search::OrganizedNeighbor<PointT>::testProjectionMatrix () const` | [`search/include/pcl/search/impl/organized.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/organized.hpp#L378) | — | 投影校验固定抽查十一个位置，首个失败决定返回，缺少连续像素扫描。 |
| `template<typename PointT> bool pcl::search::OrganizedNeighbor<PointT>::projectPoint (const PointT& point, pcl::PointXY& q) const` | [`search/include/pcl/search/impl/organized.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/organized.hpp#L398) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |

## search/include/pcl/search/impl/search.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> pcl::search::Search<PointT>::Search (const std::string& name, bool sorted)` | [`search/include/pcl/search/impl/search.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/search.hpp#L45) | — | 函数体为空，仅保留接口或初始化列表。 |
| `template <typename PointT> const std::string& pcl::search::Search<PointT>::getName () const` | [`search/include/pcl/search/impl/search.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/search.hpp#L53) | — | 仅返回 `name_` 的当前值。 |
| `template <typename PointT> void pcl::search::Search<PointT>::setSortedResults (bool sorted)` | [`search/include/pcl/search/impl/search.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/search.hpp#L60) | — | 仅更新 `sorted_results_`，无逐项遍历。 |
| `template <typename PointT> bool pcl::search::Search<PointT>::getSortedResults ()` | [`search/include/pcl/search/impl/search.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/search.hpp#L67) | — | 仅返回 `sorted_results_` 的当前值。 |
| `template <typename PointT> bool pcl::search::Search<PointT>::setInputCloud ( const PointCloudConstPtr& cloud, const IndicesConstPtr &indices)` | [`search/include/pcl/search/impl/search.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/search.hpp#L74) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename PointT> int pcl::search::Search<PointT>::nearestKSearch ( const PointCloud &cloud, index_t index, int k, Indices &k_indices, std::vector<float> &k_sqr_distances) const` | [`search/include/pcl/search/impl/search.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/search.hpp#L85) | — | 本层调用 `size`，没有独立的批量读写。 |
| `template <typename PointT> int pcl::search::Search<PointT>::nearestKSearch ( index_t index, int k, Indices &k_indices, std::vector<float> &k_sqr_distances) const` | [`search/include/pcl/search/impl/search.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/search.hpp#L95) | — | 本层调用 `size`，没有独立的批量读写。 |
| `template <typename PointT> void pcl::search::Search<PointT>::nearestKSearch ( const PointCloud& cloud, const Indices& indices, int k, std::vector<Indices>& k_indices, std::vector< std::vector<float> >& k_sqr_distances) const` | [`search/include/pcl/search/impl/search.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/search.hpp#L113) | — | 循环围绕 `nearestKSearch` 的逐项结果组织，未识别出可单独合批的后处理。 |
| `template <typename PointT> int pcl::search::Search<PointT>::radiusSearch ( const PointCloud &cloud, index_t index, double radius, Indices &k_indices, std::vector<float> &k_sqr_distances, unsigned int max_nn) const` | [`search/include/pcl/search/impl/search.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/search.hpp#L138) | — | 本层调用 `size`，没有独立的批量读写。 |
| `template <typename PointT> int pcl::search::Search<PointT>::radiusSearch ( index_t index, double radius, Indices &k_indices, std::vector<float> &k_sqr_distances, unsigned int max_nn ) const` | [`search/include/pcl/search/impl/search.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/search.hpp#L149) | — | 本层调用 `size`，没有独立的批量读写。 |
| `template <typename PointT> void pcl::search::Search<PointT>::radiusSearch ( const PointCloud& cloud, const Indices& indices, double radius, std::vector<Indices>& k_indices, std::vector< std::vector<float> > &k_sqr_distances, unsigned int max_nn) const` | [`search/include/pcl/search/impl/search.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/search.hpp#L164) | — | 循环围绕 `radiusSearch` 的逐项结果组织，未识别出可单独合批的后处理。 |

## search/include/pcl/search/kdtree.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::search::KdTree::~KdTree () override = default` | [`search/include/pcl/search/kdtree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree.h#L93) | — | 显式默认定义，未提供自有计算体。 |
| `virtual inline PointRepresentationConstPtr pcl::search::KdTree::getPointRepresentation () const` | [`search/include/pcl/search/kdtree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree.h#L102) | — | 本层调用 `getPointRepresentation`，没有独立的批量读写。 |
| `virtual inline float pcl::search::KdTree::getEpsilon () const` | [`search/include/pcl/search/kdtree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree.h#L121) | — | 本层调用 `getEpsilon`，没有独立的批量读写。 |

## search/include/pcl/search/kdtree_nanoflann.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::search::internal::PointCloudAdaptor::PointCloudAdaptor(const T* data, bool delete_data, std::size_t dim, std::size_t point_count)` | [`search/include/pcl/search/kdtree_nanoflann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L27) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::search::internal::PointCloudAdaptor::~PointCloudAdaptor()` | [`search/include/pcl/search/kdtree_nanoflann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L34) | — | 释放对象资源，未承担逐元素数值变换。 |
| `inline void pcl::search::internal::PointCloudAdaptor::reset_adaptor(const T* data, bool delete_data, std::size_t dim, std::size_t point_count)` | [`search/include/pcl/search/kdtree_nanoflann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L40) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline std::size_t pcl::search::internal::PointCloudAdaptor::kdtree_get_point_count() const` | [`search/include/pcl/search/kdtree_nanoflann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L54) | — | 仅返回 `point_count_` 的当前值。 |
| `inline T pcl::search::internal::PointCloudAdaptor::kdtree_get_pt(const std::size_t idx, const std::size_t dim) const` | [`search/include/pcl/search/kdtree_nanoflann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L60) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <class BBOX> bool pcl::search::internal::PointCloudAdaptor::kdtree_get_bbox(BBOX& ) const` | [`search/include/pcl/search/kdtree_nanoflann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L67) | — | 仅返回 `false` 的当前值。 |
| `template <typename Dist> float pcl::search::internal::square_if_l2(float radius)` | [`search/include/pcl/search/kdtree_nanoflann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L84) | — | 仅返回 `radius` 的当前值。 |
| `template <> inline float pcl::search::internal::square_if_l2<nanoflann::L2_Adaptor<float, pcl::search::internal::PointCloudAdaptor<float>, float, pcl::index_t>>(float radius)` | [`search/include/pcl/search/kdtree_nanoflann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L90) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <> inline float pcl::search::internal::square_if_l2< nanoflann::L2_Simple_Adaptor<float, pcl::search::internal::PointCloudAdaptor<float>, float, pcl::index_t>>(float radius)` | [`search/include/pcl/search/kdtree_nanoflann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L99) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `explicit pcl::search::KdTreeNanoflann::PCLRadiusResultSet::PCLRadiusResultSet( DistanceType radius_, std::vector<IndexType>& indices, std::vector<DistanceType>& dists, std::size_t max_results = std::numeric_limits<std::size_t>::max())` | [`search/include/pcl/search/kdtree_nanoflann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L210) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `void pcl::search::KdTreeNanoflann::PCLRadiusResultSet::init()` | [`search/include/pcl/search/kdtree_nanoflann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L220) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `void pcl::search::KdTreeNanoflann::PCLRadiusResultSet::clear()` | [`search/include/pcl/search/kdtree_nanoflann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L229) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `size_t pcl::search::KdTreeNanoflann::PCLRadiusResultSet::size() const` | [`search/include/pcl/search/kdtree_nanoflann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L236) | — | 本层调用 `size`，没有独立的批量读写。 |
| `size_t pcl::search::KdTreeNanoflann::PCLRadiusResultSet::empty() const` | [`search/include/pcl/search/kdtree_nanoflann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L241) | — | 本层调用 `empty`，没有独立的批量读写。 |
| `bool pcl::search::KdTreeNanoflann::PCLRadiusResultSet::full() const` | [`search/include/pcl/search/kdtree_nanoflann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L247) | — | 仅返回 `true` 的当前值。 |
| `bool pcl::search::KdTreeNanoflann::PCLRadiusResultSet::addPoint(DistanceType dist, IndexType index)` | [`search/include/pcl/search/kdtree_nanoflann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L258) | — | 本层调用 `emplace_back`，没有独立的批量读写。 |
| `DistanceType pcl::search::KdTreeNanoflann::PCLRadiusResultSet::worstDist() const` | [`search/include/pcl/search/kdtree_nanoflann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L268) | — | 仅返回 `radius` 的当前值。 |
| `void pcl::search::KdTreeNanoflann::PCLRadiusResultSet::sort()` | [`search/include/pcl/search/kdtree_nanoflann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L274) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::search::KdTreeNanoflann::KdTreeNanoflann(bool sorted, std::size_t leaf_max_size, unsigned int n_thread_build = 1)` | [`search/include/pcl/search/kdtree_nanoflann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L316) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::search::KdTreeNanoflann::KdTreeNanoflann(bool sorted = false)` | [`search/include/pcl/search/kdtree_nanoflann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L331) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::search::KdTreeNanoflann::~KdTreeNanoflann() override = default` | [`search/include/pcl/search/kdtree_nanoflann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L334) | — | 显式默认定义，未提供自有计算体。 |
| `bool pcl::search::KdTreeNanoflann::setPointRepresentation(const PointRepresentationConstPtr& point_representation) override` | [`search/include/pcl/search/kdtree_nanoflann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L341) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline PointRepresentationConstPtr pcl::search::KdTreeNanoflann::getPointRepresentation() const` | [`search/include/pcl/search/kdtree_nanoflann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L366) | — | 仅返回 `point_representation_` 的当前值。 |
| `void pcl::search::KdTreeNanoflann::setSortedResults(bool sorted_results) override` | [`search/include/pcl/search/kdtree_nanoflann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L375) | — | 仅更新 `sorted_results_`，无逐项遍历。 |
| `void pcl::search::KdTreeNanoflann::setEpsilon(float eps)` | [`search/include/pcl/search/kdtree_nanoflann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L385) | — | 仅更新 `eps_`，无逐项遍历。 |
| `inline float pcl::search::KdTreeNanoflann::getEpsilon() const` | [`search/include/pcl/search/kdtree_nanoflann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L393) | — | 仅返回 `eps_` 的当前值。 |
| `void pcl::search::KdTreeNanoflann::setUseRKNN(bool use_rknn)` | [`search/include/pcl/search/kdtree_nanoflann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L405) | — | 仅更新 `use_rknn_`，无逐项遍历。 |
| `KdTreePtr pcl::search::KdTreeNanoflann::getNanoflannTree()` | [`search/include/pcl/search/kdtree_nanoflann.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/kdtree_nanoflann.h#L427) | — | 仅返回 `nanoflann_tree_` 的当前值。 |

## search/include/pcl/search/octree.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::search::Octree::Octree (const double resolution)` | [`search/include/pcl/search/octree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/octree.h#L91) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::search::Octree::~Octree () override = default` | [`search/include/pcl/search/octree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/octree.h#L99) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::search::Octree::setInputCloud (const PointCloudConstPtr &cloud)` | [`search/include/pcl/search/octree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/octree.h#L104) | — | 本层调用 `deleteTree`，没有独立的批量读写。 |
| `inline bool pcl::search::Octree::setInputCloud (const PointCloudConstPtr &cloud, const IndicesConstPtr& indices) override` | [`search/include/pcl/search/octree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/octree.h#L117) | — | 本层调用 `deleteTree`，没有独立的批量读写。 |
| `inline int pcl::search::Octree::nearestKSearch (const PointCloud &cloud, index_t index, int k, Indices &k_indices, std::vector<float> &k_sqr_distances) const override` | [`search/include/pcl/search/octree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/octree.h#L137) | — | 本层调用 `nearestKSearch`，没有独立的批量读写。 |
| `inline int pcl::search::Octree::nearestKSearch (const PointT &point, int k, Indices &k_indices, std::vector<float> &k_sqr_distances) const override` | [`search/include/pcl/search/octree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/octree.h#L152) | — | 本层调用 `nearestKSearch`，没有独立的批量读写。 |
| `inline int pcl::search::Octree::nearestKSearch (index_t index, int k, Indices &k_indices, std::vector<float> &k_sqr_distances) const override` | [`search/include/pcl/search/octree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/octree.h#L170) | — | 本层调用 `nearestKSearch`，没有独立的批量读写。 |
| `inline int pcl::search::Octree::radiusSearch (const PointCloud &cloud, index_t index, double radius, Indices &k_indices, std::vector<float> &k_sqr_distances, unsigned int max_nn = 0) const override` | [`search/include/pcl/search/octree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/octree.h#L185) | — | 本层调用 `radiusSearch`，没有独立的批量读写。 |
| `inline int pcl::search::Octree::radiusSearch (const PointT &p_q, double radius, Indices &k_indices, std::vector<float> &k_sqr_distances, unsigned int max_nn = 0) const override` | [`search/include/pcl/search/octree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/octree.h#L207) | — | 本层调用 `radiusSearch`，没有独立的批量读写。 |
| `inline int pcl::search::Octree::radiusSearch (index_t index, double radius, Indices &k_indices, std::vector<float> &k_sqr_distances, unsigned int max_nn = 0) const override` | [`search/include/pcl/search/octree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/octree.h#L229) | — | 本层调用 `radiusSearch`，没有独立的批量读写。 |
| `inline void pcl::search::Octree::approxNearestSearch (const PointCloudConstPtr &cloud, index_t query_index, index_t &result_index, float &sqr_distance)` | [`search/include/pcl/search/octree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/octree.h#L247) | — | 本层调用 `approxNearestSearch`，没有独立的批量读写。 |
| `inline void pcl::search::Octree::approxNearestSearch (const PointT &p_q, index_t &result_index, float &sqr_distance)` | [`search/include/pcl/search/octree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/octree.h#L259) | — | 本层调用 `approxNearestSearch`，没有独立的批量读写。 |
| `inline void pcl::search::Octree::approxNearestSearch (index_t query_index, index_t &result_index, float &sqr_distance)` | [`search/include/pcl/search/octree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/octree.h#L272) | — | 本层调用 `approxNearestSearch`，没有独立的批量读写。 |
| `inline uindex_t pcl::search::Octree::boxSearch(const Eigen::Vector3f &min_pt, const Eigen::Vector3f &max_pt, Indices &k_indices) const` | [`search/include/pcl/search/octree.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/octree.h#L283) | — | 本层调用 `boxSearch`，没有独立的批量读写。 |

## search/include/pcl/search/organized.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::search::OrganizedNeighbor::OrganizedNeighbor (bool sorted_results = false, float eps = 1e-4f, unsigned pyramid_level = 5)` | [`search/include/pcl/search/organized.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/organized.h#L90) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::search::OrganizedNeighbor::~OrganizedNeighbor () override = default` | [`search/include/pcl/search/organized.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/organized.h#L101) | — | 显式默认定义，未提供自有计算体。 |
| `bool pcl::search::OrganizedNeighbor::isValid () const` | [`search/include/pcl/search/organized.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/organized.h#L108) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `void pcl::search::OrganizedNeighbor::setProjectionMatrix (const Eigen::Matrix<float, 3, 4>& projection_matrix)` | [`search/include/pcl/search/organized.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/organized.h#L186) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `pcl::search::OrganizedNeighbor::Entry::Entry (index_t idx, float dist)` | [`search/include/pcl/search/organized.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/organized.h#L226) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::search::OrganizedNeighbor::Entry::Entry ()` | [`search/include/pcl/search/organized.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/organized.h#L227) | — | 函数体为空，仅保留接口或初始化列表。 |
| `inline bool pcl::search::OrganizedNeighbor::Entry::operator < (const Entry& other) const` | [`search/include/pcl/search/organized.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/organized.h#L231) | — | 一次处理一组操作数，批次及访问次序由外层决定。 |
| `inline bool pcl::search::OrganizedNeighbor::testPoint (const PointT& query, unsigned k, std::vector<Entry>& queue, index_t index) const` | [`search/include/pcl/search/organized.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/organized.h#L245) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `inline void pcl::search::OrganizedNeighbor::clipRange (int& begin, int &end, int min, int max) const` | [`search/include/pcl/search/organized.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/organized.h#L276) | — | 本层调用 `max`，没有独立的批量读写。 |

## search/include/pcl/search/search.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `virtual pcl::search::Search::~Search () = default` | [`search/include/pcl/search/search.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/search.h#L96) | — | 显式默认定义，未提供自有计算体。 |
| `virtual bool pcl::search::Search::setPointRepresentation (const PointRepresentationConstPtr&)` | [`search/include/pcl/search/search.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/search.h#L123) | — | 仅返回 `false` 的当前值。 |
| `virtual PointCloudConstPtr pcl::search::Search::getInputCloud () const` | [`search/include/pcl/search/search.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/search.h#L139) | — | 仅返回 `input_` 的当前值。 |
| `virtual IndicesConstPtr pcl::search::Search::getIndices () const` | [`search/include/pcl/search/search.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/search.h#L146) | — | 仅返回 `indices_` 的当前值。 |
| `template <typename PointTDiff> inline int pcl::search::Search::nearestKSearchT (const PointTDiff &point, int k, Indices &k_indices, std::vector<float> &k_sqr_distances) const` | [`search/include/pcl/search/search.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/search.h#L173) | — | 本层调用 `copyPoint`，没有独立的批量读写。 |
| `template <typename PointTDiff> void pcl::search::Search::nearestKSearchT (const pcl::PointCloud<PointTDiff> &cloud, const Indices& indices, int k, std::vector<Indices> &k_indices, std::vector< std::vector<float> > &k_sqr_distances) const` | [`search/include/pcl/search/search.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/search.h#L245) | — | 循环围绕 `nearestKSearch` 的逐项结果组织，未识别出可单独合批的后处理。 |
| `template <typename PointTDiff> inline int pcl::search::Search::radiusSearchT (const PointTDiff &point, double radius, Indices &k_indices, std::vector<float> &k_sqr_distances, unsigned int max_nn = 0) const` | [`search/include/pcl/search/search.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/search.h#L301) | — | 本层调用 `copyPoint`，没有独立的批量读写。 |
| `template <typename PointTDiff> void pcl::search::Search::radiusSearchT (const pcl::PointCloud<PointTDiff> &cloud, const Indices& indices, double radius, std::vector<Indices> &k_indices, std::vector< std::vector<float> > &k_sqr_distances, unsigned int max_nn = 0) const` | [`search/include/pcl/search/search.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/search.h#L384) | — | 循环围绕 `radiusSearch` 的逐项结果组织，未识别出可单独合批的后处理。 |
| `void pcl::search::Search::setNumberOfThreads(unsigned int nr_threads)` | [`search/include/pcl/search/search.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/search.h#L417) | — | 本层调用 `omp_get_num_procs`，没有独立的批量读写。 |
| `pcl::search::Search::Compare::Compare (const std::vector<float>& distances)` | [`search/include/pcl/search/search.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/search.h#L442) | — | 函数体为空，仅保留接口或初始化列表。 |
| `bool pcl::search::Search::Compare::operator () (index_t first, index_t second) const` | [`search/include/pcl/search/search.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/search.h#L447) | — | 一次处理一组操作数，批次及访问次序由外层决定。 |
