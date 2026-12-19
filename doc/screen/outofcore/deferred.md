# 暂缓优化

本组共 1 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 暂缓原因 |
| --- | --- | --- | --- |
| [`outofcore::OutofcoreOctreeBaseNode::addPointCloud`](analysis/partition.md#outofcoreoutofcoreoctreebasenodeaddpointcloud) | [`outofcore/include/pcl/outofcore/impl/octree_base_node.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/outofcore/include/pcl/outofcore/impl/octree_base_node.hpp#L500) | 对已载入块做边界掩码和点筛选 | 递归和磁盘读取可能只留下短尾块。 |

## 定义归属

### `outofcore::OutofcoreOctreeBaseNode::addPointCloud`

`outofcore/include/pcl/outofcore/impl/octree_base_node.hpp`

- 代表函数　[`template<typename ContainerT, typename PointT> std::uint64_t pcl::outofcore::OutofcoreOctreeBaseNode<ContainerT, PointT>::addPointCloud (const typename pcl::PCLPointCloud2::Ptr& input_cloud, const bool skip_bb_check)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/outofcore/include/pcl/outofcore/impl/octree_base_node.hpp#L500)
