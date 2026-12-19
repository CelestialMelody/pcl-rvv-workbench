# 推荐优化

本组共 3 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 推荐理由 |
| --- | --- | --- | --- |
| [`approximatePolygon`](analysis/polygon.md#approximatepolygon) | [`geometry/include/pcl/geometry/impl/polygon_operations.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/geometry/include/pcl/geometry/impl/polygon_operations.hpp#L43) | 批量投影轮廓并反变换简化顶点 | 简化前后的矩阵在各自扫描中固定。 |
| [`approximatePolygon2D`](analysis/polygon.md#approximatepolygon2d) | [`geometry/include/pcl/geometry/impl/polygon_operations.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/geometry/include/pcl/geometry/impl/polygon_operations.hpp#L79) | 批量寻找最远端点和区间最大偏差 | 闭环两次极值查找及固定区间的偏差比较各自有独立输入。 |
| [`geometry::MeshBase::isEqualTopology`](analysis/mesh.md#geometrymeshbaseisequaltopology) | [`geometry/include/pcl/geometry/mesh_base.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/geometry/include/pcl/geometry/mesh_base.h#L595) | 成批比较对应拓扑下标并归约不一致标志 | 两份拓扑表对应位置一一比较，按块找差异仍可块间早退。 |

## 定义归属

### `approximatePolygon`

`geometry/include/pcl/geometry/impl/polygon_operations.hpp`

- 代表函数　[`template <typename PointT> void pcl::approximatePolygon(const PlanarPolygon<PointT>& polygon, PlanarPolygon<PointT>& approx_polygon, float threshold, bool refine, bool closed)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/geometry/include/pcl/geometry/impl/polygon_operations.hpp#L43)

### `approximatePolygon2D`

`geometry/include/pcl/geometry/impl/polygon_operations.hpp`

- 代表函数　[`template <typename PointT> void pcl::approximatePolygon2D(const typename pcl::PointCloud<PointT>::VectorType& polygon, typename pcl::PointCloud<PointT>::VectorType& approx_polygon, float threshold, bool refine, bool closed)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/geometry/include/pcl/geometry/impl/polygon_operations.hpp#L79)

### `geometry::MeshBase::isEqualTopology`

`geometry/include/pcl/geometry/mesh_base.h`

- 代表函数　[`bool pcl::geometry::MeshBase::isEqualTopology(const Self& other) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/geometry/include/pcl/geometry/mesh_base.h#L595)
