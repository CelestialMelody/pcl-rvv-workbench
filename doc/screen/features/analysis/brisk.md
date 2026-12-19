# BRISK 强度窗口和描述位

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

图像强度准备和矩形求和分别比较，保留采样对和描述位的顺序。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `BRISK2DEstimation::smoothedIntensity`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/brisk_2d.hpp#L211) · 暂缓优化

窗口内部可扩宽像素后求和，但端点和固定权重项占比受尺度影响。

遍历范围见 `ptr < end1`、`ptr < end_j`、`ptr < end2`、`ptr<end3`。

按行批量累计强度矩形和。

窗口内部可扩宽像素后求和，但端点和固定权重项占比受尺度影响。

**批量操作**　按行批量累计强度矩形和。

**复筛**　分段记录输入长度和本段在入口的时间占比。

连续计算足以覆盖装载和收尾则投入，否则关闭。

对照项包括边界取样和整数舍入。

## `BRISK2DEstimation::compute`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/brisk_2d.hpp#L438) · 推荐优化

积分图前的强度提取和采样后的点对比较各有固定输入，描述位写入保持原次序。

源码中的主要遍历范围为 `i < image_data.size()`、`k < ksize`、`row_index < height`、`col_index < width`、`i < points_`。

**批量操作**　批量提取强度并按采样对生成描述位。

**验收**　保留尺度与方向计算、ROI 剔除及积分图构造，核对比特排列。

## 本页定义

`features/include/pcl/features/impl/brisk_2d.hpp`

- [`template <typename PointInT, typename PointOutT, typename KeypointT, typename IntensityT> inline int pcl::BRISK2DEstimation<PointInT, PointOutT, KeypointT, IntensityT>::smoothedIntensity ( const std::vector<unsigned char> &image, int image_width, int, const std::vector<int> &integral_image, const float key_x, const float key_y, const unsigned int scale, const unsigned int rot, const unsigned int point) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/brisk_2d.hpp#L211)，代表函数。
- [`template <typename PointInT, typename PointOutT, typename KeypointT, typename IntensityT> void pcl::BRISK2DEstimation<PointInT, PointOutT, KeypointT, IntensityT>::compute ( PointCloudOutT &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/brisk_2d.hpp#L438)，代表函数。
