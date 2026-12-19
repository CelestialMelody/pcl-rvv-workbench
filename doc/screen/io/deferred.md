# 暂缓优化

本组共 18 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 暂缓原因 |
| --- | --- | --- | --- |
| [`octree::ColorCoding::encodeAverageOfPoints`](analysis/coding.md#octreecolorcodingencodeaverageofpoints) | [`io/include/pcl/compression/color_coding.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/color_coding.h#L154) | 按叶批算通道平均、差值或量化恢复 | 叶内可用长度受压缩分辨率和体素降采样限制。 |
| [`octree::ColorCoding::encodePoints`](analysis/coding.md#octreecolorcodingencodepoints) | [`io/include/pcl/compression/color_coding.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/color_coding.h#L200) | 按叶批算通道平均、差值或量化恢复 | 叶内可用长度受压缩分辨率和体素降采样限制。 |
| [`octree::ColorCoding::decodePoints`](analysis/coding.md#octreecolorcodingdecodepoints) | [`io/include/pcl/compression/color_coding.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/color_coding.h#L277) | 按叶批算通道平均、差值或量化恢复 | 叶内可用长度受压缩分辨率和体素降采样限制。 |
| [`octree::PointCoding::encodePoints`](analysis/coding.md#octreepointcodingencodepoints) | [`io/include/pcl/compression/point_coding.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/point_coding.h#L124) | 按叶批算通道平均、差值或量化恢复 | 叶内可用长度受压缩分辨率和体素降采样限制。 |
| [`octree::PointCoding::decodePoints`](analysis/coding.md#octreepointcodingdecodepoints) | [`io/include/pcl/compression/point_coding.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/point_coding.h#L154) | 按叶批算通道平均、差值或量化恢复 | 叶内可用长度受压缩分辨率和体素降采样限制。 |
| [`io::MedianBuffer::push`](analysis/buffers.md#iomedianbufferpush) | [`io/include/pcl/io/impl/buffers.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/buffers.hpp#L149) | 按像素并行比较和移动有序窗口 | 每个像素的插入位置和移动次数可不同。 |
| [`io::vtkPolyDataToPointCloud`](analysis/vtk.md#iovtkpolydatatopointcloud) | [`io/include/pcl/io/impl/vtk_lib_io.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/vtk_lib_io.hpp#L70) | 按块抽取固定字段并重排点记录 | 写入端可能已整块复制或要求逐项 VTK 调用。 |
| [`io::vtkStructuredGridToPointCloud`](analysis/vtk.md#iovtkstructuredgridtopointcloud) | [`io/include/pcl/io/impl/vtk_lib_io.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/vtk_lib_io.hpp#L159) | 按块抽取固定字段并重排点记录 | 写入端可能已整块复制或要求逐项 VTK 调用。 |
| [`io::pointCloudTovtkPolyData(PointCloud)`](analysis/vtk.md#iopointcloudtovtkpolydatapointcloud) | [`io/include/pcl/io/impl/vtk_lib_io.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/vtk_lib_io.hpp#L285) | 按块抽取固定字段并重排点记录 | 写入端可能已整块复制或要求逐项 VTK 调用。 |
| [`io::pointCloudTovtkStructuredGrid`](analysis/vtk.md#iopointcloudtovtkstructuredgrid) | [`io/include/pcl/io/impl/vtk_lib_io.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/vtk_lib_io.hpp#L393) | 按块抽取固定字段并重排点记录 | 写入端可能已整块复制或要求逐项 VTK 调用。 |
| [`OpenNIGrabber::convertShiftToDepth`](analysis/devices.md#opennigrabberconvertshifttodepth) | [`io/include/pcl/io/openni_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_grabber.h#L299) | 批量判界并查深度表 | OpenNIDevice::shiftToDepth 先断言已初始化再按表长判界，批读须证明表在整个读取期间稳定。 |
| [`io::depth_sense::DepthSenseGrabberImpl::computeXYZ`](analysis/devices.md#iodepth_sensedepthsensegrabberimplcomputexyz) | [`io/src/depth_sense/depth_sense_grabber_impl.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense/depth_sense_grabber_impl.cpp#L237) | 批量装配顶点和点属性 | SDK 的投影或逐点颜色回调可能有不可重排的状态。 |
| [`ImageGrabberBase::ImageGrabberImpl::getCloudVTK`](analysis/vtk.md#imagegrabberbaseimagegrabberimplgetcloudvtk) | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L470) | 分块处理帧坐标与属性搬运 | 设备端映射、SDK 调用和 CPU 算术的界面不同。 |
| [`RealSense2Grabber::convertRealsensePointsToPointCloud`](analysis/devices.md#realsense2grabberconvertrealsensepointstopointcloud) | [`io/src/real_sense_2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_2_grabber.cpp#L277) | 批量装配顶点和点属性 | SDK 的投影或逐点颜色回调可能有不可重排的状态。 |
| [`RealSenseGrabber::run`](analysis/devices.md#realsensegrabberrun) | [`io/src/real_sense_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_grabber.cpp#L290) | 分块处理帧坐标与属性搬运 | 设备端映射、SDK 调用和 CPU 算术的界面不同。 |
| [`io::vtk2mesh`](analysis/vtk.md#iovtk2mesh) | [`io/src/vtk_lib_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vtk_lib_io.cpp#L245) | 按块抽取固定字段并重排点记录 | 写入端可能已整块复制或要求逐项 VTK 调用。 |
| [`io::mesh2vtk`](analysis/vtk.md#iomesh2vtk) | [`io/src/vtk_lib_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vtk_lib_io.cpp#L423) | 按块抽取固定字段并重排点记录 | 写入端可能已整块复制或要求逐项 VTK 调用。 |
| [`io::pointCloudTovtkPolyData(PCLPointCloud2Ptr)`](analysis/vtk.md#iopointcloudtovtkpolydatapclpointcloud2ptr) | [`io/src/vtk_lib_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vtk_lib_io.cpp#L556) | 按块抽取固定字段并重排点记录 | 写入端可能已整块复制或要求逐项 VTK 调用。 |

## 定义归属

### `octree::ColorCoding::encodeAverageOfPoints`

`io/include/pcl/compression/color_coding.h`

- 代表函数　[`void pcl::octree::ColorCoding::encodeAverageOfPoints (const Indices& indexVector_arg, unsigned char rgba_offset_arg, PointCloudConstPtr inputCloud_arg)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/color_coding.h#L154)

### `octree::ColorCoding::encodePoints`

`io/include/pcl/compression/color_coding.h`

- 代表函数　[`void pcl::octree::ColorCoding::encodePoints (const Indices& indexVector_arg, unsigned char rgba_offset_arg, PointCloudConstPtr inputCloud_arg)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/color_coding.h#L200)

### `octree::ColorCoding::decodePoints`

`io/include/pcl/compression/color_coding.h`

- 代表函数　[`void pcl::octree::ColorCoding::decodePoints (PointCloudPtr outputCloud_arg, uindex_t beginIdx_arg, uindex_t endIdx_arg, unsigned char rgba_offset_arg)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/color_coding.h#L277)

### `octree::PointCoding::encodePoints`

`io/include/pcl/compression/point_coding.h`

- 代表函数　[`void pcl::octree::PointCoding::encodePoints (const Indices& indexVector_arg, const double* referencePoint_arg, PointCloudConstPtr inputCloud_arg)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/point_coding.h#L124)

### `octree::PointCoding::decodePoints`

`io/include/pcl/compression/point_coding.h`

- 代表函数　[`void pcl::octree::PointCoding::decodePoints (PointCloudPtr outputCloud_arg, const double* referencePoint_arg, uindex_t beginIdx_arg, uindex_t endIdx_arg)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/point_coding.h#L154)

### `io::MedianBuffer::push`

`io/include/pcl/io/impl/buffers.hpp`

- 代表函数　[`template <typename T> void pcl::io::MedianBuffer<T>::push (std::vector<T>& data)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/buffers.hpp#L149)

### `io::vtkPolyDataToPointCloud`

`io/include/pcl/io/impl/vtk_lib_io.hpp`

- 代表函数　[`template <typename PointT> void pcl::io::vtkPolyDataToPointCloud (vtkPolyData* const polydata, pcl::PointCloud<PointT>& cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/vtk_lib_io.hpp#L70)

### `io::vtkStructuredGridToPointCloud`

`io/include/pcl/io/impl/vtk_lib_io.hpp`

- 代表函数　[`template <typename PointT> void pcl::io::vtkStructuredGridToPointCloud (vtkStructuredGrid* const structured_grid, pcl::PointCloud<PointT>& cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/vtk_lib_io.hpp#L159)

### `io::pointCloudTovtkPolyData(PointCloud)`

`io/include/pcl/io/impl/vtk_lib_io.hpp`

- 代表函数　[`template <typename PointT> void pcl::io::pointCloudTovtkPolyData (const pcl::PointCloud<PointT>& cloud, vtkPolyData* const pdata)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/vtk_lib_io.hpp#L285)

### `io::pointCloudTovtkStructuredGrid`

`io/include/pcl/io/impl/vtk_lib_io.hpp`

- 代表函数　[`template <typename PointT> void pcl::io::pointCloudTovtkStructuredGrid (const pcl::PointCloud<PointT>& cloud, vtkStructuredGrid* const structured_grid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/vtk_lib_io.hpp#L393)

### `OpenNIGrabber::convertShiftToDepth`

`io/include/pcl/io/openni_grabber.h`

- 代表函数　[`inline void pcl::OpenNIGrabber::convertShiftToDepth ( const std::uint16_t* shift_data_ptr, std::uint16_t* depth_data_ptr, std::size_t size) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_grabber.h#L299)

### `io::depth_sense::DepthSenseGrabberImpl::computeXYZ`

`io/src/depth_sense/depth_sense_grabber_impl.cpp`

- 代表函数　[`template <typename Point> void pcl::io::depth_sense::DepthSenseGrabberImpl::computeXYZ (PointCloud<Point>& cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense/depth_sense_grabber_impl.cpp#L237)

### `ImageGrabberBase::ImageGrabberImpl::getCloudVTK`

`io/src/image_grabber.cpp`

- 代表函数　[`bool pcl::ImageGrabberBase::ImageGrabberImpl::getCloudVTK (std::size_t idx, pcl::PCLPointCloud2 &blob, Eigen::Vector4f &origin, Eigen::Quaternionf &orientation) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L470)

### `RealSense2Grabber::convertRealsensePointsToPointCloud`

`io/src/real_sense_2_grabber.cpp`

- 代表函数　[`template <typename PointT, typename Functor> typename pcl::PointCloud<PointT>::Ptr pcl::RealSense2Grabber::convertRealsensePointsToPointCloud ( const rs2::points& points, Functor mapColorFunc )`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_2_grabber.cpp#L277)

### `RealSenseGrabber::run`

`io/src/real_sense_grabber.cpp`

- 代表函数　[`void pcl::RealSenseGrabber::run ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_grabber.cpp#L290)

### `io::vtk2mesh`

`io/src/vtk_lib_io.cpp`

- 代表函数　[`int pcl::io::vtk2mesh (const vtkSmartPointer<vtkPolyData>& poly_data, pcl::PolygonMesh& mesh)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vtk_lib_io.cpp#L245)

### `io::mesh2vtk`

`io/src/vtk_lib_io.cpp`

- 代表函数　[`int pcl::io::mesh2vtk (const pcl::PolygonMesh& mesh, vtkSmartPointer<vtkPolyData>& poly_data)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vtk_lib_io.cpp#L423)

### `io::pointCloudTovtkPolyData(PCLPointCloud2Ptr)`

`io/src/vtk_lib_io.cpp`

- 代表函数　[`void pcl::io::pointCloudTovtkPolyData(const pcl::PCLPointCloud2Ptr& cloud, vtkSmartPointer<vtkPolyData>& poly_data)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vtk_lib_io.cpp#L556)
