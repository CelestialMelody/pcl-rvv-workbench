# VTK 与点云互转

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

核对各自的数据类型、缓冲所有权和通知要求，保留逐点接口作对照。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `io::vtkPolyDataToPointCloud`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/vtk_lib_io.hpp#L70) · 暂缓优化

写入端可能已整块复制或要求逐项 VTK 调用。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/vtk_lib_io.hpp#L70)中的 `d < fields.size()`、`i < cloud.size()` 核对批量边界。

**批量操作**　按块抽取固定字段并重排点记录。

**复筛**　检查实际字段碎片和可写缓冲，短复制密集且可直接写才做，否则停。

## `io::vtkStructuredGridToPointCloud`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/vtk_lib_io.hpp#L159) · 暂缓优化

写入端可能已整块复制或要求逐项 VTK 调用。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/vtk_lib_io.hpp#L159)中的 `d < fields.size()`、`i < cloud.width`、`j < cloud.height` 核对批量边界。

**批量操作**　按块抽取固定字段并重排点记录。

**复筛**　检查实际字段碎片和可写缓冲，短复制密集且可直接写才做，否则停。

## `io::pointCloudTovtkPolyData(PointCloud)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/vtk_lib_io.hpp#L285) · 暂缓优化

写入端可能已整块复制或要求逐项 VTK 调用。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/vtk_lib_io.hpp#L285)中的 `i < nr_points`、`d < fields.size()`、`i < cloud.size()` 核对批量边界。

**批量操作**　按块抽取固定字段并重排点记录。

**复筛**　检查实际字段碎片和可写缓冲，短复制密集且可直接写才做，否则停。

## `io::pointCloudTovtkStructuredGrid`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/vtk_lib_io.hpp#L393) · 暂缓优化

写入端可能已整块复制或要求逐项 VTK 调用。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/vtk_lib_io.hpp#L393)中的 `i < cloud.width`、`j < cloud.height`、`d < fields.size()` 核对批量边界。

**批量操作**　按块抽取固定字段并重排点记录。

**复筛**　检查实际字段碎片和可写缓冲，短复制密集且可直接写才做，否则停。

## `ImageGrabberBase::ImageGrabberImpl::getCloudVTK`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L470) · 暂缓优化

设备端映射、SDK 调用和 CPU 算术的界面不同。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L470)中的 `y < dims[1]`、`x < dims[0]` 核对批量边界。

**批量操作**　分块处理帧坐标与属性搬运。

**复筛**　查对应设备配置下是否给出可直接访问的长缓冲，能按行读写则做，需逐点外部查询则停。

## `io::vtk2mesh`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vtk_lib_io.cpp#L245) · 暂缓优化

写入端可能已整块复制或要求逐项 VTK 调用。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vtk_lib_io.cpp#L245)中的 `i < mesh_points->GetNumberOfPoints()`、`mesh_polygons->GetNextCell(nr_cell_points, cell_points)`、`i < nr_cell_points` 核对批量边界。

**批量操作**　按块抽取固定字段并重排点记录。

**复筛**　检查实际字段碎片和可写缓冲，短复制密集且可直接写才做，否则停。

## `io::mesh2vtk`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vtk_lib_io.cpp#L423) · 暂缓优化

写入端可能已整块复制或要求逐项 VTK 调用。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vtk_lib_io.cpp#L423)中的 `d < static_cast<int>(mesh.cloud.fields.size())`、`cp < static_cast<vtkIdType>(nr_points)`、`i < nr_polygons`、`j < nr_points_in_polygon` 核对批量边界。

**批量操作**　按块抽取固定字段并重排点记录。

**复筛**　检查实际字段碎片和可写缓冲，短复制密集且可直接写才做，否则停。

## `io::pointCloudTovtkPolyData(PCLPointCloud2Ptr)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vtk_lib_io.cpp#L556) · 暂缓优化

写入端可能已整块复制或要求逐项 VTK 调用。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vtk_lib_io.cpp#L556)中的 `point_idx < cloud->width * cloud->height` 核对批量边界。

**批量操作**　按块抽取固定字段并重排点记录。

**复筛**　检查实际字段碎片和可写缓冲，短复制密集且可直接写才做，否则停。

## 本页定义

`io/include/pcl/io/impl/vtk_lib_io.hpp`

- [`template <typename PointT> void pcl::io::vtkPolyDataToPointCloud (vtkPolyData* const polydata, pcl::PointCloud<PointT>& cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/vtk_lib_io.hpp#L70)，代表函数。
- [`template <typename PointT> void pcl::io::vtkStructuredGridToPointCloud (vtkStructuredGrid* const structured_grid, pcl::PointCloud<PointT>& cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/vtk_lib_io.hpp#L159)，代表函数。
- [`template <typename PointT> void pcl::io::pointCloudTovtkPolyData (const pcl::PointCloud<PointT>& cloud, vtkPolyData* const pdata)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/vtk_lib_io.hpp#L285)，代表函数。
- [`template <typename PointT> void pcl::io::pointCloudTovtkStructuredGrid (const pcl::PointCloud<PointT>& cloud, vtkStructuredGrid* const structured_grid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/vtk_lib_io.hpp#L393)，代表函数。

`io/src/image_grabber.cpp`

- [`bool pcl::ImageGrabberBase::ImageGrabberImpl::getCloudVTK (std::size_t idx, pcl::PCLPointCloud2 &blob, Eigen::Vector4f &origin, Eigen::Quaternionf &orientation) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L470)，代表函数。

`io/src/vtk_lib_io.cpp`

- [`int pcl::io::vtk2mesh (const vtkSmartPointer<vtkPolyData>& poly_data, pcl::PolygonMesh& mesh)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vtk_lib_io.cpp#L245)，代表函数。
- [`int pcl::io::mesh2vtk (const pcl::PolygonMesh& mesh, vtkSmartPointer<vtkPolyData>& poly_data)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vtk_lib_io.cpp#L423)，代表函数。
- [`void pcl::io::pointCloudTovtkPolyData(const pcl::PCLPointCloud2Ptr& cloud, vtkSmartPointer<vtkPolyData>& poly_data)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vtk_lib_io.cpp#L556)，代表函数。
