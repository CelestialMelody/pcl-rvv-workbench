# 深度和颜色缓冲转换

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

根据输入输出分辨率、行跨度和采样步长选择路径，整块复制保持不变。

检查连续与带填充行、原尺寸与整数降采样、异常尺寸及尾组。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `io::DepthImage::fillDepthImageRaw`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_depth.cpp#L155) · 推荐优化

缩小图像时存在等距取样，可直接生成目标行。

源码中的主要遍历范围为 `yIdx < height`、`xIdx < width`。

**批量操作**　按采样步长批量抽取像素或 RGB 组。

**验收**　完整复制快路不改，保留输出跳行与填充字节。

## `io::DepthImage::fillDepthImage`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_depth.cpp#L209) · 推荐优化

相机常数在一次调用内共享，掩码可屏蔽异常除法。

源码中的主要遍历范围为 `yIdx < height`、`xIdx < width`。

**批量操作**　成批识别深度无效码并计算深度或视差。

**验收**　核对无样本、阴影码、零深度及单位。

## `io::DepthImage::fillDisparityImage`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_depth.cpp#L256) · 推荐优化

相机常数在一次调用内共享，掩码可屏蔽异常除法。

源码中的主要遍历范围为 `yIdx < height`、`xIdx < width`。

**批量操作**　成批识别深度无效码并计算深度或视差。

**验收**　核对无样本、阴影码、零深度及单位。

## `io::IRImage::fillRaw`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_ir.cpp#L114) · 推荐优化

缩小图像时存在等距取样，可直接生成目标行。

源码中的主要遍历范围为 `yIdx < height`、`xIdx < width`。

**批量操作**　按采样步长批量抽取像素或 RGB 组。

**验收**　完整复制快路不改，保留输出跳行与填充字节。

## `io::ImageRGB24::fillGrayscale`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_rgb24.cpp#L67) · 推荐优化

每个灰度值取同一 RGB 组的三个字节。

源码中的主要遍历范围为 `yIdx < height`、`xIdx < width`。

**批量操作**　拆分三通道并并行加权灰度。

**验收**　按原系数、舍入和采样步长核对。

## `io::ImageRGB24::fillRGB`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_rgb24.cpp#L103) · 推荐优化

缩小图像时存在等距取样，可直接生成目标行。

源码中的主要遍历范围为 `yIdx < height`、`xIdx < width`。

**批量操作**　按采样步长批量抽取像素或 RGB 组。

**验收**　完整复制快路不改，保留输出跳行与填充字节。

## `io::ImageYUV422::fillRGB`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_yuv422.cpp#L66) · 推荐优化

YUV422 周期固定，能交错加载并复用色度乘积。

源码中的主要遍历范围为 `yIdx < height`、`xIdx < width`、`yIdx < wrapper_->getHeight()`、`xIdx < wrapper_->getWidth()`。

**批量操作**　跨像素对抽取亮度或按共享色度转换颜色。

**验收**　灰度只取亮度，彩色检查有符号偏移、定点移位及两端饱和。

## `io::ImageYUV422::fillGrayscale`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_yuv422.cpp#L129) · 推荐优化

YUV422 周期固定，能交错加载并复用色度乘积。

源码中的主要遍历范围为 `yIdx < wrapper_->getHeight()`、`xIdx < wrapper_->getWidth()`。

**批量操作**　跨像素对抽取亮度或按共享色度转换颜色。

**验收**　灰度只取亮度，彩色检查有符号偏移、定点移位及两端饱和。

## `openni_wrapper::DepthImage::fillDepthImageRaw`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_depth_image.cpp#L47) · 推荐优化

缩小图像时存在等距取样，可直接生成目标行。

源码中的主要遍历范围为 `yIdx < height`、`xIdx < width`。

**批量操作**　按采样步长批量抽取像素或 RGB 组。

**验收**　完整复制快路不改，保留输出跳行与填充字节。

## `openni_wrapper::DepthImage::fillDepthImage`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_depth_image.cpp#L100) · 推荐优化

相机常数在一次调用内共享，掩码可屏蔽异常除法。

源码中的主要遍历范围为 `yIdx < height`、`xIdx < width`。

**批量操作**　成批识别深度无效码并计算深度或视差。

**验收**　核对无样本、阴影码、零深度及单位。

## `openni_wrapper::DepthImage::fillDisparityImage`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_depth_image.cpp#L146) · 推荐优化

相机常数在一次调用内共享，掩码可屏蔽异常除法。

源码中的主要遍历范围为 `yIdx < height`、`xIdx < width`。

**批量操作**　成批识别深度无效码并计算深度或视差。

**验收**　核对无样本、阴影码、零深度及单位。

## `openni_wrapper::ImageRGB24::fillGrayscale`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_image_rgb24.cpp#L16) · 推荐优化

每个灰度值取同一 RGB 组的三个字节。

源码中的主要遍历范围为 `yIdx < height`、`xIdx < width`。

**批量操作**　拆分三通道并并行加权灰度。

**验收**　按原系数、舍入和采样步长核对。

## `openni_wrapper::ImageRGB24::fillRGB`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_image_rgb24.cpp#L50) · 推荐优化

缩小图像时存在等距取样，可直接生成目标行。

源码中的主要遍历范围为 `yIdx < height`、`xIdx < width`。

**批量操作**　按采样步长批量抽取像素或 RGB 组。

**验收**　完整复制快路不改，保留输出跳行与填充字节。

## `openni_wrapper::ImageYUV422::fillRGB`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_image_yuv_422.cpp#L62) · 推荐优化

YUV422 周期固定，能交错加载并复用色度乘积。

源码中的主要遍历范围为 `yIdx < height`、`xIdx < width`、`yIdx < image_md_->YRes()`、`xIdx < image_md_->XRes()`。

**批量操作**　跨像素对抽取亮度或按共享色度转换颜色。

**验收**　灰度只取亮度，彩色检查有符号偏移、定点移位及两端饱和。

## `openni_wrapper::ImageYUV422::fillGrayscale`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_image_yuv_422.cpp#L123) · 推荐优化

YUV422 周期固定，能交错加载并复用色度乘积。

源码中的主要遍历范围为 `yIdx < image_md_->YRes()`、`xIdx < image_md_->XRes()`。

**批量操作**　跨像素对抽取亮度或按共享色度转换颜色。

**验收**　灰度只取亮度，彩色检查有符号偏移、定点移位及两端饱和。

## `openni_wrapper::IRImage::fillRaw`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_ir_image.cpp#L45) · 推荐优化

缩小图像时存在等距取样，可直接生成目标行。

源码中的主要遍历范围为 `yIdx < height`、`xIdx < width`。

**批量操作**　按采样步长批量抽取像素或 RGB 组。

**验收**　完整复制快路不改，保留输出跳行与填充字节。

## 本页定义

`io/src/image_depth.cpp`

- [`void pcl::io::DepthImage::fillDepthImageRaw (unsigned width, unsigned height, unsigned short* depth_buffer, unsigned line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_depth.cpp#L155)，代表函数。
- [`void pcl::io::DepthImage::fillDepthImage (unsigned width, unsigned height, float* depth_buffer, unsigned line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_depth.cpp#L209)，代表函数。
- [`void pcl::io::DepthImage::fillDisparityImage (unsigned width, unsigned height, float* disparity_buffer, unsigned line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_depth.cpp#L256)，代表函数。

`io/src/image_ir.cpp`

- [`void pcl::io::IRImage::fillRaw (unsigned width, unsigned height, unsigned short* ir_buffer, unsigned line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_ir.cpp#L114)，代表函数。

`io/src/image_rgb24.cpp`

- [`void pcl::io::ImageRGB24::fillGrayscale (unsigned width, unsigned height, unsigned char* gray_buffer, unsigned gray_line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_rgb24.cpp#L67)，代表函数。
- [`void pcl::io::ImageRGB24::fillRGB (unsigned width, unsigned height, unsigned char* rgb_buffer, unsigned rgb_line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_rgb24.cpp#L103)，代表函数。

`io/src/image_yuv422.cpp`

- [`void pcl::io::ImageYUV422::fillRGB (unsigned width, unsigned height, unsigned char* rgb_buffer, unsigned rgb_line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_yuv422.cpp#L66)，代表函数。
- [`void pcl::io::ImageYUV422::fillGrayscale (unsigned width, unsigned height, unsigned char* gray_buffer, unsigned gray_line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_yuv422.cpp#L129)，代表函数。

`io/src/openni_camera/openni_depth_image.cpp`

- [`void openni_wrapper::DepthImage::fillDepthImageRaw (unsigned width, unsigned height, unsigned short* depth_buffer, unsigned line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_depth_image.cpp#L47)，代表函数。
- [`void openni_wrapper::DepthImage::fillDepthImage (unsigned width, unsigned height, float* depth_buffer, unsigned line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_depth_image.cpp#L100)，代表函数。
- [`void openni_wrapper::DepthImage::fillDisparityImage (unsigned width, unsigned height, float* disparity_buffer, unsigned line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_depth_image.cpp#L146)，代表函数。

`io/src/openni_camera/openni_image_rgb24.cpp`

- [`void openni_wrapper::ImageRGB24::fillGrayscale (unsigned width, unsigned height, unsigned char* gray_buffer, unsigned gray_line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_image_rgb24.cpp#L16)，代表函数。
- [`void openni_wrapper::ImageRGB24::fillRGB (unsigned width, unsigned height, unsigned char* rgb_buffer, unsigned rgb_line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_image_rgb24.cpp#L50)，代表函数。

`io/src/openni_camera/openni_image_yuv_422.cpp`

- [`void openni_wrapper::ImageYUV422::fillRGB (unsigned width, unsigned height, unsigned char* rgb_buffer, unsigned rgb_line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_image_yuv_422.cpp#L62)，代表函数。
- [`void openni_wrapper::ImageYUV422::fillGrayscale (unsigned width, unsigned height, unsigned char* gray_buffer, unsigned gray_line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_image_yuv_422.cpp#L123)，代表函数。

`io/src/openni_camera/openni_ir_image.cpp`

- [`void openni_wrapper::IRImage::fillRaw (unsigned width, unsigned height, unsigned short* ir_buffer, unsigned line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_ir_image.cpp#L45)，代表函数。
