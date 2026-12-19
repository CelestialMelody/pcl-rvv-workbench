# 点云字段提取为图像

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

有组织输入按线性像素下标输出，已知字段类型与偏移在全帧复用。

覆盖缺字段、无效点涂黑、空动态范围和通道极值。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `io::PointCloudImageExtractor::extract`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/point_cloud_image_extractors.hpp#L50) · 推荐优化

具体提取完成后仍有可选全图后处理。

源码中的遍历范围为 `i < cloud.size()`。

**批量操作**　成批量判断无效 XYZ 并清零对应像素。

**验收**　只在成功且开启涂黑时处理，按图像像素字节宽度清零。

## `io::PointCloudImageExtractorFromNormalField::extractImpl`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/point_cloud_image_extractors.hpp#L71) · 推荐优化

每个点固定转换为相邻三个字节。

源码中的遍历范围为 `i < cloud.size()`。

**批量操作**　跨点缩放法向或解包 RGB 写入三通道。

**验收**　比较法向平移乘 127、颜色位移和输出顺序。

## `io::PointCloudImageExtractorFromRGBField::extractImpl`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/point_cloud_image_extractors.hpp#L107) · 推荐优化

每个点固定转换为相邻三个字节。

源码中的遍历范围为 `i < cloud.size()`。

**批量操作**　跨点缩放法向或解包 RGB 写入三通道。

**验收**　比较法向平移乘 127、颜色位移和输出顺序。

## `io::PointCloudImageExtractorFromLabelField::extractImpl`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/point_cloud_image_extractors.hpp#L139) · 推荐优化

固定映射路径可以跨标签读取或窄化。

源码中的主要遍历范围为 `i < cloud.size()`、`cloud`、`labels`。

**批量操作**　并行取标签并生成像素码。

**验收**　随机颜色或动态建表保持首次出现顺序，按模式核对结果。

## `io::PointCloudImageExtractorWithScaling::extractImpl`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/point_cloud_image_extractors.hpp#L244) · 推荐优化

自动缩放先扫极值再映射，固定比例只需第二步。

源码中的主要遍历范围为 `cloud`、`i < cloud.size()`。

**批量操作**　批量确定数值范围并缩放输出。

**验收**　核对常量值、无缩放、非有限与窄化语义。

## 本页定义

`io/include/pcl/io/impl/point_cloud_image_extractors.hpp`

- [`template <typename PointT> bool pcl::io::PointCloudImageExtractor<PointT>::extract (const PointCloud& cloud, pcl::PCLImage& img) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/point_cloud_image_extractors.hpp#L50)，代表函数。
- [`template <typename PointT> bool pcl::io::PointCloudImageExtractorFromNormalField<PointT>::extractImpl (const PointCloud& cloud, pcl::PCLImage& img) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/point_cloud_image_extractors.hpp#L71)，代表函数。
- [`template <typename PointT> bool pcl::io::PointCloudImageExtractorFromRGBField<PointT>::extractImpl (const PointCloud& cloud, pcl::PCLImage& img) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/point_cloud_image_extractors.hpp#L107)，代表函数。
- [`template <typename PointT> bool pcl::io::PointCloudImageExtractorFromLabelField<PointT>::extractImpl (const PointCloud& cloud, pcl::PCLImage& img) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/point_cloud_image_extractors.hpp#L139)，代表函数。
- [`template <typename PointT> bool pcl::io::PointCloudImageExtractorWithScaling<PointT>::extractImpl (const PointCloud& cloud, pcl::PCLImage& img) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/point_cloud_image_extractors.hpp#L244)，代表函数。
