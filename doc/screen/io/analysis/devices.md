# 传感器帧与坐标生成

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

按可选驱动实际启用的入口处理已经取得的帧，回调与设备通信不重排。

使用同一录制帧或构造等价缓冲，检查无效码、主点、单位和颜色或强度配对。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `openni_wrapper::ShiftToDepthConverter::generateLookupTable（OpenNI2）`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2/openni_shift_to_depth_conversion.h#L60) · 推荐优化

可选设备启用且拿到参数或帧后，批中各输出独立，设备调用和帧生命周期不变。

源码中的遍历范围为 `i<table_size`。

表长固定为 1 左移 10，即 1024 项，需将一次性建表和逐帧查表分开评价。

**批量操作**　按连续偏移编号并行生成深度查找表。

**验收**　检查表首尾、分母和整数截断，首次初始化单独计时。

## `openni_wrapper::ShiftToDepthConverter::generateLookupTable（OpenNI）`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_shift_to_depth_conversion.h#L64) · 推荐优化

可选设备启用且拿到参数或帧后，批中各输出独立，设备调用和帧生命周期不变。

源码中的遍历范围为 `i<table_size`。

表长固定为 1 左移 10，即 1024 项，需将一次性建表和逐帧查表分开评价。

**批量操作**　按连续偏移编号并行生成深度查找表。

**验收**　检查表首尾、分母和整数截断，首次初始化单独计时。

## `OpenNIGrabber::convertShiftToDepth`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_grabber.h#L299) · 暂缓优化

OpenNIDevice::shiftToDepth 先断言已初始化再按表长判界，批读须证明表在整个读取期间稳定。

源码中的遍历范围为 `i<size`。

**批量操作**　批量判界并查深度表。

[设备查表](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_device.h#L431)在越界时返回零。

[建表](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L382)会改变长度并写入元素。

**复筛**　对照 openni_device.cpp 的建表与重新配置时序，确认读锁或不可变周期，能保留越界返零和重叠语义才试，否则逐项访问。

## `io::depth_sense::DepthSenseGrabberImpl::computeXYZ`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense/depth_sense_grabber_impl.cpp#L237) · 暂缓优化

SDK 的投影或逐点颜色回调可能有不可重排的状态。

源码中的主要遍历范围为 `point.point.y < HEIGHT`、`point.point.x < WIDTH`。

**批量操作**　批量装配顶点和点属性。

**复筛**　查实际回调和投影对象是否可分离出纯坐标块并保留颜色调用次序。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `DinastGrabber::getXYZIPointCloud`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/dinast_grabber.cpp#L290) · 推荐优化

可选设备启用且拿到参数或帧后，批中各输出独立，设备调用和帧生命周期不变。

源码中的主要遍历范围为 `x < static_cast<int>(cloud->width)`、`y < static_cast<int>(cloud->height)`。

**批量操作**　并行换算一帧原始数值到点坐标。

**验收**　核对单位、无效范围及查表下标，设备取数与回调仍按原流程。

## `EnsensoGrabber::grabSingleCloud`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L297) · 推荐优化

可选设备启用且拿到参数或帧后，批中各输出独立，设备调用和帧生命周期不变。

源码中的遍历范围为 `i < pointMap.size()`。

**批量操作**　并行换算一帧原始数值到点坐标。

**验收**　核对单位、无效范围及查表下标，设备取数与回调仍按原流程。

## `ONIGrabber::convertToXYZPointCloud`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/oni_grabber.cpp#L335) · 推荐优化

同一帧使用固定内参，可按像素广播和掩码写入。

源码中的主要遍历范围为 `v < centerY`、`u < centerX`。

**批量操作**　对多列深度同步反投影并装配点属性。

**验收**　输入重采样按原路径，区分 RGB、RGBA、IR 与纯坐标，检查失效深度和输出布局。

## `ONIGrabber::convertToXYZRGBPointCloud`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/oni_grabber.cpp#L399) · 推荐优化

同一帧使用固定内参，可按像素广播和掩码写入。

源码中的主要遍历范围为 `v < centerY`、`u < centerX`。

**批量操作**　对多列深度同步反投影并装配点属性。

**验收**　输入重采样按原路径，区分 RGB、RGBA、IR 与纯坐标，检查失效深度和输出布局。

## `ONIGrabber::convertToXYZRGBAPointCloud`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/oni_grabber.cpp#L483) · 推荐优化

同一帧使用固定内参，可按像素广播和掩码写入。

源码中的主要遍历范围为 `v < centerY`、`u < centerX`。

**批量操作**　对多列深度同步反投影并装配点属性。

**验收**　输入重采样按原路径，区分 RGB、RGBA、IR 与纯坐标，检查失效深度和输出布局。

## `ONIGrabber::convertToXYZIPointCloud`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/oni_grabber.cpp#L567) · 推荐优化

同一帧使用固定内参，可按像素广播和掩码写入。

源码中的主要遍历范围为 `v < centerY`、`u < centerX`。

**批量操作**　对多列深度同步反投影并装配点属性。

**验收**　输入重采样按原路径，区分 RGB、RGBA、IR 与纯坐标，检查失效深度和输出布局。

## `io::OpenNI2Grabber::convertToXYZPointCloud`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L491) · 推荐优化

同一帧使用固定内参，可按像素广播和掩码写入。

源码中的主要遍历范围为 `v < depth_height_`、`u < depth_width_`。

**批量操作**　对多列深度同步反投影并装配点属性。

**验收**　输入重采样按原路径，区分 RGB、RGBA、IR 与纯坐标，检查失效深度和输出布局。

## `io::OpenNI2Grabber::convertToXYZRGBPointCloud`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L569) · 推荐优化

同一帧使用固定内参，可按像素广播和掩码写入。

源码中的主要遍历范围为 `v < depth_height_`、`u < depth_width_`、`yIdx < image_height_`、`xIdx < image_width_`。

**批量操作**　对多列深度同步反投影并装配点属性。

**验收**　输入重采样按原路径，区分 RGB、RGBA、IR 与纯坐标，检查失效深度和输出布局。

## `io::OpenNI2Grabber::convertToXYZIPointCloud`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L696) · 推荐优化

同一帧使用固定内参，可按像素广播和掩码写入。

源码中的主要遍历范围为 `v < depth_height_`、`u < depth_width_`。

**批量操作**　对多列深度同步反投影并装配点属性。

**验收**　输入重采样按原路径，区分 RGB、RGBA、IR 与纯坐标，检查失效深度和输出布局。

## `OpenNIGrabber::convertToXYZPointCloud`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L515) · 推荐优化

同一帧使用固定内参，可按像素广播和掩码写入。

源码中的主要遍历范围为 `v < depth_height_`、`u < depth_width_`。

**批量操作**　对多列深度同步反投影并装配点属性。

**验收**　输入重采样按原路径，区分 RGB、RGBA、IR 与纯坐标，检查失效深度和输出布局。

## `OpenNIGrabber::convertToXYZRGBPointCloud`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L588) · 推荐优化

同一帧使用固定内参，可按像素广播和掩码写入。

源码中的主要遍历范围为 `v < depth_height_`、`u < depth_width_`、`yIdx < image_height_`、`xIdx < image_width_`。

**批量操作**　对多列深度同步反投影并装配点属性。

**验收**　输入重采样按原路径，区分 RGB、RGBA、IR 与纯坐标，检查失效深度和输出布局。

## `OpenNIGrabber::convertToXYZIPointCloud`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L704) · 推荐优化

同一帧使用固定内参，可按像素广播和掩码写入。

源码中的主要遍历范围为 `v < depth_height_`、`u < depth_width_`。

**批量操作**　对多列深度同步反投影并装配点属性。

**验收**　输入重采样按原路径，区分 RGB、RGBA、IR 与纯坐标，检查失效深度和输出布局。

## `RealSense2Grabber::convertRealsensePointsToPointCloud`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_2_grabber.cpp#L277) · 暂缓优化

SDK 的投影或逐点颜色回调可能有不可重排的状态。

源码中的遍历范围为 `index < static_cast<std::ptrdiff_t>(cloud->size())`。

**批量操作**　批量装配顶点和点属性。

**复筛**　查实际回调和投影对象是否可分离出纯坐标块并保留颜色调用次序。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `RealSenseGrabber::run`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_grabber.cpp#L290) · 暂缓优化

设备端映射、SDK 调用和 CPU 算术的界面不同。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_grabber.cpp#L290)中的 `is_running_`、`i < SIZE`、`i < HEIGHT`、`j < WIDTH` 核对批量边界。

**批量操作**　分块处理帧坐标与属性搬运。

**复筛**　查对应设备配置下是否给出可直接访问的长缓冲，能按行读写则做，需逐点外部查询则停。

## `TimGrabber::toPointClouds`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/tim_grabber.cpp#L160) · 推荐优化

可选设备启用且拿到参数或帧后，批中各输出独立，设备调用和帧生命周期不变。

源码中的遍历范围为 `i<distances_.size()`。

**批量操作**　并行换算一帧原始数值到点坐标。

**验收**　核对单位、无效范围及查表下标，设备取数与回调仍按原流程。

## 本页定义

`io/include/pcl/io/openni2/openni_shift_to_depth_conversion.h`

- [`void openni_wrapper::ShiftToDepthConverter::generateLookupTable ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2/openni_shift_to_depth_conversion.h#L60)，代表函数。

`io/include/pcl/io/openni_camera/openni_shift_to_depth_conversion.h`

- [`void openni_wrapper::ShiftToDepthConverter::generateLookupTable ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_shift_to_depth_conversion.h#L64)，代表函数。

`io/include/pcl/io/openni_grabber.h`

- [`inline void pcl::OpenNIGrabber::convertShiftToDepth ( const std::uint16_t* shift_data_ptr, std::uint16_t* depth_data_ptr, std::size_t size) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_grabber.h#L299)，代表函数。

`io/src/depth_sense/depth_sense_grabber_impl.cpp`

- [`template <typename Point> void pcl::io::depth_sense::DepthSenseGrabberImpl::computeXYZ (PointCloud<Point>& cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense/depth_sense_grabber_impl.cpp#L237)，代表函数。

`io/src/dinast_grabber.cpp`

- [`pcl::PointCloud<pcl::PointXYZI>::Ptr pcl::DinastGrabber::getXYZIPointCloud ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/dinast_grabber.cpp#L290)，代表函数。

`io/src/ensenso_grabber.cpp`

- [`bool pcl::EnsensoGrabber::grabSingleCloud (pcl::PointCloud<pcl::PointXYZ> &cloud) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L297)，代表函数。

`io/src/oni_grabber.cpp`

- [`pcl::PointCloud<pcl::PointXYZ>::Ptr pcl::ONIGrabber::convertToXYZPointCloud(const openni_wrapper::DepthImage::Ptr& depth_image) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/oni_grabber.cpp#L335)，代表函数。
- [`pcl::PointCloud<pcl::PointXYZRGB>::Ptr pcl::ONIGrabber::convertToXYZRGBPointCloud ( const openni_wrapper::Image::Ptr &image, const openni_wrapper::DepthImage::Ptr &depth_image) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/oni_grabber.cpp#L399)，代表函数。
- [`pcl::PointCloud<pcl::PointXYZRGBA>::Ptr pcl::ONIGrabber::convertToXYZRGBAPointCloud ( const openni_wrapper::Image::Ptr &image, const openni_wrapper::DepthImage::Ptr &depth_image) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/oni_grabber.cpp#L483)，代表函数。
- [`pcl::PointCloud<pcl::PointXYZI>::Ptr pcl::ONIGrabber::convertToXYZIPointCloud(const openni_wrapper::IRImage::Ptr &ir_image, const openni_wrapper::DepthImage::Ptr &depth_image) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/oni_grabber.cpp#L567)，代表函数。

`io/src/openni2_grabber.cpp`

- [`pcl::PointCloud<pcl::PointXYZ>::Ptr pcl::io::OpenNI2Grabber::convertToXYZPointCloud (const DepthImage::Ptr& depth_image)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L491)，代表函数。
- [`template <typename PointT> typename pcl::PointCloud<PointT>::Ptr pcl::io::OpenNI2Grabber::convertToXYZRGBPointCloud (const Image::Ptr &image, const DepthImage::Ptr &depth_image)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L569)，代表函数。
- [`pcl::PointCloud<pcl::PointXYZI>::Ptr pcl::io::OpenNI2Grabber::convertToXYZIPointCloud (const IRImage::Ptr &ir_image, const DepthImage::Ptr &depth_image)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L696)，代表函数。

`io/src/openni_grabber.cpp`

- [`pcl::PointCloud<pcl::PointXYZ>::Ptr pcl::OpenNIGrabber::convertToXYZPointCloud (const openni_wrapper::DepthImage::Ptr& depth_image) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L515)，代表函数。
- [`template <typename PointT> typename pcl::PointCloud<PointT>::Ptr pcl::OpenNIGrabber::convertToXYZRGBPointCloud (const openni_wrapper::Image::Ptr &image, const openni_wrapper::DepthImage::Ptr &depth_image) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L588)，代表函数。
- [`pcl::PointCloud<pcl::PointXYZI>::Ptr pcl::OpenNIGrabber::convertToXYZIPointCloud (const openni_wrapper::IRImage::Ptr &ir_image, const openni_wrapper::DepthImage::Ptr &depth_image) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L704)，代表函数。

`io/src/real_sense_2_grabber.cpp`

- [`template <typename PointT, typename Functor> typename pcl::PointCloud<PointT>::Ptr pcl::RealSense2Grabber::convertRealsensePointsToPointCloud ( const rs2::points& points, Functor mapColorFunc )`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_2_grabber.cpp#L277)，代表函数。

`io/src/real_sense_grabber.cpp`

- [`void pcl::RealSenseGrabber::run ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_grabber.cpp#L290)，代表函数。

`io/src/tim_grabber.cpp`

- [`void pcl::TimGrabber::toPointClouds ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/tim_grabber.cpp#L160)，代表函数。
