# 逐文件覆盖

[模块总览](report.md)

各列与末列页数均按函数定义统计，含自有宏 0 个。

| 源码文件 | 函数定义数 | 推荐 | 暂缓 | 不做 | 依据或用途 |
| --- | --- | --- | --- | --- | --- |
| [`geometry/include/pcl/geometry/get_boundary.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/geometry/include/pcl/geometry/get_boundary.h) | 1 | 0 | 0 | 1 | [不做](not-planned.md#geometryincludepclgeometryget_boundaryh) 1 |
| [`geometry/include/pcl/geometry/impl/polygon_operations.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/geometry/include/pcl/geometry/impl/polygon_operations.hpp) | 2 | 2 | 0 | 0 | [多边形降维和简化](analysis/polygon.md) 2 |
| [`geometry/include/pcl/geometry/line_iterator.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/geometry/include/pcl/geometry/line_iterator.h) | 8 | 0 | 0 | 8 | [不做](not-planned.md#geometryincludepclgeometryline_iteratorh) 8 |
| [`geometry/include/pcl/geometry/mesh_base.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/geometry/include/pcl/geometry/mesh_base.h) | 141 | 1 | 1 | 139 | [网格索引与拓扑](analysis/mesh.md) 2 · [不做](not-planned.md#geometryincludepclgeometrymesh_baseh) 139 |
| [`geometry/include/pcl/geometry/mesh_conversion.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/geometry/include/pcl/geometry/mesh_conversion.h) | 2 | 0 | 0 | 2 | [不做](not-planned.md#geometryincludepclgeometrymesh_conversionh) 2 |
| [`geometry/include/pcl/geometry/mesh_elements.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/geometry/include/pcl/geometry/mesh_elements.h) | 3 | 0 | 0 | 3 | [不做](not-planned.md#geometryincludepclgeometrymesh_elementsh) 3 |
| [`geometry/include/pcl/geometry/mesh_indices.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/geometry/include/pcl/geometry/mesh_indices.h) | 16 | 0 | 0 | 16 | [不做](not-planned.md#geometryincludepclgeometrymesh_indicesh) 16 |
| [`geometry/include/pcl/geometry/mesh_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/geometry/include/pcl/geometry/mesh_io.h) | 3 | 0 | 0 | 3 | [不做](not-planned.md#geometryincludepclgeometrymesh_ioh) 3 |
| [`geometry/include/pcl/geometry/mesh_traits.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/geometry/include/pcl/geometry/mesh_traits.h) | 0 | 0 | 0 | 0 | 声明、类型或聚合头 |
| [`geometry/include/pcl/geometry/organized_index_iterator.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/geometry/include/pcl/geometry/organized_index_iterator.h) | 7 | 0 | 0 | 7 | [不做](not-planned.md#geometryincludepclgeometryorganized_index_iteratorh) 7 |
| [`geometry/include/pcl/geometry/planar_polygon.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/geometry/include/pcl/geometry/planar_polygon.h) | 10 | 0 | 0 | 10 | [不做](not-planned.md#geometryincludepclgeometryplanar_polygonh) 10 |
| [`geometry/include/pcl/geometry/polygon_mesh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/geometry/include/pcl/geometry/polygon_mesh.h) | 4 | 0 | 0 | 4 | [不做](not-planned.md#geometryincludepclgeometrypolygon_meshh) 4 |
| [`geometry/include/pcl/geometry/polygon_operations.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/geometry/include/pcl/geometry/polygon_operations.h) | 0 | 0 | 0 | 0 | 声明、类型或聚合头，见 [polygon_operations.hpp](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/geometry/include/pcl/geometry/impl/polygon_operations.hpp) |
| [`geometry/include/pcl/geometry/quad_mesh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/geometry/include/pcl/geometry/quad_mesh.h) | 3 | 0 | 0 | 3 | [不做](not-planned.md#geometryincludepclgeometryquad_meshh) 3 |
| [`geometry/include/pcl/geometry/triangle_mesh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/geometry/include/pcl/geometry/triangle_mesh.h) | 6 | 0 | 0 | 6 | [不做](not-planned.md#geometryincludepclgeometrytriangle_meshh) 6 |
| 合计 | 206 | 3 | 1 | 202 | 15 个文件 |
