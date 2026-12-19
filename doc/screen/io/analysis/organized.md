# 有组织云与视差转换

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

以行宽和像素次序对应视差、颜色及点记录，压缩库调用维持原样。

覆盖缺测、视差零值、单位转换、色彩开关及尾行。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `io::OrganizedPointCloudCompression::encodeRawDisparityMapWithColorImage`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/impl/organized_pointcloud_compression.hpp#L151) · 推荐优化

无效码比较和掩码写回不依赖编码器。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/impl/organized_pointcloud_compression.hpp#L151)中的 `i < cloud_size`、`i < size` 核对批量边界。

仅处理深度与颜色缓冲都有效的路径。

保留后续单色转换和 PNG 编码，检查零及 0x7FF 对应的三字节写零。

**批量操作**　对零或 0x7FF 视差批量置黑对应三字节。

**验收**　有完整颜色缓冲时核对头尾无效像素及普通单色输出，其他情况回退。

## `io::OrganizedPointCloudCompression::analyzeOrganizedCloud`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/impl/organized_pointcloud_compression.hpp#L399) · 推荐优化

像素遍历中深度判定与极值可成批执行。

源码中的主要遍历范围为 `y < centerY`、`x < centerX`。

**批量操作**　成批求最大深度及焦距估计所需的有效项。

**验收**　保留行号相关的焦距更新规则和边界零值。

## `io::OrganizedConversion::convert(false, PointCloud)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/organized_pointcloud_conversion.h#L93) · 推荐优化

内参固定，转换公式和可选颜色搬移可跨点执行。

源码中的遍历范围为 `i < cloud_size`。

**批量操作**　按像素分批互换深度、视差和点坐标。

**验收**　检查各自的定点比例、无效码、NaN 和颜色对齐。

## `io::OrganizedConversion::convert(false, vector<uint16_t>)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/organized_pointcloud_conversion.h#L137) · 推荐优化

内参固定，转换公式和可选颜色搬移可跨点执行。

源码中的主要遍历范围为 `y < centerY`、`x < centerX`。

**批量操作**　按像素分批互换深度、视差和点坐标。

**验收**　检查各自的定点比例、无效码、NaN 和颜色对齐。

## `io::OrganizedConversion::convert(false, vector<float>)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/organized_pointcloud_conversion.h#L204) · 推荐优化

内参固定，转换公式和可选颜色搬移可跨点执行。

源码中的主要遍历范围为 `y < centerY`、`x < centerX`。

**批量操作**　按像素分批互换深度、视差和点坐标。

**验收**　检查各自的定点比例、无效码、NaN 和颜色对齐。

## `io::OrganizedConversion::convert(true, PointCloud)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/organized_pointcloud_conversion.h#L273) · 推荐优化

内参固定，转换公式和可选颜色搬移可跨点执行。

源码中的遍历范围为 `i < cloud_size`。

**批量操作**　按像素分批互换深度、视差和点坐标。

**验收**　检查各自的定点比例、无效码、NaN 和颜色对齐。

## `io::OrganizedConversion::convert(true, vector<uint16_t>)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/organized_pointcloud_conversion.h#L356) · 推荐优化

内参固定，转换公式和可选颜色搬移可跨点执行。

源码中的主要遍历范围为 `y < centerY`、`x < centerX`。

**批量操作**　按像素分批互换深度、视差和点坐标。

**验收**　检查各自的定点比例、无效码、NaN 和颜色对齐。

## `io::OrganizedConversion::convert(true, vector<float>)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/organized_pointcloud_conversion.h#L460) · 推荐优化

内参固定，转换公式和可选颜色搬移可跨点执行。

源码中的主要遍历范围为 `y < centerY`、`x < centerX`。

**批量操作**　按像素分批互换深度、视差和点坐标。

**验收**　检查各自的定点比例、无效码、NaN 和颜色对齐。

## 本页定义

`io/include/pcl/compression/impl/organized_pointcloud_compression.hpp`

- [`template<typename PointT> void pcl::io::OrganizedPointCloudCompression<PointT>::encodeRawDisparityMapWithColorImage ( std::vector<std::uint16_t>& disparityMap_arg, std::vector<std::uint8_t>& colorImage_arg, std::uint32_t width_arg, std::uint32_t height_arg, std::ostream& compressedDataOut_arg, bool doColorEncoding, bool convertToMono, bool bShowStatistics_arg, int pngLevel_arg, float focalLength_arg, float disparityShift_arg, float disparityScale_arg)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/impl/organized_pointcloud_compression.hpp#L151)，代表函数。
- [`template<typename PointT> void pcl::io::OrganizedPointCloudCompression<PointT>::analyzeOrganizedCloud (PointCloudConstPtr cloud_arg, float& maxDepth_arg, float& focalLength_arg) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/impl/organized_pointcloud_compression.hpp#L399)，代表函数。

`io/include/pcl/compression/organized_pointcloud_conversion.h`

- [`static void pcl::io::OrganizedConversion<PointT, false>::convert(const pcl::PointCloud<PointT>& cloud_arg, float focalLength_arg, float disparityShift_arg, float disparityScale_arg, bool , typename std::vector<std::uint16_t>& disparityData_arg, typename std::vector<std::uint8_t>&)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/organized_pointcloud_conversion.h#L93)，代表函数。
- [`static void pcl::io::OrganizedConversion<PointT, false>::convert(typename std::vector<std::uint16_t>& disparityData_arg, typename std::vector<std::uint8_t>&, bool, std::size_t width_arg, std::size_t height_arg, float focalLength_arg, float disparityShift_arg, float disparityScale_arg, pcl::PointCloud<PointT>& cloud_arg)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/organized_pointcloud_conversion.h#L137)，代表函数。
- [`static void pcl::io::OrganizedConversion<PointT, false>::convert(typename std::vector<float>& depthData_arg, typename std::vector<std::uint8_t>&, bool, std::size_t width_arg, std::size_t height_arg, float focalLength_arg, pcl::PointCloud<PointT>& cloud_arg)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/organized_pointcloud_conversion.h#L204)，代表函数。
- [`static void pcl::io::OrganizedConversion<PointT, true>::convert(const pcl::PointCloud<PointT>& cloud_arg, float focalLength_arg, float disparityShift_arg, float disparityScale_arg, bool convertToMono, typename std::vector<std::uint16_t>& disparityData_arg, typename std::vector<std::uint8_t>& rgbData_arg)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/organized_pointcloud_conversion.h#L273)，代表函数。
- [`static void pcl::io::OrganizedConversion<PointT, true>::convert(typename std::vector<std::uint16_t>& disparityData_arg, typename std::vector<std::uint8_t>& rgbData_arg, bool monoImage_arg, std::size_t width_arg, std::size_t height_arg, float focalLength_arg, float disparityShift_arg, float disparityScale_arg, pcl::PointCloud<PointT>& cloud_arg)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/organized_pointcloud_conversion.h#L356)，代表函数。
- [`static void pcl::io::OrganizedConversion<PointT, true>::convert(typename std::vector<float>& depthData_arg, typename std::vector<std::uint8_t>& rgbData_arg, bool monoImage_arg, std::size_t width_arg, std::size_t height_arg, float focalLength_arg, pcl::PointCloud<PointT>& cloud_arg)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/organized_pointcloud_conversion.h#L460)，代表函数。
