# 暂缓优化

本组共 1 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 暂缓原因 |
| --- | --- | --- | --- |
| [`geometry::MeshBase::remove`](analysis/mesh.md#geometrymeshbaseremove) | [`geometry/include/pcl/geometry/mesh_base.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/geometry/include/pcl/geometry/mesh_base.h#L1793) | 批量生成重编号和未删元素掩码 | 就地压缩的写入与后续删除判据可能别名。 |

## 定义归属

### `geometry::MeshBase::remove`

`geometry/include/pcl/geometry/mesh_base.h`

- 代表函数　[`template <class ElementContainerT, class DataContainerT, class IndexContainerT, class HasDataT> IndexContainerT pcl::geometry::MeshBase::remove(ElementContainerT& elements, DataContainerT& data_cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/geometry/include/pcl/geometry/mesh_base.h#L1793)
