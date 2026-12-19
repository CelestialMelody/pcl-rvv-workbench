# 有组织点云的深度滤波

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

行内各输出使用固定邻域偏移，分辨率变化之后重新确定输入步长。

逐层检查图像大小、色彩、无效深度和边界像素。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `FastBilateralFilter::applyFilter`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/fast_bilateral.hpp#L50) · 推荐优化

网格累加有冲突，之前的深度极值和无效值替换已能逐点并行，平滑按相邻输出另验。

源码中的主要遍历范围为 `output`、`x < input_->width`、`y < input_->height`、`dim < 3`、`n_iter < 2`。

**批量操作**　批量求深度范围、替换无效值并平滑小网格。

**验收**　保留散点投票顺序，平滑按维完成后再插值，比较分母接近零的输出，OMP 限一线程。

## `FastBilateralFilterOMP::applyFilter`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/fast_bilateral_omp.hpp#L61) · 推荐优化

网格累加有冲突，之前的深度极值和无效值替换已能逐点并行，平滑按相邻输出另验。

源码中的主要遍历范围为 `output`、`i < static_cast<long int>(output.size())`、`i < static_cast<long int>(small_width * small_height)`、`x < end_x && x < input_->width`、`y < end_y && y < input_->height`。

**批量操作**　批量求深度范围、替换无效值并平滑小网格。

**验收**　保留散点投票顺序，平滑按维完成后再插值，比较分母接近零的输出，OMP 限一线程。

## `MedianFilter::applyFilter`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/median_filter.hpp#L45) · 暂缓优化

无效邻点改变参与排序的数量，固定比较网络覆盖程度未知。

源码中的主要遍历范围为 `y < height`、`x < width`、`y_dev <= window_size_/2`、`x_dev <= window_size_/2`。

**批量操作**　对固定小窗口跨像素求中位深度。

**复筛**　统计满窗率并比较满窗选择网络与原 nth_element 加回退开销。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `filters::Pyramid<PointT>::compute`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/pyramid.hpp#L99) · 推荐优化

每层输入已固定，邻域重叠只涉及读取，可跨输出中心复用权重，保留各点型独有的通道写回。

源码中的主要遍历范围为 `l <= levels_`、`i < next.height`、`j < next.width`、`m < kernel_rows`、`n < kernel_cols`。

以源码树中可见的 pyramid.h 模板及显式特化为范围，安装头列表未单列该头，开工前确认消费端的包含路径。

**批量操作**　跨降采样中心累计窗口权重和通道值。

**验收**　核对稠密与缺失点、零权重、颜色截断和各层尺寸。

## `filters::Pyramid<pcl::PointXYZRGB>::compute`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/pyramid.cpp#L47) · 推荐优化

每层输入已固定，邻域重叠只涉及读取，可跨输出中心复用权重，保留各点型独有的通道写回。

源码中的主要遍历范围为 `l <= levels_`、`i < static_cast<int>(next.height)`、`j < static_cast<int>(next.width)`、`m < kernel_rows`、`n < kernel_cols`。

以源码树中可见的 pyramid.h 模板及显式特化为范围，安装头列表未单列该头，开工前确认消费端的包含路径。

**批量操作**　跨降采样中心累计窗口权重和通道值。

**验收**　核对稠密与缺失点、零权重、颜色截断和各层尺寸。

## `filters::Pyramid<pcl::PointXYZRGBA>::compute`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/pyramid.cpp#L170) · 推荐优化

每层输入已固定，邻域重叠只涉及读取，可跨输出中心复用权重，保留各点型独有的通道写回。

源码中的主要遍历范围为 `l <= levels_`、`i < static_cast<int>(next.height)`、`j < static_cast<int>(next.width)`、`m < kernel_rows`、`n < kernel_cols`。

以源码树中可见的 pyramid.h 模板及显式特化为范围，安装头列表未单列该头，开工前确认消费端的包含路径。

**批量操作**　跨降采样中心累计窗口权重和通道值。

**验收**　核对稠密与缺失点、零权重、颜色截断和各层尺寸。

## `filters::Pyramid<pcl::RGB>::compute`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/pyramid.cpp#L305) · 推荐优化

每层输入已固定，邻域重叠只涉及读取，可跨输出中心复用权重，保留各点型独有的通道写回。

源码中的主要遍历范围为 `l <= levels_`、`i < static_cast<int>(next.height)`、`j < static_cast<int>(next.width)`、`m < kernel_rows`、`n < kernel_cols`。

以源码树中可见的 pyramid.h 模板及显式特化为范围，安装头列表未单列该头，开工前确认消费端的包含路径。

**批量操作**　跨降采样中心累计窗口权重和通道值。

**验收**　核对稠密与缺失点、零权重、颜色截断和各层尺寸。

## 本页定义

`filters/include/pcl/filters/impl/fast_bilateral.hpp`

- [`template <typename PointT> void pcl::FastBilateralFilter<PointT>::applyFilter (PointCloud &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/fast_bilateral.hpp#L50)，代表函数。

`filters/include/pcl/filters/impl/fast_bilateral_omp.hpp`

- [`template <typename PointT> void pcl::FastBilateralFilterOMP<PointT>::applyFilter (PointCloud &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/fast_bilateral_omp.hpp#L61)，代表函数。

`filters/include/pcl/filters/impl/median_filter.hpp`

- [`template <typename PointT> void pcl::MedianFilter<PointT>::applyFilter (PointCloud &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/median_filter.hpp#L45)，代表函数。

`filters/include/pcl/filters/impl/pyramid.hpp`

- [`template <typename PointT> void pcl::filters::Pyramid<PointT>::compute (std::vector<PointCloudPtr>& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/pyramid.hpp#L99)，代表函数。

`filters/src/pyramid.cpp`

- [`template <> inline void pcl::filters::Pyramid<pcl::PointXYZRGB>::compute( std::vector<Pyramid<pcl::PointXYZRGB>::PointCloudPtr>& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/pyramid.cpp#L47)，代表函数。
- [`template <> inline void pcl::filters::Pyramid<pcl::PointXYZRGBA>::compute( std::vector<Pyramid<pcl::PointXYZRGBA>::PointCloudPtr>& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/pyramid.cpp#L170)，代表函数。
- [`template <> inline void pcl::filters::Pyramid<pcl::RGB>::compute(std::vector<Pyramid<pcl::RGB>::PointCloudPtr>& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/pyramid.cpp#L305)，代表函数。
