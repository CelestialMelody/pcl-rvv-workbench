# 旧版二维关键点

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

该组头未列入 2d 安装表，使用旧图像类型。

按行验证尺寸及原地写回顺序。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `Keypoint::harrisCorner`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/keypoint.hpp#L53) · 暂缓优化

旧接口与当前卷积入口的可达性待核。

源码中的主要遍历范围为 `i < height`、`j < width`、`i < height - 1`、`j < width - 1`。

**批量操作**　并行计算行内乘积或角点响应。

**复筛**　找能实例化该重载并传入多列图像的调用，核对图像类型和卷积成员。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `Keypoint::hessianBlob(sigma, SCALED)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/keypoint.hpp#L121) · 暂缓优化

旧接口与当前卷积入口的可达性待核。

源码中的主要遍历范围为 `i < height`、`j < width`、`i < height - 1`、`j < width - 1`。

**批量操作**　并行计算行内乘积或角点响应。

**复筛**　找能实例化该重载并传入多列图像的调用，核对图像类型和卷积成员。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `Keypoint::hessianBlob(start_scale, scaling_factor, num_scales)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/keypoint.hpp#L181) · 暂缓优化

旧接口与当前卷积入口的可达性待核。

源码中的主要遍历范围为 `i < num_scales`、`i < height`、`j < width`、`k < num_scales`、`n <= local_search_radius`。

**批量操作**　并行计算行内乘积或角点响应。

**复筛**　找能实例化该重载并传入多列图像的调用，核对图像类型和卷积成员。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `Keypoint::imageElementMultiply`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/keypoint.hpp#L243) · 暂缓优化

旧接口与当前卷积入口的可达性待核。

源码中的主要遍历范围为 `i < height`、`j < width`。

**批量操作**　并行计算行内乘积或角点响应。

**复筛**　找能实例化该重载并传入多列图像的调用，核对图像类型和卷积成员。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## 本页定义

`2d/include/pcl/2d/impl/keypoint.hpp`

- [`template <typename ImageType> void pcl::Keypoint<ImageType>::harrisCorner(ImageType& output, ImageType& input, const float sigma_d, const float sigma_i, const float alpha, const float thresh)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/keypoint.hpp#L53)，代表函数。
- [`template <typename ImageType> void pcl::Keypoint<ImageType>::hessianBlob(ImageType& output, ImageType& input, const float sigma, bool SCALED)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/keypoint.hpp#L121)，代表函数。
- [`template <typename ImageType> void pcl::Keypoint<ImageType>::hessianBlob(ImageType& output, ImageType& input, const float start_scale, const float scaling_factor, const int num_scales)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/keypoint.hpp#L181)，代表函数。
- [`template <typename ImageType> void pcl::Keypoint<ImageType>::imageElementMultiply(ImageType& output, ImageType& input1, ImageType& input2)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/keypoint.hpp#L243)，代表函数。
