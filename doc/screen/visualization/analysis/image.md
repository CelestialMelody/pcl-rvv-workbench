# 图像显示的颜色缓冲

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

显示之前从点记录或浮点数组形成连续字节，渲染与窗口事件保持原路径。

核对颜色顺序、无效值专色、上下界以及尺寸和行尾。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `visualization::ImageViewer::convertRGBCloudToUChar`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/image_viewer.hpp#L54) · 推荐优化

源字段步长固定，输出字节连续，可分段搬移。

源码中的遍历范围为 `cloud`。

**批量操作**　成批提取 RGB 或亮度并窄化。

**验收**　区分浮点乘 255 和八位直接提取。

## `visualization::FloatImageUtils::getVisualImage(const float*)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/common/float_image_utils.cpp#L157) · 推荐优化

归一参数确定后每个像素独立生成灰度或伪彩色。

源码中的遍历范围为 `i<size`。

**批量操作**　并行求自动范围并映射浮点像素。

**验收**　检查显式范围与自动范围、常量图、非有限值和 lrint 舍入。

## `visualization::FloatImageUtils::getVisualImage(const unsigned short*)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/common/float_image_utils.cpp#L215) · 推荐优化

归一参数确定后每个像素独立生成灰度或伪彩色。

源码中的遍历范围为 `i<size`。

**批量操作**　并行求自动范围并映射浮点像素。

**验收**　检查显式范围与自动范围、常量图、非有限值和 lrint 舍入。

## `visualization::FloatImageUtils::getVisualAngleImage`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/common/float_image_utils.cpp#L253) · 推荐优化

角度表连续，角区间可以掩码选择。

源码中的遍历范围为 `i<size`。

**批量操作**　跨像素按角度分段计算颜色。

**验收**　检查半角与全角周期、分界点和特殊值。

## `visualization::FloatImageUtils::getVisualHalfAngleImage`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/common/float_image_utils.cpp#L272) · 推荐优化

角度表连续，角区间可以掩码选择。

源码中的遍历范围为 `i<size`。

**批量操作**　跨像素按角度分段计算颜色。

**验收**　检查半角与全角周期、分界点和特殊值。

## `visualization::ImageViewer::convertIntensityCloudToUChar`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/image_viewer.cpp#L875) · 推荐优化

源字段步长固定，输出字节连续，可分段搬移。

源码中的遍历范围为 `cloud.points`。

**批量操作**　成批提取 RGB 或亮度并窄化。

**验收**　区分浮点乘 255 和八位直接提取。

## `visualization::ImageViewer::convertIntensityCloud8uToUChar`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/image_viewer.cpp#L888) · 推荐优化

源字段步长固定，输出字节连续，可分段搬移。

源码中的遍历范围为 `cloud.points`。

**批量操作**　成批提取 RGB 或亮度并窄化。

**验收**　区分浮点乘 255 和八位直接提取。

## 本页定义

`visualization/include/pcl/visualization/impl/image_viewer.hpp`

- [`template <typename T> void pcl::visualization::ImageViewer::convertRGBCloudToUChar ( const pcl::PointCloud<T> &cloud, boost::shared_array<unsigned char> &data)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/image_viewer.hpp#L54)，代表函数。

`visualization/src/common/float_image_utils.cpp`

- [`unsigned char* pcl::visualization::FloatImageUtils::getVisualImage (const float* float_image, int width, int height, float min_value, float max_value, bool gray_scale)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/common/float_image_utils.cpp#L157)，代表函数。
- [`unsigned char* pcl::visualization::FloatImageUtils::getVisualImage (const unsigned short* short_image, int width, int height, unsigned short min_value, unsigned short max_value, bool gray_scale)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/common/float_image_utils.cpp#L215)，代表函数。
- [`unsigned char* pcl::visualization::FloatImageUtils::getVisualAngleImage (const float* angle_image, int width, int height)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/common/float_image_utils.cpp#L253)，代表函数。
- [`unsigned char* pcl::visualization::FloatImageUtils::getVisualHalfAngleImage (const float* angle_image, int width, int height)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/common/float_image_utils.cpp#L272)，代表函数。

`visualization/src/image_viewer.cpp`

- [`void pcl::visualization::ImageViewer::convertIntensityCloudToUChar ( const pcl::PointCloud<pcl::Intensity> &cloud, boost::shared_array<unsigned char> data)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/image_viewer.cpp#L875)，代表函数。
- [`void pcl::visualization::ImageViewer::convertIntensityCloud8uToUChar ( const pcl::PointCloud<pcl::Intensity8u> &cloud, boost::shared_array<unsigned char> data)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/image_viewer.cpp#L888)，代表函数。
