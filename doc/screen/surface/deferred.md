# 暂缓优化

本组共 12 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 暂缓原因 |
| --- | --- | --- | --- |
| [`GridProjection::getVectorAtPoint`](analysis/surface.md#gridprojectiongetvectoratpoint) | [`surface/include/pcl/surface/impl/grid_projection.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/grid_projection.hpp#L350) | 批算邻点距离及高斯权重 | 间接读和逐点 pow 的成本可能覆盖乘加收益。 |
| [`GridProjection::getVectorAtPointKNN`](analysis/surface.md#gridprojectiongetvectoratpointknn) | [`surface/include/pcl/surface/impl/grid_projection.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/grid_projection.hpp#L395) | 批算邻点距离及高斯权重 | 间接读和逐点 pow 的成本可能覆盖乘加收益。 |
| [`GridProjection::getMagAtPoint`](analysis/surface.md#gridprojectiongetmagatpoint) | [`surface/include/pcl/surface/impl/grid_projection.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/grid_projection.hpp#L429) | 批算邻点距离及高斯权重 | 间接读和逐点 pow 的成本可能覆盖乘加收益。 |
| [`OrganizedFastMesh::makeQuadMesh`](analysis/surface.md#organizedfastmeshmakequadmesh) | [`surface/include/pcl/surface/impl/organized_fast_mesh.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/organized_fast_mesh.hpp#L98) | 按列先生成网格顶点有效掩码 | 跨边测试和拓扑写入可能主导。 |
| [`OrganizedFastMesh::makeRightCutMesh`](analysis/surface.md#organizedfastmeshmakerightcutmesh) | [`surface/include/pcl/surface/impl/organized_fast_mesh.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/organized_fast_mesh.hpp#L135) | 按列先生成网格顶点有效掩码 | 跨边测试和拓扑写入可能主导。 |
| [`OrganizedFastMesh::makeLeftCutMesh`](analysis/surface.md#organizedfastmeshmakeleftcutmesh) | [`surface/include/pcl/surface/impl/organized_fast_mesh.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/organized_fast_mesh.hpp#L176) | 按列先生成网格顶点有效掩码 | 跨边测试和拓扑写入可能主导。 |
| [`OrganizedFastMesh::makeAdaptiveCutMesh`](analysis/surface.md#organizedfastmeshmakeadaptivecutmesh) | [`surface/include/pcl/surface/impl/organized_fast_mesh.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/organized_fast_mesh.hpp#L217) | 按列先生成网格顶点有效掩码 | 跨边测试和拓扑写入可能主导。 |
| [`SurfelSmoothing::smoothCloudIteration`](analysis/surface.md#surfelsmoothingsmoothclouditeration) | [`surface/include/pcl/surface/impl/surfel_smoothing.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/surfel_smoothing.hpp#L80) | 批处理已知邻域的投影、距离和权重 | 邻域大小、权重回调与外部求解的占比尚未分清。 |
| [`SurfelSmoothing::smoothPoint`](analysis/surface.md#surfelsmoothingsmoothpoint) | [`surface/include/pcl/surface/impl/surfel_smoothing.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/surfel_smoothing.hpp#L156) | 批处理已知邻域的投影、距离和权重 | 邻域大小、权重回调与外部求解的占比尚未分清。 |
| [`EarClipping::isEar`](analysis/ears.md#earclippingisear) | [`surface/src/ear_clipping.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/ear_clipping.cpp#L150) | 按块测试其余顶点是否进入当前三角形 | 首个命中即退出，预取整批可能做多余测试。 |
| [`on_nurbs::NurbsTools::computeBoundingBox(ON_NurbsCurve)`](analysis/nurbs.md#on_nurbsnurbstoolscomputeboundingboxon_nurbscurve) | [`surface/src/on_nurbs/nurbs_tools.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L228) | 批量读取控制点并求坐标边界 | 控制点由外部 GetCV 逐个提供，直接访问的等价性待核。 |
| [`on_nurbs::NurbsTools::computeBoundingBox(ON_NurbsSurface)`](analysis/nurbs.md#on_nurbsnurbstoolscomputeboundingboxon_nurbssurface) | [`surface/src/on_nurbs/nurbs_tools.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L256) | 批量读取控制点并求坐标边界 | 控制点由外部 GetCV 逐个提供，直接访问的等价性待核。 |

## 定义归属

### `GridProjection::getVectorAtPoint`

`surface/include/pcl/surface/impl/grid_projection.hpp`

- 代表函数　[`template <typename PointNT> void pcl::GridProjection<PointNT>::getVectorAtPoint (const Eigen::Vector4f &p, pcl::Indices &pt_union_indices, Eigen::Vector3f &vo)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/grid_projection.hpp#L350)

### `GridProjection::getVectorAtPointKNN`

`surface/include/pcl/surface/impl/grid_projection.hpp`

- 代表函数　[`template <typename PointNT> void pcl::GridProjection<PointNT>::getVectorAtPointKNN (const Eigen::Vector4f &p, pcl::Indices &k_indices, std::vector <float> &k_squared_distances, Eigen::Vector3f &vo)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/grid_projection.hpp#L395)

### `GridProjection::getMagAtPoint`

`surface/include/pcl/surface/impl/grid_projection.hpp`

- 代表函数　[`template <typename PointNT> double pcl::GridProjection<PointNT>::getMagAtPoint (const Eigen::Vector4f &p, const pcl::Indices &pt_union_indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/grid_projection.hpp#L429)

### `OrganizedFastMesh::makeQuadMesh`

`surface/include/pcl/surface/impl/organized_fast_mesh.hpp`

- 代表函数　[`template <typename PointInT> void pcl::OrganizedFastMesh<PointInT>::makeQuadMesh (std::vector<pcl::Vertices>& polygons)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/organized_fast_mesh.hpp#L98)

### `OrganizedFastMesh::makeRightCutMesh`

`surface/include/pcl/surface/impl/organized_fast_mesh.hpp`

- 代表函数　[`template <typename PointInT> void pcl::OrganizedFastMesh<PointInT>::makeRightCutMesh (std::vector<pcl::Vertices>& polygons)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/organized_fast_mesh.hpp#L135)

### `OrganizedFastMesh::makeLeftCutMesh`

`surface/include/pcl/surface/impl/organized_fast_mesh.hpp`

- 代表函数　[`template <typename PointInT> void pcl::OrganizedFastMesh<PointInT>::makeLeftCutMesh (std::vector<pcl::Vertices>& polygons)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/organized_fast_mesh.hpp#L176)

### `OrganizedFastMesh::makeAdaptiveCutMesh`

`surface/include/pcl/surface/impl/organized_fast_mesh.hpp`

- 代表函数　[`template <typename PointInT> void pcl::OrganizedFastMesh<PointInT>::makeAdaptiveCutMesh (std::vector<pcl::Vertices>& polygons)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/organized_fast_mesh.hpp#L217)

### `SurfelSmoothing::smoothCloudIteration`

`surface/include/pcl/surface/impl/surfel_smoothing.hpp`

- 代表函数　[`template <typename PointT, typename PointNT> float pcl::SurfelSmoothing<PointT, PointNT>::smoothCloudIteration (PointCloudInPtr &output_positions, NormalCloudPtr &output_normals)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/surfel_smoothing.hpp#L80)

### `SurfelSmoothing::smoothPoint`

`surface/include/pcl/surface/impl/surfel_smoothing.hpp`

- 代表函数　[`template <typename PointT, typename PointNT> void pcl::SurfelSmoothing<PointT, PointNT>::smoothPoint (std::size_t &point_index, PointT &output_point, PointNT &output_normal)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/surfel_smoothing.hpp#L156)

### `EarClipping::isEar`

`surface/src/ear_clipping.cpp`

- 代表函数　[`bool pcl::EarClipping::isEar (int u, int v, int w, const Indices& vertices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/ear_clipping.cpp#L150)

### `on_nurbs::NurbsTools::computeBoundingBox(ON_NurbsCurve)`

`surface/src/on_nurbs/nurbs_tools.cpp`

- 代表函数　[`void pcl::on_nurbs::NurbsTools::computeBoundingBox (const ON_NurbsCurve &nurbs, Eigen::Vector3d &_min, Eigen::Vector3d &_max)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L228)

### `on_nurbs::NurbsTools::computeBoundingBox(ON_NurbsSurface)`

`surface/src/on_nurbs/nurbs_tools.cpp`

- 代表函数　[`void pcl::on_nurbs::NurbsTools::computeBoundingBox (const ON_NurbsSurface &nurbs, Eigen::Vector3d &_min, Eigen::Vector3d &_max)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L256)
