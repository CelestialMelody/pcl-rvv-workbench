# 八叉树分区与查询

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

仅在数据已经驻留的节点内分块，保留加载、递归、写盘及层级计数。

核对盒边界、八分面、无效点、重复点、源序与逐层点数。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `outofcore::OutofcoreOctreeBaseNode::addDataToLeaf(AlignedPointTVector)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/outofcore/include/pcl/outofcore/impl/octree_base_node.hpp#L354) · 推荐优化

点块驻留内存时已有批量坐标，可打包判盒后按原次序分派，递归和磁盘操作照旧。

源码中的主要遍历范围为 `i < 8`、`i < len`。

**批量操作**　并行判盒并用三轴比较生成八分区编号。

**验收**　用各桶掩码保持相对次序，区分点、指针与消息偏移，跳过判盒选项照旧。

## `outofcore::OutofcoreOctreeBaseNode::addDataToLeaf(vector<const PointT*>)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/outofcore/include/pcl/outofcore/impl/octree_base_node.hpp#L413) · 推荐优化

点块驻留内存时已有批量坐标，可打包判盒后按原次序分派，递归和磁盘操作照旧。

源码中的主要遍历范围为 `i < 8`、`i < len`。

**批量操作**　并行判盒并用三轴比较生成八分区编号。

**验收**　用各桶掩码保持相对次序，区分点、指针与消息偏移，跳过判盒选项照旧。

## `outofcore::OutofcoreOctreeBaseNode::addPointCloud`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/outofcore/include/pcl/outofcore/impl/octree_base_node.hpp#L500) · 暂缓优化

递归和磁盘读取可能只留下短尾块。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/outofcore/include/pcl/outofcore/impl/octree_base_node.hpp#L500)中的 `k<indices.size()`、`i<8` 核对批量边界。

**批量操作**　对已载入块做边界掩码和点筛选。

**复筛**　检查部分相交节点的实际载入量和边界扫描占比，长批次主导才做，整块直通则停。

## `outofcore::OutofcoreOctreeBaseNode::addDataAtMaxDepth`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/outofcore/include/pcl/outofcore/impl/octree_base_node.hpp#L619) · 推荐优化

点块驻留内存时已有批量坐标，可打包判盒后按原次序分派，递归和磁盘操作照旧。

源码中的遍历范围为 `i < len`。

**批量操作**　对已读点批量判盒并压缩保留点。

**验收**　核对位于上下面的点，抽样调用保持原序，分别记录读盘和判盒。

## `outofcore::OutofcoreOctreeBaseNode::subdividePoints`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/outofcore/include/pcl/outofcore/impl/octree_base_node.hpp#L675) · 推荐优化

节点中心固定，分区码可在逐桶提交之前独立计算。

源码中的主要遍历范围为 `i < 8`、`i < len`。

**批量操作**　并行判盒并用三轴比较生成八分区编号。

**验收**　用各桶掩码保持相对次序，区分点、指针与消息偏移，跳过判盒选项照旧。

## `outofcore::OutofcoreOctreeBaseNode::queryBBIncludes`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/outofcore/include/pcl/outofcore/impl/octree_base_node.hpp#L1495) · 推荐优化

点块驻留内存时已有批量坐标，可打包判盒后按原次序分派，递归和磁盘操作照旧。

源码中的主要遍历范围为 `i < 8`、`i < len`。

**批量操作**　对已读点批量判盒并压缩保留点。

**验收**　核对位于上下面的点，抽样调用保持原序，分别记录读盘和判盒。

## `outofcore::OutofcoreOctreeBaseNode::queryBBIncludes_subsample`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/outofcore/include/pcl/outofcore/impl/octree_base_node.hpp#L1634) · 推荐优化

点块驻留内存时已有批量坐标，可打包判盒后按原次序分派，递归和磁盘操作照旧。

源码中的主要遍历范围为 `i < 8`、`i < payload_->size()`、`i < numpick`。

**批量操作**　对已读点批量判盒并压缩保留点。

**验收**　核对位于上下面的点，抽样调用保持原序，分别记录读盘和判盒。

## `outofcore::OutofcoreOctreeBaseNode::sortOctantIndices`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/outofcore/include/pcl/outofcore/impl/octree_base_node.hpp#L1978) · 推荐优化

节点中心固定，分区码可在逐桶提交之前独立计算。

源码中的遍历范围为 `point_idx < input_cloud->data.size()`。

**批量操作**　并行判盒并用三轴比较生成八分区编号。

**验收**　用各桶掩码保持相对次序，区分点、指针与消息偏移，跳过判盒选项照旧。

## 本页定义

`outofcore/include/pcl/outofcore/impl/octree_base_node.hpp`

- [`template<typename ContainerT, typename PointT> std::uint64_t pcl::outofcore::OutofcoreOctreeBaseNode<ContainerT, PointT>::addDataToLeaf (const AlignedPointTVector& p, const bool skip_bb_check)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/outofcore/include/pcl/outofcore/impl/octree_base_node.hpp#L354)，代表函数。
- [`template<typename ContainerT, typename PointT> std::uint64_t pcl::outofcore::OutofcoreOctreeBaseNode<ContainerT, PointT>::addDataToLeaf (const std::vector<const PointT*>& p, const bool skip_bb_check)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/outofcore/include/pcl/outofcore/impl/octree_base_node.hpp#L413)，代表函数。
- [`template<typename ContainerT, typename PointT> std::uint64_t pcl::outofcore::OutofcoreOctreeBaseNode<ContainerT, PointT>::addPointCloud (const typename pcl::PCLPointCloud2::Ptr& input_cloud, const bool skip_bb_check)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/outofcore/include/pcl/outofcore/impl/octree_base_node.hpp#L500)，代表函数。
- [`template<typename ContainerT, typename PointT> std::uint64_t pcl::outofcore::OutofcoreOctreeBaseNode<ContainerT, PointT>::addDataAtMaxDepth (const AlignedPointTVector& p, const bool skip_bb_check)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/outofcore/include/pcl/outofcore/impl/octree_base_node.hpp#L619)，代表函数。
- [`template<typename ContainerT, typename PointT> void pcl::outofcore::OutofcoreOctreeBaseNode<ContainerT, PointT>::subdividePoints (const AlignedPointTVector &p, std::vector< AlignedPointTVector > &c, const bool skip_bb_check)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/outofcore/include/pcl/outofcore/impl/octree_base_node.hpp#L675)，代表函数。
- [`template<typename ContainerT, typename PointT> void pcl::outofcore::OutofcoreOctreeBaseNode<ContainerT, PointT>::queryBBIncludes (const Eigen::Vector3d& min_bb, const Eigen::Vector3d& max_bb, std::size_t query_depth, AlignedPointTVector& v)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/outofcore/include/pcl/outofcore/impl/octree_base_node.hpp#L1495)，代表函数。
- [`template<typename ContainerT, typename PointT> void pcl::outofcore::OutofcoreOctreeBaseNode<ContainerT, PointT>::queryBBIncludes_subsample (const Eigen::Vector3d& min_bb, const Eigen::Vector3d& max_bb, std::uint64_t query_depth, const double percent, AlignedPointTVector& dst)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/outofcore/include/pcl/outofcore/impl/octree_base_node.hpp#L1634)，代表函数。
- [`template<typename ContainerT, typename PointT> void pcl::outofcore::OutofcoreOctreeBaseNode<ContainerT, PointT>::sortOctantIndices (const pcl::PCLPointCloud2::Ptr &input_cloud, std::vector< pcl::Indices > &indices, const Eigen::Vector3d &mid_xyz)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/outofcore/include/pcl/outofcore/impl/octree_base_node.hpp#L1978)，代表函数。
