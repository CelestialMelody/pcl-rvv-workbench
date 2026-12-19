# 形态学与二值运算

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

图像以点的 intensity 字段承载像素，邻域操作仅对读写分离的内区并行。

用边缘孤点、全零、全一、非二值和不同尺寸图对照输出。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `Morphology::erosionBinary`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L46) · 推荐优化

每个输出中心只读邻域，按列保留尚未结束的掩码，比较不同命中率下多做的核访问。

源码中的主要遍历范围为 `i < height`、`j < width`、`k < kernel_height`、`l < kernel_width`。

**批量操作**　并行判断活动核覆盖的多个中心像素。

**验收**　全批结论确定后才跳过其余核点，检查越界跳过及等于 1 的判定。

## `Morphology::dilationBinary`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L97) · 推荐优化

每个输出中心只读邻域，按列保留尚未结束的掩码，比较不同命中率下多做的核访问。

源码中的主要遍历范围为 `i < height`、`j < width`、`k < kernel_height`、`l < kernel_width`。

**批量操作**　并行判断活动核覆盖的多个中心像素。

**验收**　全批结论确定后才跳过其余核点，检查越界跳过及等于 1 的判定。

## `Morphology::erosionGray`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L163) · 推荐优化

同一核偏移影响多个独立中心，减少标量条件更新。

源码中的主要遍历范围为 `i < height`、`j < width`、`k < kernel_height`、`l < kernel_width`。

**批量操作**　保序更新多个灰度窗口的极值。

**验收**　按原核序保留负一哨兵的再初始化语义，覆盖负值及空支持域。

## `Morphology::dilationGray`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L205) · 推荐优化

同一核偏移影响多个独立中心，减少标量条件更新。

源码中的主要遍历范围为 `i < height`、`j < width`、`k < kernel_height`、`l < kernel_width`。

**批量操作**　保序更新多个灰度窗口的极值。

**验收**　按原核序保留负一哨兵的再初始化语义，覆盖负值及空支持域。

## `Morphology::subtractionBinary`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L268) · 推荐优化

输出尺寸取两维较小值，双输入比较后可直接生成零或一。

源码中的遍历范围为 `i < output.size()`。

**批量操作**　按线性位置合并两张二值图。

**验收**　不改变线性配对方式，检查不等宽图和非 0/1 值。

## `Morphology::unionBinary`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L288) · 推荐优化

输出尺寸取两维较小值，双输入比较后可直接生成零或一。

源码中的遍历范围为 `i < output.size()`。

**批量操作**　按线性位置合并两张二值图。

**验收**　不改变线性配对方式，检查不等宽图和非 0/1 值。

## `Morphology::intersectionBinary`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L308) · 推荐优化

输出尺寸取两维较小值，双输入比较后可直接生成零或一。

源码中的遍历范围为 `i < output.size()`。

**批量操作**　按线性位置合并两张二值图。

**验收**　不改变线性配对方式，检查不等宽图和非 0/1 值。

## `Morphology::structuringElementCircular`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L328) · 推荐优化

半径可调，每一行复用纵向平方项，比较后连续写核。

源码中的主要遍历范围为 `i < dim`、`j < dim`。

**批量操作**　并行比较网格到圆心的平方距离。

**验收**　直径按两倍半径取值，圆周等号不入选。

## 本页定义

`2d/include/pcl/2d/impl/morphology.hpp`

- [`template <typename PointT> void pcl::Morphology<PointT>::erosionBinary(pcl::PointCloud<PointT>& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L46)，代表函数。
- [`template <typename PointT> void pcl::Morphology<PointT>::dilationBinary(pcl::PointCloud<PointT>& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L97)，代表函数。
- [`template <typename PointT> void pcl::Morphology<PointT>::erosionGray(pcl::PointCloud<PointT>& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L163)，代表函数。
- [`template <typename PointT> void pcl::Morphology<PointT>::dilationGray(pcl::PointCloud<PointT>& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L205)，代表函数。
- [`template <typename PointT> void pcl::Morphology<PointT>::subtractionBinary(pcl::PointCloud<PointT>& output, const pcl::PointCloud<PointT>& input1, const pcl::PointCloud<PointT>& input2)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L268)，代表函数。
- [`template <typename PointT> void pcl::Morphology<PointT>::unionBinary(pcl::PointCloud<PointT>& output, const pcl::PointCloud<PointT>& input1, const pcl::PointCloud<PointT>& input2)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L288)，代表函数。
- [`template <typename PointT> void pcl::Morphology<PointT>::intersectionBinary(pcl::PointCloud<PointT>& output, const pcl::PointCloud<PointT>& input1, const pcl::PointCloud<PointT>& input2)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L308)，代表函数。
- [`template <typename PointT> void pcl::Morphology<PointT>::structuringElementCircular(pcl::PointCloud<PointT>& kernel, const int radius)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L328)，代表函数。
