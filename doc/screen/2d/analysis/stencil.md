# 图像卷积与核系数

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

把同一核系数广播到相邻输出列，内部区域使用固定偏移读，边界继续走原分支。

用非方形图、脉冲、常量和窄于向量的尾行核对像素及边缘。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `Convolution::filter`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/convolution.hpp#L45) · 推荐优化

核在整张有组织点云上复用，可省去内区逐像素的边界判断。

源码中的主要遍历范围为 `i < ih`、`j < iw`、`k < kh`、`l < kw`。

**批量操作**　沿列累加二维强度卷积。

**验收**　先保留整云复制，比较三种边界模式和非强度字段，输入与输出重合时回退。

## `kernel::gaussianKernel`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/kernel.hpp#L95) · 推荐优化

核边长可调，构造后的连续系数共享归一化因子，指数仍可逐点求值。

源码中的主要遍历范围为 `i < kernel_size_`、`j < kernel_size_`、`i < kernel.size()`。

**批量操作**　成批计算核坐标平方并按总和归一化。

**验收**　先保留 exp 和有序求和，核宽取奇数并检查 LoG 近零分母。

## `kernel::loGKernel`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/kernel.hpp#L121) · 推荐优化

核边长可调，构造后的连续系数共享归一化因子，指数仍可逐点求值。

源码中的主要遍历范围为 `i < kernel_size_`、`j < kernel_size_`、`i < kernel.size()`。

**批量操作**　成批计算核坐标平方并按总和归一化。

**验收**　先保留 exp 和有序求和，核宽取奇数并检查 LoG 近零分母。

## 本页定义

`2d/include/pcl/2d/impl/convolution.hpp`

- [`template <typename PointT> void pcl::Convolution<PointT>::filter(pcl::PointCloud<PointT>& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/convolution.hpp#L45)，代表函数。

`2d/include/pcl/2d/impl/kernel.hpp`

- [`template <typename PointT> void pcl::kernel<PointT>::gaussianKernel(pcl::PointCloud<PointT>& kernel)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/kernel.hpp#L95)，代表函数。
- [`template <typename PointT> void pcl::kernel<PointT>::loGKernel(pcl::PointCloud<PointT>& kernel)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/kernel.hpp#L121)，代表函数。
