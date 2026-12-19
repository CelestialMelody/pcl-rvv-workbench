# 推荐优化

本组共 7 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 推荐理由 |
| --- | --- | --- | --- |
| [`outofcore::OutofcoreOctreeBaseNode::addDataToLeaf(AlignedPointTVector)`](analysis/partition.md#outofcoreoutofcoreoctreebasenodeadddatatoleafalignedpointtvector) | [`outofcore/include/pcl/outofcore/impl/octree_base_node.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/outofcore/include/pcl/outofcore/impl/octree_base_node.hpp#L354) | 并行判盒并用三轴比较生成八分区编号 | 点块驻留内存时已有批量坐标，可打包判盒后按原次序分派，递归和磁盘操作照旧。 |
| [`outofcore::OutofcoreOctreeBaseNode::addDataToLeaf(vector<const PointT*>)`](analysis/partition.md#outofcoreoutofcoreoctreebasenodeadddatatoleafvectorconst-pointt) | [`outofcore/include/pcl/outofcore/impl/octree_base_node.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/outofcore/include/pcl/outofcore/impl/octree_base_node.hpp#L413) | 并行判盒并用三轴比较生成八分区编号 | 点块驻留内存时已有批量坐标，可打包判盒后按原次序分派，递归和磁盘操作照旧。 |
| [`outofcore::OutofcoreOctreeBaseNode::addDataAtMaxDepth`](analysis/partition.md#outofcoreoutofcoreoctreebasenodeadddataatmaxdepth) | [`outofcore/include/pcl/outofcore/impl/octree_base_node.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/outofcore/include/pcl/outofcore/impl/octree_base_node.hpp#L619) | 对已读点批量判盒并压缩保留点 | 点块驻留内存时已有批量坐标，可打包判盒后按原次序分派，递归和磁盘操作照旧。 |
| [`outofcore::OutofcoreOctreeBaseNode::subdividePoints`](analysis/partition.md#outofcoreoutofcoreoctreebasenodesubdividepoints) | [`outofcore/include/pcl/outofcore/impl/octree_base_node.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/outofcore/include/pcl/outofcore/impl/octree_base_node.hpp#L675) | 并行判盒并用三轴比较生成八分区编号 | 节点中心固定，分区码可在逐桶提交之前独立计算。 |
| [`outofcore::OutofcoreOctreeBaseNode::queryBBIncludes`](analysis/partition.md#outofcoreoutofcoreoctreebasenodequerybbincludes) | [`outofcore/include/pcl/outofcore/impl/octree_base_node.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/outofcore/include/pcl/outofcore/impl/octree_base_node.hpp#L1495) | 对已读点批量判盒并压缩保留点 | 点块驻留内存时已有批量坐标，可打包判盒后按原次序分派，递归和磁盘操作照旧。 |
| [`outofcore::OutofcoreOctreeBaseNode::queryBBIncludes_subsample`](analysis/partition.md#outofcoreoutofcoreoctreebasenodequerybbincludes_subsample) | [`outofcore/include/pcl/outofcore/impl/octree_base_node.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/outofcore/include/pcl/outofcore/impl/octree_base_node.hpp#L1634) | 对已读点批量判盒并压缩保留点 | 点块驻留内存时已有批量坐标，可打包判盒后按原次序分派，递归和磁盘操作照旧。 |
| [`outofcore::OutofcoreOctreeBaseNode::sortOctantIndices`](analysis/partition.md#outofcoreoutofcoreoctreebasenodesortoctantindices) | [`outofcore/include/pcl/outofcore/impl/octree_base_node.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/outofcore/include/pcl/outofcore/impl/octree_base_node.hpp#L1978) | 并行判盒并用三轴比较生成八分区编号 | 节点中心固定，分区码可在逐桶提交之前独立计算。 |

## 定义归属

### `outofcore::OutofcoreOctreeBaseNode::addDataToLeaf(AlignedPointTVector)`

`outofcore/include/pcl/outofcore/impl/octree_base_node.hpp`

- 代表函数　[`template<typename ContainerT, typename PointT> std::uint64_t pcl::outofcore::OutofcoreOctreeBaseNode<ContainerT, PointT>::addDataToLeaf (const AlignedPointTVector& p, const bool skip_bb_check)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/outofcore/include/pcl/outofcore/impl/octree_base_node.hpp#L354)

### `outofcore::OutofcoreOctreeBaseNode::addDataToLeaf(vector<const PointT*>)`

`outofcore/include/pcl/outofcore/impl/octree_base_node.hpp`

- 代表函数　[`template<typename ContainerT, typename PointT> std::uint64_t pcl::outofcore::OutofcoreOctreeBaseNode<ContainerT, PointT>::addDataToLeaf (const std::vector<const PointT*>& p, const bool skip_bb_check)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/outofcore/include/pcl/outofcore/impl/octree_base_node.hpp#L413)

### `outofcore::OutofcoreOctreeBaseNode::addDataAtMaxDepth`

`outofcore/include/pcl/outofcore/impl/octree_base_node.hpp`

- 代表函数　[`template<typename ContainerT, typename PointT> std::uint64_t pcl::outofcore::OutofcoreOctreeBaseNode<ContainerT, PointT>::addDataAtMaxDepth (const AlignedPointTVector& p, const bool skip_bb_check)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/outofcore/include/pcl/outofcore/impl/octree_base_node.hpp#L619)

### `outofcore::OutofcoreOctreeBaseNode::subdividePoints`

`outofcore/include/pcl/outofcore/impl/octree_base_node.hpp`

- 代表函数　[`template<typename ContainerT, typename PointT> void pcl::outofcore::OutofcoreOctreeBaseNode<ContainerT, PointT>::subdividePoints (const AlignedPointTVector &p, std::vector< AlignedPointTVector > &c, const bool skip_bb_check)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/outofcore/include/pcl/outofcore/impl/octree_base_node.hpp#L675)

### `outofcore::OutofcoreOctreeBaseNode::queryBBIncludes`

`outofcore/include/pcl/outofcore/impl/octree_base_node.hpp`

- 代表函数　[`template<typename ContainerT, typename PointT> void pcl::outofcore::OutofcoreOctreeBaseNode<ContainerT, PointT>::queryBBIncludes (const Eigen::Vector3d& min_bb, const Eigen::Vector3d& max_bb, std::size_t query_depth, AlignedPointTVector& v)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/outofcore/include/pcl/outofcore/impl/octree_base_node.hpp#L1495)

### `outofcore::OutofcoreOctreeBaseNode::queryBBIncludes_subsample`

`outofcore/include/pcl/outofcore/impl/octree_base_node.hpp`

- 代表函数　[`template<typename ContainerT, typename PointT> void pcl::outofcore::OutofcoreOctreeBaseNode<ContainerT, PointT>::queryBBIncludes_subsample (const Eigen::Vector3d& min_bb, const Eigen::Vector3d& max_bb, std::uint64_t query_depth, const double percent, AlignedPointTVector& dst)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/outofcore/include/pcl/outofcore/impl/octree_base_node.hpp#L1634)

### `outofcore::OutofcoreOctreeBaseNode::sortOctantIndices`

`outofcore/include/pcl/outofcore/impl/octree_base_node.hpp`

- 代表函数　[`template<typename ContainerT, typename PointT> void pcl::outofcore::OutofcoreOctreeBaseNode<ContainerT, PointT>::sortOctantIndices (const pcl::PCLPointCloud2::Ptr &input_cloud, std::vector< pcl::Indices > &indices, const Eigen::Vector3d &mid_xyz)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/outofcore/include/pcl/outofcore/impl/octree_base_node.hpp#L1978)
