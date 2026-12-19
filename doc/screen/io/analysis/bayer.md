# Bayer 插值和采样

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

按颜色阵列相位分批装入相邻行，行首、尾与奇偶位置分开处理。

对照纯色、棋盘和高反差边缘，逐字节核对步长与边框。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `io::DeBayer::debayerBilinear`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/debayer.cpp#L47) · 推荐优化

重复颜色相位对应固定邻点，差值比较和平均可合批。

源码中的主要遍历范围为 `xIdx < width - 2`、`yIdx < height - 2`。

**批量操作**　多组像素同步插值并重排通道。

**验收**　双线性与边缘权重按各自公式，检查等梯度、零权重、整数舍入和抽样分支。

## `io::DeBayer::debayerEdgeAware`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/debayer.cpp#L415) · 推荐优化

重复颜色相位对应固定邻点，差值比较和平均可合批。

源码中的主要遍历范围为 `xIdx < width - 2`、`yIdx < height - 2`。

**批量操作**　多组像素同步插值并重排通道。

**验收**　双线性与边缘权重按各自公式，检查等梯度、零权重、整数舍入和抽样分支。

## `io::DeBayer::debayerEdgeAwareWeighted`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/debayer.cpp#L801) · 推荐优化

重复颜色相位对应固定邻点，差值比较和平均可合批。

源码中的主要遍历范围为 `xIdx < width - 2`、`yIdx < height - 2`。

**批量操作**　多组像素同步插值并重排通道。

**验收**　双线性与边缘权重按各自公式，检查等梯度、零权重、整数舍入和抽样分支。

## `openni_wrapper::ImageBayerGRBG::fillGrayscale`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_image_bayer_grbg.cpp#L70) · 推荐优化

重复颜色相位对应固定邻点，差值比较和平均可合批。

源码中的主要遍历范围为 `xIdx < width - 2`、`yIdx < height - 1`、`xIdx < width`、`yIdx < height`。

**批量操作**　多组像素同步插值并重排通道。

**验收**　双线性与边缘权重按各自公式，检查等梯度、零权重、整数舍入和抽样分支。

## `openni_wrapper::ImageBayerGRBG::fillRGB`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_image_bayer_grbg.cpp#L297) · 推荐优化

重复颜色相位对应固定邻点，差值比较和平均可合批。

源码中的主要遍历范围为 `yIdx < height`、`xIdx < width`。

**批量操作**　多组像素同步插值并重排通道。

**验收**　双线性与边缘权重按各自公式，检查等梯度、零权重、整数舍入和抽样分支。

## 本页定义

`io/src/debayer.cpp`

- [`void pcl::io::DeBayer::debayerBilinear ( const unsigned char *bayer_pixel, unsigned char *rgb_buffer, unsigned width, unsigned height, int bayer_line_step, int bayer_line_step2, unsigned rgb_line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/debayer.cpp#L47)，代表函数。
- [`void pcl::io::DeBayer::debayerEdgeAware ( const unsigned char *bayer_pixel, unsigned char *rgb_buffer, unsigned width, unsigned height, int bayer_line_step, int bayer_line_step2, unsigned rgb_line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/debayer.cpp#L415)，代表函数。
- [`void pcl::io::DeBayer::debayerEdgeAwareWeighted ( const unsigned char *bayer_pixel, unsigned char *rgb_buffer, unsigned width, unsigned height, int bayer_line_step, int bayer_line_step2, unsigned rgb_line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/debayer.cpp#L801)，代表函数。

`io/src/openni_camera/openni_image_bayer_grbg.cpp`

- [`void openni_wrapper::ImageBayerGRBG::fillGrayscale ( unsigned width, unsigned height, unsigned char* gray_buffer, unsigned gray_line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_image_bayer_grbg.cpp#L70)，代表函数。
- [`void openni_wrapper::ImageBayerGRBG::fillRGB ( unsigned width, unsigned height, unsigned char* rgb_buffer, unsigned rgb_line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_image_bayer_grbg.cpp#L297)，代表函数。
