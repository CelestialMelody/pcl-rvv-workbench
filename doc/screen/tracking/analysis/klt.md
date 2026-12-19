# 金字塔光流的窗口计算

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

每层图像在下一层生成前固定，单次跟踪迭代内插值权重对窗口共用。

核对常量图、斜坡、奇数尺寸、边缘复制、低纹理与亚像素位移。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `tracking::PyramidalKLTTracker::setPointsToTrack`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/pyramidal_klt.hpp#L78) · 推荐优化

点数受 keypoints_nbr_ 限制，图宽是公共除数。

源码中的遍历范围为 `i < keypoints_nbr_`。

循环上界取成员 keypoints_nbr_，输入索引至少包含这么多项时才用于比较。

**批量操作**　对一批线性索引同时生成行列坐标。

**验收**　保留原取模、整除和输入个数约定，检查行首尾。

## `tracking::PyramidalKLTTracker::derivatives`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/pyramidal_klt.hpp#L170) · 推荐优化

相邻输出复用固定三点权重，横纵两路均能跨列写回。

源码中的主要遍历范围为 `y < height`、`x < width`。

**批量操作**　分块形成两行暂存差分并组合梯度。

**验收**　保留左右补边及 3、10 系数顺序。

## `tracking::PyramidalKLTTracker::downsample`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/pyramidal_klt.hpp#L234) · 推荐优化

源行确定后列坐标规则，可按步长读并连续写。

源码中的主要遍历范围为 `i < width`、`j < height`。

**批量操作**　平滑后按映射下采样多列。

**相关计算**　[`tracking::PyramidalKLTTracker::convolveRows`](klt.md#trackingpyramidalklttrackerconvolverows)、[`tracking::PyramidalKLTTracker::convolveCols`](klt.md#trackingpyramidalklttrackerconvolvecols)。

**验收**　保留原尺寸换算与最后一列采样位置。

## `tracking::PyramidalKLTTracker::convolveRows`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/pyramidal_klt.hpp#L294) · 推荐优化

核系数在行列内共享，纵向也能沿列连续读。

源码中的主要遍历范围为 `j < height`、`i < last`、`k > -1`、`i < width`、`i < kernel_size_2_`。

**批量操作**　对相邻输出同步累加卷积核。

**验收**　先完成内部再复制端点，保持两遍次序。

## `tracking::PyramidalKLTTracker::convolveCols`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/pyramidal_klt.hpp#L328) · 推荐优化

核系数在行列内共享，纵向也能沿列连续读。

源码中的主要遍历范围为 `i < width`、`j < last`、`k > -1`、`j < height`、`j < kernel_size_2_`。

**批量操作**　对相邻输出同步累加卷积核。

**验收**　先完成内部再复制端点，保持两遍次序。

## `tracking::PyramidalKLTTracker::computePyramids`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/pyramidal_klt.hpp#L363) · 推荐优化

逐层递推之前存在一次完整的输入扫描。

源码中的主要遍历范围为 `i < static_cast<int>(input->size())`、`level < nb_levels_`。

**批量操作**　对已知强度类型批量抽取首层像素。

**相关计算**　[`tracking::PyramidalKLTTracker::derivatives`](klt.md#trackingpyramidalklttrackerderivatives)、[`tracking::PyramidalKLTTracker::downsample`](klt.md#trackingpyramidalklttrackerdownsample)。

**验收**　保持补边与各层生成顺序，自定义强度访问器回退。

## `tracking::PyramidalKLTTracker::spatialGradient`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/pyramidal_klt.hpp#L473) · 推荐优化

迭代位置确定后各像素可独立生成乘积。

源码中的主要遍历范围为 `y < track_height_`、`x < track_width_`。

**批量操作**　分块插值窗口并归约梯度矩或残差向量。

**验收**　保留行跨度、双线性系数及加和次序，检查后续收敛判定。

## `tracking::PyramidalKLTTracker::mismatchVector`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/pyramidal_klt.hpp#L517) · 推荐优化

迭代位置确定后各像素可独立生成乘积。

源码中的主要遍历范围为 `y < track_height_`、`x < track_width_`。

**批量操作**　分块插值窗口并归约梯度矩或残差向量。

**验收**　保留行跨度、双线性系数及加和次序，检查后续收敛判定。

## 本页定义

`tracking/include/pcl/tracking/impl/pyramidal_klt.hpp`

- [`template <typename PointInT, typename IntensityT> inline void pcl::tracking::PyramidalKLTTracker<PointInT, IntensityT>::setPointsToTrack( const pcl::PointIndicesConstPtr& points)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/pyramidal_klt.hpp#L78)，代表函数。
- [`template <typename PointInT, typename IntensityT> void pcl::tracking::PyramidalKLTTracker<PointInT, IntensityT>::derivatives(const FloatImage& src, FloatImage& grad_x, FloatImage& grad_y) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/pyramidal_klt.hpp#L170)，代表函数。
- [`template <typename PointInT, typename IntensityT> void pcl::tracking::PyramidalKLTTracker<PointInT, IntensityT>::downsample(const FloatImageConstPtr& input, FloatImageConstPtr& output) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/pyramidal_klt.hpp#L234)，代表函数。
- [`template <typename PointInT, typename IntensityT> void pcl::tracking::PyramidalKLTTracker<PointInT, IntensityT>::convolveRows( const FloatImageConstPtr& input, FloatImage& output) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/pyramidal_klt.hpp#L294)，代表函数。
- [`template <typename PointInT, typename IntensityT> void pcl::tracking::PyramidalKLTTracker<PointInT, IntensityT>::convolveCols(const FloatImageConstPtr& input, FloatImage& output) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/pyramidal_klt.hpp#L328)，代表函数。
- [`template <typename PointInT, typename IntensityT> void pcl::tracking::PyramidalKLTTracker<PointInT, IntensityT>::computePyramids( const PointCloudInConstPtr& input, std::vector<FloatImageConstPtr>& pyramid, pcl::InterpolationType border_type) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/pyramidal_klt.hpp#L363)，代表函数。
- [`template <typename PointInT, typename IntensityT> void pcl::tracking::PyramidalKLTTracker<PointInT, IntensityT>::spatialGradient( const FloatImage& img, const FloatImage& grad_x, const FloatImage& grad_y, const Eigen::Array2i& location, const Eigen::Array4f& weight, Eigen::ArrayXXf& win, Eigen::ArrayXXf& grad_x_win, Eigen::ArrayXXf& grad_y_win, Eigen::Array3f& covariance) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/pyramidal_klt.hpp#L473)，代表函数。
- [`template <typename PointInT, typename IntensityT> void pcl::tracking::PyramidalKLTTracker<PointInT, IntensityT>::mismatchVector( const Eigen::ArrayXXf& prev, const Eigen::ArrayXXf& prev_grad_x, const Eigen::ArrayXXf& prev_grad_y, const FloatImage& next, const Eigen::Array2i& location, const Eigen::Array4f& weight, Eigen::Array2f& b) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/pyramidal_klt.hpp#L517)，代表函数。
