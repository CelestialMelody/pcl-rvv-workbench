# 八叉树叶内查询

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

父子选择与剪枝按原顺序推进，仅考虑进入叶子后已经拿到的点表。

核对同距、限额、查询盒边界和遍历顺序。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `octree::OctreePointCloudSearch::getKNearestNeighborRecursive`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/impl/octree_search.hpp#L258) · 暂缓优化

叶子可能只有一个点，跨叶预取会破坏剪枝收益。

源码中的主要遍历范围为 `child_idx < 8`、`decoded_point_vector`。

**批量操作**　批量聚集叶内候选并计算距离或三轴范围。

**复筛**　统计到达叶的点数和限额前实际访问长度，比较叶内聚集与标量计算。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `octree::OctreePointCloudSearch::getNeighborsWithinRadiusRecursive`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/impl/octree_search.hpp#L375) · 暂缓优化

叶子可能只有一个点，跨叶预取会破坏剪枝收益。

源码中的主要遍历范围为 `child_idx < 8`、`detail::getPointIndices(*(*child_leaf))`。

**批量操作**　批量聚集叶内候选并计算距离或三轴范围。

**复筛**　统计到达叶的点数和限额前实际访问长度，比较叶内聚集与标量计算。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `octree::OctreePointCloudSearch::approxNearestSearchRecursive`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/impl/octree_search.hpp#L461) · 暂缓优化

叶子可能只有一个点，跨叶预取会破坏剪枝收益。

源码中的主要遍历范围为 `child_idx < 8`、`decoded_point_vector`。

**批量操作**　批量聚集叶内候选并计算距离或三轴范围。

**复筛**　统计到达叶的点数和限额前实际访问长度，比较叶内聚集与标量计算。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `octree::OctreePointCloudSearch::boxSearchRecursive`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/impl/octree_search.hpp#L558) · 暂缓优化

叶子可能只有一个点，跨叶预取会破坏剪枝收益。

源码中的主要遍历范围为 `child_idx < 8`、`decoded_point_vector`。

**批量操作**　批量聚集叶内候选并计算距离或三轴范围。

**复筛**　统计到达叶的点数和限额前实际访问长度，比较叶内聚集与标量计算。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## 本页定义

`octree/include/pcl/octree/impl/octree_search.hpp`

- [`template <typename PointT, typename LeafContainerT, typename BranchContainerT> double pcl::octree::OctreePointCloudSearch<PointT, LeafContainerT, BranchContainerT>::getKNearestNeighborRecursive( const PointT& point, uindex_t K, const BranchNode* node, const OctreeKey& key, uindex_t tree_depth, const double squared_search_radius, std::vector<prioPointQueueEntry>& point_candidates) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/impl/octree_search.hpp#L258)，代表函数。
- [`template <typename PointT, typename LeafContainerT, typename BranchContainerT> void pcl::octree::OctreePointCloudSearch<PointT, LeafContainerT, BranchContainerT>::getNeighborsWithinRadiusRecursive(const PointT& point, const double radiusSquared, const BranchNode* node, const OctreeKey& key, uindex_t tree_depth, Indices& k_indices, std::vector<float>& k_sqr_distances, uindex_t max_nn) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/impl/octree_search.hpp#L375)，代表函数。
- [`template <typename PointT, typename LeafContainerT, typename BranchContainerT> void pcl::octree::OctreePointCloudSearch<PointT, LeafContainerT, BranchContainerT>::approxNearestSearchRecursive(const PointT& point, const BranchNode* node, const OctreeKey& key, uindex_t tree_depth, index_t& result_index, float& sqr_distance)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/impl/octree_search.hpp#L461)，代表函数。
- [`template <typename PointT, typename LeafContainerT, typename BranchContainerT> void pcl::octree::OctreePointCloudSearch<PointT, LeafContainerT, BranchContainerT>::boxSearchRecursive( const Eigen::Vector3f& min_pt, const Eigen::Vector3f& max_pt, const BranchNode* node, const OctreeKey& key, uindex_t tree_depth, Indices& k_indices) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/include/pcl/octree/impl/octree_search.hpp#L558)，代表函数。
