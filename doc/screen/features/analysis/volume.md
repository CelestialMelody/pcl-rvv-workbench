# 形状上下文的体积表

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `ShapeContext3DEstimation::initCompute`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/3dsc.hpp#L52) · 暂缓优化

半径边界完成后同一仰角下各径向区间独立，沿最内存储维写表，方位方向复用相同体积。

**批量操作**　按半径批算相邻立方差与体积。

**复筛**　先查半径箱数及 pow 调用和浮点环境要求，保持两次 partial_sum 顺序，单独移出方位循环不再获益则停止，否则核对每格与描述子再试。

## `UniqueShapeContext::initCompute`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/usc.hpp#L53) · 暂缓优化

半径边界完成后同一仰角下各径向区间独立，沿最内存储维写表，方位方向复用相同体积。

**批量操作**　按半径批算相邻立方差与体积。

**复筛**　先查半径箱数及 pow 调用和浮点环境要求，保持两次 partial_sum 顺序，单独移出方位循环不再获益则停止，否则核对每格与描述子再试。

## 本页定义

`features/include/pcl/features/impl/3dsc.hpp`

- [`template <typename PointInT, typename PointNT, typename PointOutT> bool pcl::ShapeContext3DEstimation<PointInT, PointNT, PointOutT>::initCompute ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/3dsc.hpp#L52)，代表函数。

`features/include/pcl/features/impl/usc.hpp`

- [`template <typename PointInT, typename PointOutT, typename PointRFT> bool pcl::UniqueShapeContext<PointInT, PointOutT, PointRFT>::initCompute ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/usc.hpp#L53)，代表函数。
