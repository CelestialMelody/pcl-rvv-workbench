# 暂缓优化

本组共 4 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 暂缓原因 |
| --- | --- | --- | --- |
| [`Keypoint::harrisCorner`](analysis/legacy.md#keypointharriscorner) | [`2d/include/pcl/2d/impl/keypoint.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/keypoint.hpp#L53) | 并行计算行内乘积或角点响应 | 旧接口与当前卷积入口的可达性待核。 |
| [`Keypoint::hessianBlob(sigma, SCALED)`](analysis/legacy.md#keypointhessianblobsigma-scaled) | [`2d/include/pcl/2d/impl/keypoint.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/keypoint.hpp#L121) | 并行计算行内乘积或角点响应 | 旧接口与当前卷积入口的可达性待核。 |
| [`Keypoint::hessianBlob(start_scale, scaling_factor, num_scales)`](analysis/legacy.md#keypointhessianblobstart_scale-scaling_factor-num_scales) | [`2d/include/pcl/2d/impl/keypoint.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/keypoint.hpp#L181) | 并行计算行内乘积或角点响应 | 旧接口与当前卷积入口的可达性待核。 |
| [`Keypoint::imageElementMultiply`](analysis/legacy.md#keypointimageelementmultiply) | [`2d/include/pcl/2d/impl/keypoint.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/keypoint.hpp#L243) | 并行计算行内乘积或角点响应 | 旧接口与当前卷积入口的可达性待核。 |

## 定义归属

### `Keypoint::harrisCorner`

`2d/include/pcl/2d/impl/keypoint.hpp`

- 代表函数　[`template <typename ImageType> void pcl::Keypoint<ImageType>::harrisCorner(ImageType& output, ImageType& input, const float sigma_d, const float sigma_i, const float alpha, const float thresh)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/keypoint.hpp#L53)

### `Keypoint::hessianBlob(sigma, SCALED)`

`2d/include/pcl/2d/impl/keypoint.hpp`

- 代表函数　[`template <typename ImageType> void pcl::Keypoint<ImageType>::hessianBlob(ImageType& output, ImageType& input, const float sigma, bool SCALED)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/keypoint.hpp#L121)

### `Keypoint::hessianBlob(start_scale, scaling_factor, num_scales)`

`2d/include/pcl/2d/impl/keypoint.hpp`

- 代表函数　[`template <typename ImageType> void pcl::Keypoint<ImageType>::hessianBlob(ImageType& output, ImageType& input, const float start_scale, const float scaling_factor, const int num_scales)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/keypoint.hpp#L181)

### `Keypoint::imageElementMultiply`

`2d/include/pcl/2d/impl/keypoint.hpp`

- 代表函数　[`template <typename ImageType> void pcl::Keypoint<ImageType>::imageElementMultiply(ImageType& output, ImageType& input1, ImageType& input2)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/keypoint.hpp#L243)
