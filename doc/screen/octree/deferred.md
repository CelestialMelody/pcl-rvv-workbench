# 暂缓优化

本组共 4 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 暂缓原因 |
| --- | --- | --- | --- |
| [`octree::OctreePointCloudSearch::getKNearestNeighborRecursive`](analysis/leaf.md#octreeoctreepointcloudsearchgetknearestneighborrecursive) | [`octree/include/pcl/octree/impl/octree_search.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/impl/octree_search.hpp#L258) | 批量聚集叶内候选并计算距离或三轴范围 | 叶子可能只有一个点，跨叶预取会破坏剪枝收益。 |
| [`octree::OctreePointCloudSearch::getNeighborsWithinRadiusRecursive`](analysis/leaf.md#octreeoctreepointcloudsearchgetneighborswithinradiusrecursive) | [`octree/include/pcl/octree/impl/octree_search.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/impl/octree_search.hpp#L375) | 批量聚集叶内候选并计算距离或三轴范围 | 叶子可能只有一个点，跨叶预取会破坏剪枝收益。 |
| [`octree::OctreePointCloudSearch::approxNearestSearchRecursive`](analysis/leaf.md#octreeoctreepointcloudsearchapproxnearestsearchrecursive) | [`octree/include/pcl/octree/impl/octree_search.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/impl/octree_search.hpp#L461) | 批量聚集叶内候选并计算距离或三轴范围 | 叶子可能只有一个点，跨叶预取会破坏剪枝收益。 |
| [`octree::OctreePointCloudSearch::boxSearchRecursive`](analysis/leaf.md#octreeoctreepointcloudsearchboxsearchrecursive) | [`octree/include/pcl/octree/impl/octree_search.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/impl/octree_search.hpp#L558) | 批量聚集叶内候选并计算距离或三轴范围 | 叶子可能只有一个点，跨叶预取会破坏剪枝收益。 |

## 定义归属

### `octree::OctreePointCloudSearch::getKNearestNeighborRecursive`

`octree/include/pcl/octree/impl/octree_search.hpp`

- 代表函数　[`template <typename PointT, typename LeafContainerT, typename BranchContainerT> double pcl::octree::OctreePointCloudSearch<PointT, LeafContainerT, BranchContainerT>::getKNearestNeighborRecursive( const PointT& point, uindex_t K, const BranchNode* node, const OctreeKey& key, uindex_t tree_depth, const double squared_search_radius, std::vector<prioPointQueueEntry>& point_candidates) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/impl/octree_search.hpp#L258)

### `octree::OctreePointCloudSearch::getNeighborsWithinRadiusRecursive`

`octree/include/pcl/octree/impl/octree_search.hpp`

- 代表函数　[`template <typename PointT, typename LeafContainerT, typename BranchContainerT> void pcl::octree::OctreePointCloudSearch<PointT, LeafContainerT, BranchContainerT>::getNeighborsWithinRadiusRecursive(const PointT& point, const double radiusSquared, const BranchNode* node, const OctreeKey& key, uindex_t tree_depth, Indices& k_indices, std::vector<float>& k_sqr_distances, uindex_t max_nn) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/impl/octree_search.hpp#L375)

### `octree::OctreePointCloudSearch::approxNearestSearchRecursive`

`octree/include/pcl/octree/impl/octree_search.hpp`

- 代表函数　[`template <typename PointT, typename LeafContainerT, typename BranchContainerT> void pcl::octree::OctreePointCloudSearch<PointT, LeafContainerT, BranchContainerT>::approxNearestSearchRecursive(const PointT& point, const BranchNode* node, const OctreeKey& key, uindex_t tree_depth, index_t& result_index, float& sqr_distance)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/impl/octree_search.hpp#L461)

### `octree::OctreePointCloudSearch::boxSearchRecursive`

`octree/include/pcl/octree/impl/octree_search.hpp`

- 代表函数　[`template <typename PointT, typename LeafContainerT, typename BranchContainerT> void pcl::octree::OctreePointCloudSearch<PointT, LeafContainerT, BranchContainerT>::boxSearchRecursive( const Eigen::Vector3f& min_pt, const Eigen::Vector3f& max_pt, const BranchNode* node, const OctreeKey& key, uindex_t tree_depth, Indices& k_indices) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/impl/octree_search.hpp#L558)
