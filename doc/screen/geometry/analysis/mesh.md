# 网格索引与拓扑

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

仅对已有的顺序索引序列考虑分组比较，拓扑修改仍走原实现。

检查删除标记、半边反向关系和索引有效性。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `geometry::MeshBase::isEqualTopology`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/geometry/include/pcl/geometry/mesh_base.h#L595) · 推荐优化

两份拓扑表对应位置一一比较，按块找差异仍可块间早退。

源码中的主要遍历范围为 `i < this->sizeVertices()`、`i < this->sizeHalfEdges()`、`i < this->sizeFaces()`。

**批量操作**　成批比较对应拓扑下标并归约不一致标志。

**验收**　任一不一致即返回假，按块早退，覆盖首项和末项不等。

## `geometry::MeshBase::remove`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/geometry/include/pcl/geometry/mesh_base.h#L1793) · 暂缓优化

就地压缩的写入与后续删除判据可能别名。

源码中的遍历范围为 `it_ind_new != it_ind_new_end`。

**批量操作**　批量生成重编号和未删元素掩码。

**复筛**　核对各容器 isDeleted 读取位置是否会被当前块的元素及数据搬移改写。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## 本页定义

`geometry/include/pcl/geometry/mesh_base.h`

- [`bool pcl::geometry::MeshBase::isEqualTopology(const Self& other) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/geometry/include/pcl/geometry/mesh_base.h#L595)，代表函数。
- [`template <class ElementContainerT, class DataContainerT, class IndexContainerT, class HasDataT> IndexContainerT pcl::geometry::MeshBase::remove(ElementContainerT& elements, DataContainerT& data_cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/geometry/include/pcl/geometry/mesh_base.h#L1793)，代表函数。
