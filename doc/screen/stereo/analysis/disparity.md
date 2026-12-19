# 视差图后处理与反投影

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

每个像素按照已知图像尺寸和视差编码定位。

对照无效视差、纹理对齐、边界、深度与输出图像尺寸。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `DisparityMapConverter::compute`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/impl/disparity_map_converter.hpp#L237) · 推荐优化

相机参数整幅复用，多列可共享纵坐标比例。

源码中的主要遍历范围为 `row < disparity_map_height_`、`column < disparity_map_width_`。

**批量操作**　批量将视差还原为坐标和可选纹理。

**验收**　区分浮点视差和定点缩放，保留无效点 NaN 和纹理分支。

## `DigitalElevationMapBuilder::compute`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/digital_elevation_map.cpp#L78) · 推荐优化

阈值固定，量化前的三维换算可以独立进行。

源码中的主要遍历范围为 `column < disparity_map_width_`、`row < disparity_map_height_`、`index_column < resolution_column_`、`index_disparity < resolution_disparity_`。

**批量操作**　批量筛选视差并计算网格位置。

**验收**　开区间检查，直方图冲突按序更新，末端各网格统计复用原实现。

## `StereoMatching::medianFilter`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L82) · 暂缓优化

窗口有效数变化会改变中位数选择和复制量。

源码中的主要遍历范围为 `y < height_ - radius`、`x < width_ - radius`、`j <= radius`、`i <= radius`。

**批量操作**　按窗口并行筛出有效视差。

**复筛**　统计满窗比例与排序开销，验证固定尺寸选择网络是否覆盖主路径。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `StereoMatching::getVisualMap`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L125) · 推荐优化

一张图的比例固定，颜色分量可交错写。

源码中的主要遍历范围为 `y < height_`、`x < width_`。

**批量操作**　按视差符号与比例生成可视颜色。

**验收**　核对负视差特殊颜色和灰度窄化。

## `StereoMatching::leftRightCheck`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L162) · 推荐优化

目标图已固定，先按有效范围生成聚集下标。

源码中的主要遍历范围为 `y < height_`、`x < width_`。

**批量操作**　批量计算回查位置并判定左右差。

**验收**　保持除 16 的整数语义和严格大于时写入负八。

## `StereoMatching::getPointCloud(PointXYZRGB, texture)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L186) · 推荐优化

相机参数整幅复用，多列可共享纵坐标比例。

源码中的主要遍历范围为 `j < height_`、`i < width_`。

**批量操作**　批量将视差还原为坐标和可选纹理。

**验收**　区分浮点视差和定点缩放，保留无效点 NaN 和纹理分支。

## `StereoMatching::getPointCloud(PointXYZ)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L268) · 推荐优化

相机参数整幅复用，多列可共享纵坐标比例。

源码中的主要遍历范围为 `j < height_`、`i < width_`。

**批量操作**　批量将视差还原为坐标和可选纹理。

**验收**　区分浮点视差和定点缩放，保留无效点 NaN 和纹理分支。

## 本页定义

`stereo/include/pcl/stereo/impl/disparity_map_converter.hpp`

- [`template <typename PointT> void pcl::DisparityMapConverter<PointT>::compute(PointCloud& out_cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/impl/disparity_map_converter.hpp#L237)，代表函数。

`stereo/src/digital_elevation_map.cpp`

- [`void pcl::DigitalElevationMapBuilder::compute(pcl::PointCloud<PointDEM>& out_cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/digital_elevation_map.cpp#L78)，代表函数。

`stereo/src/stereo_matching.cpp`

- [`void pcl::StereoMatching::medianFilter(int radius)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L82)，代表函数。
- [`void pcl::StereoMatching::getVisualMap(pcl::PointCloud<pcl::RGB>::Ptr vMap)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L125)，代表函数。
- [`void pcl::StereoMatching::leftRightCheck()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L162)，代表函数。
- [`bool pcl::StereoMatching::getPointCloud(float u_c, float v_c, float focal, float baseline, pcl::PointCloud<pcl::PointXYZRGB>::Ptr cloud, pcl::PointCloud<pcl::RGB>::Ptr texture)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L186)，代表函数。
- [`bool pcl::StereoMatching::getPointCloud(float u_c, float v_c, float focal, float baseline, pcl::PointCloud<pcl::PointXYZ>::Ptr cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L268)，代表函数。
