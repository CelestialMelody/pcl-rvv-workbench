# 平面距离图反投影

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

角分辨率在进入像素循环前确定，采样步长固定时多列共享一组内参。

核对原尺寸、降采样、无效深度、距离范数和最终 XYZ。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `RangeImagePlanar::setDisparityImage`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image_planar.cpp#L53) · 推荐优化

一行内纵坐标固定，横坐标可递增生成，乘法和开方可并行。

源码中的主要遍历范围为 `y < static_cast<int>(height)`、`x < static_cast<int>(width)`。

**批量操作**　跨列还原深度、坐标与量程。

**验收**　区分视差、浮点深度及整数深度的无效条件与单位换算。

## `RangeImagePlanar::setDepthImage(const float*)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image_planar.cpp#L110) · 推荐优化

一行内纵坐标固定，横坐标可递增生成，乘法和开方可并行。

源码中的主要遍历范围为 `y < static_cast<int>(height)`、`x < static_cast<int>(width)`。

**批量操作**　跨列还原深度、坐标与量程。

**验收**　区分视差、浮点深度及整数深度的无效条件与单位换算。

## `RangeImagePlanar::setDepthImage(const unsigned short*)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image_planar.cpp#L156) · 推荐优化

一行内纵坐标固定，横坐标可递增生成，乘法和开方可并行。

源码中的主要遍历范围为 `y < static_cast<int>(height)`、`x < static_cast<int>(width)`。

**批量操作**　跨列还原深度、坐标与量程。

**验收**　区分视差、浮点深度及整数深度的无效条件与单位换算。

## 本页定义

`common/src/range_image_planar.cpp`

- [`void pcl::RangeImagePlanar::setDisparityImage (const float* disparity_image, int di_width, int di_height, float focal_length, float base_line, float desired_angular_resolution)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image_planar.cpp#L53)，代表函数。
- [`void pcl::RangeImagePlanar::setDepthImage (const float* depth_image, int di_width, int di_height, float di_center_x, float di_center_y, float di_focal_length_x, float di_focal_length_y, float desired_angular_resolution)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image_planar.cpp#L110)，代表函数。
- [`void pcl::RangeImagePlanar::setDepthImage (const unsigned short* depth_image, int di_width, int di_height, float di_center_x, float di_center_y, float di_focal_length_x, float di_focal_length_y, float desired_angular_resolution)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image_planar.cpp#L156)，代表函数。
