# 暂缓优化

本组共 9 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 暂缓原因 |
| --- | --- | --- | --- |
| [`visualization::PCLVisualizer::addPointCloudNormals`](analysis/points.md#visualizationpclvisualizeraddpointcloudnormals) | [`visualization/include/pcl/visualization/impl/pcl_visualizer.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/pcl_visualizer.hpp#L865) | 跨样本计算线段端点并成批填充 | VTK 插入和连接编号可能依赖逐次返回值。 |
| [`visualization::PCLVisualizer::addPointCloudPrincipalCurvatures`](analysis/points.md#visualizationpclvisualizeraddpointcloudprincipalcurvatures) | [`visualization/include/pcl/visualization/impl/pcl_visualizer.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/pcl_visualizer.hpp#L1005) | 跨样本计算线段端点并成批填充 | VTK 插入和连接编号可能依赖逐次返回值。 |
| [`visualization::PCLVisualizer::addPointCloudIntensityGradients`](analysis/points.md#visualizationpclvisualizeraddpointcloudintensitygradients) | [`visualization/include/pcl/visualization/impl/pcl_visualizer.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/pcl_visualizer.hpp#L1109) | 跨样本计算线段端点并成批填充 | VTK 插入和连接编号可能依赖逐次返回值。 |
| [`visualization::PCLVisualizer::addCorrespondences(vector<int>)`](analysis/points.md#visualizationpclvisualizeraddcorrespondencesvectorint) | [`visualization/include/pcl/visualization/impl/pcl_visualizer.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/pcl_visualizer.hpp#L1181) | 跨样本计算线段端点并成批填充 | VTK 插入和连接编号可能依赖逐次返回值。 |
| [`visualization::PCLVisualizer::addCorrespondences(Correspondences)`](analysis/points.md#visualizationpclvisualizeraddcorrespondencescorrespondences) | [`visualization/include/pcl/visualization/impl/pcl_visualizer.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/pcl_visualizer.hpp#L1204) | 跨样本计算线段端点并成批填充 | VTK 插入和连接编号可能依赖逐次返回值。 |
| [`visualization::PointCloudGeometryHandlerSurfaceNormal::getGeometry`](analysis/vtk.md#visualizationpointcloudgeometryhandlersurfacenormalgetgeometry) | [`visualization/include/pcl/visualization/impl/point_cloud_geometry_handlers.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/point_cloud_geometry_handlers.hpp#L137) | 批量提取三分量并交错写 VTK | 逐点调用 VTK 接口，须先确认可写数组布局、所有权和修改通知。 |
| [`visualization::PointCloudGeometryHandlerCustom::getGeometry`](analysis/vtk.md#visualizationpointcloudgeometryhandlercustomgetgeometry) | [`visualization/include/pcl/visualization/point_cloud_geometry_handlers.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/point_cloud_geometry_handlers.h#L271) | 批量提取三分量并交错写 VTK | 逐点调用 VTK 接口，须先确认可写数组布局、所有权和修改通知。 |
| [`visualization::details::fillCells`](analysis/vtk.md#visualizationdetailsfillcells) | [`visualization/src/pcl_visualizer.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/pcl_visualizer.cpp#L126) | 预计算颜色或索引后成块写入 VTK | 标签映射或逐项插入可能要求保持状态。 |
| [`visualization::PointCloudGeometryHandler::getGeometry`](analysis/vtk.md#visualizationpointcloudgeometryhandlergetgeometry) | [`visualization/src/point_cloud_handlers.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/point_cloud_handlers.cpp#L607) | 批量提取三分量并交错写 VTK | 原路径逐点调用 VTK，能否直接写等价底层数组待查。 |

## 定义归属

### `visualization::PCLVisualizer::addPointCloudNormals`

`visualization/include/pcl/visualization/impl/pcl_visualizer.hpp`

- 代表函数　[`template <typename PointT, typename PointNT> bool pcl::visualization::PCLVisualizer::addPointCloudNormals ( const typename pcl::PointCloud<PointT>::ConstPtr &cloud, const typename pcl::PointCloud<PointNT>::ConstPtr &normals, int level, float scale, const std::string &id, int viewport)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/pcl_visualizer.hpp#L865)

### `visualization::PCLVisualizer::addPointCloudPrincipalCurvatures`

`visualization/include/pcl/visualization/impl/pcl_visualizer.hpp`

- 代表函数　[`template <typename PointT, typename PointNT> bool pcl::visualization::PCLVisualizer::addPointCloudPrincipalCurvatures ( const typename pcl::PointCloud<PointT>::ConstPtr &cloud, const typename pcl::PointCloud<PointNT>::ConstPtr &normals, const pcl::PointCloud<pcl::PrincipalCurvatures>::ConstPtr &pcs, int level, float scale, const std::string &id, int viewport)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/pcl_visualizer.hpp#L1005)

### `visualization::PCLVisualizer::addPointCloudIntensityGradients`

`visualization/include/pcl/visualization/impl/pcl_visualizer.hpp`

- 代表函数　[`template <typename PointT, typename GradientT> bool pcl::visualization::PCLVisualizer::addPointCloudIntensityGradients ( const typename pcl::PointCloud<PointT>::ConstPtr &cloud, const typename pcl::PointCloud<GradientT>::ConstPtr &gradients, int level, double scale, const std::string &id, int viewport)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/pcl_visualizer.hpp#L1109)

### `visualization::PCLVisualizer::addCorrespondences(vector<int>)`

`visualization/include/pcl/visualization/impl/pcl_visualizer.hpp`

- 代表函数　[`template <typename PointT> bool pcl::visualization::PCLVisualizer::addCorrespondences ( const typename pcl::PointCloud<PointT>::ConstPtr &source_points, const typename pcl::PointCloud<PointT>::ConstPtr &target_points, const std::vector<int> &correspondences, const std::string &id, int viewport)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/pcl_visualizer.hpp#L1181)

### `visualization::PCLVisualizer::addCorrespondences(Correspondences)`

`visualization/include/pcl/visualization/impl/pcl_visualizer.hpp`

- 代表函数　[`template <typename PointT> bool pcl::visualization::PCLVisualizer::addCorrespondences ( const typename pcl::PointCloud<PointT>::ConstPtr &source_points, const typename pcl::PointCloud<PointT>::ConstPtr &target_points, const pcl::Correspondences &correspondences, int nth, const std::string &id, int viewport, bool overwrite)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/pcl_visualizer.hpp#L1204)

### `visualization::PointCloudGeometryHandlerSurfaceNormal::getGeometry`

`visualization/include/pcl/visualization/impl/point_cloud_geometry_handlers.hpp`

- 代表函数　[`template <typename PointT> void pcl::visualization::PointCloudGeometryHandlerSurfaceNormal<PointT>::getGeometry (vtkSmartPointer<vtkPoints> &points) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/point_cloud_geometry_handlers.hpp#L137)

### `visualization::PointCloudGeometryHandlerCustom::getGeometry`

`visualization/include/pcl/visualization/point_cloud_geometry_handlers.h`

- 代表函数　[`virtual void pcl::visualization::PointCloudGeometryHandlerCustom::getGeometry (vtkSmartPointer<vtkPoints> &points) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/point_cloud_geometry_handlers.h#L271)

### `visualization::details::fillCells`

`visualization/src/pcl_visualizer.cpp`

- 代表函数　[`vtkIdType pcl::visualization::details::fillCells(std::vector<int>& lookup, const std::vector<pcl::Vertices>& vertices, vtkSmartPointer<vtkCellArray> cell_array, int max_size_of_polygon)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/pcl_visualizer.cpp#L126)

### `visualization::PointCloudGeometryHandler::getGeometry`

`visualization/src/point_cloud_handlers.cpp`

- 代表函数　[`void pcl::visualization::PointCloudGeometryHandler<pcl::PCLPointCloud2>::getGeometry (vtkSmartPointer<vtkPoints> &points) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/point_cloud_handlers.cpp#L607)
