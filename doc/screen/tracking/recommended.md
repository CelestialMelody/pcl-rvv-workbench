# 推荐优化

本组共 16 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 推荐理由 |
| --- | --- | --- | --- |
| [`tracking::ParticleFilterTracker::genAliasTable`](analysis/alias.md#trackingparticlefiltertrackergenaliastable) | [`tracking/include/pcl/tracking/impl/particle_filter.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/particle_filter.hpp#L57) | 合批生成缩放权重、初始编号并双向分组 | 普通及 KLD 重采样均提供完整粒子表，前三次扫描只读权重或已定 q，之后消耗高低两栈的循环仍然递推。 |
| [`tracking::ParticleFilterTracker::normalizeWeight`](analysis/particles.md#trackingparticlefiltertrackernormalizeweight) | [`tracking/include/pcl/tracking/impl/particle_filter.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/particle_filter.hpp#L116) | 成批求权重极值、更新、求和再缩放 | 每次归约结束后下一次扫描的公共参数已经固定。 |
| [`tracking::ParticleFilterTracker::computeTransformedPointCloudWithNormal`](analysis/particles.md#trackingparticlefiltertrackercomputetransformedpointcloudwithnormal) | [`tracking/include/pcl/tracking/impl/particle_filter.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/particle_filter.hpp#L297) | 对已变换的点批算夹角输入并压缩可见下标 | 坐标变换后还有独立的有效性和方向筛选。 |
| [`tracking::PyramidalKLTTracker::setPointsToTrack`](analysis/klt.md#trackingpyramidalklttrackersetpointstotrack) | [`tracking/include/pcl/tracking/impl/pyramidal_klt.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/pyramidal_klt.hpp#L78) | 对一批线性索引同时生成行列坐标 | 点数受 keypoints_nbr_ 限制，图宽是公共除数。 |
| [`tracking::PyramidalKLTTracker::derivatives`](analysis/klt.md#trackingpyramidalklttrackerderivatives) | [`tracking/include/pcl/tracking/impl/pyramidal_klt.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/pyramidal_klt.hpp#L170) | 分块形成两行暂存差分并组合梯度 | 相邻输出复用固定三点权重，横纵两路均能跨列写回。 |
| [`tracking::PyramidalKLTTracker::downsample`](analysis/klt.md#trackingpyramidalklttrackerdownsample) | [`tracking/include/pcl/tracking/impl/pyramidal_klt.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/pyramidal_klt.hpp#L234) | 平滑后按映射下采样多列 | 源行确定后列坐标规则，可按步长读并连续写。 |
| [`tracking::PyramidalKLTTracker::convolveRows`](analysis/klt.md#trackingpyramidalklttrackerconvolverows) | [`tracking/include/pcl/tracking/impl/pyramidal_klt.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/pyramidal_klt.hpp#L294) | 对相邻输出同步累加卷积核 | 核系数在行列内共享，纵向也能沿列连续读。 |
| [`tracking::PyramidalKLTTracker::convolveCols`](analysis/klt.md#trackingpyramidalklttrackerconvolvecols) | [`tracking/include/pcl/tracking/impl/pyramidal_klt.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/pyramidal_klt.hpp#L328) | 对相邻输出同步累加卷积核 | 核系数在行列内共享，纵向也能沿列连续读。 |
| [`tracking::PyramidalKLTTracker::computePyramids`](analysis/klt.md#trackingpyramidalklttrackercomputepyramids) | [`tracking/include/pcl/tracking/impl/pyramidal_klt.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/pyramidal_klt.hpp#L363) | 对已知强度类型批量抽取首层像素 | 逐层递推之前存在一次完整的输入扫描。 |
| [`tracking::PyramidalKLTTracker::spatialGradient`](analysis/klt.md#trackingpyramidalklttrackerspatialgradient) | [`tracking/include/pcl/tracking/impl/pyramidal_klt.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/pyramidal_klt.hpp#L473) | 分块插值窗口并归约梯度矩或残差向量 | 迭代位置确定后各像素可独立生成乘积。 |
| [`tracking::PyramidalKLTTracker::mismatchVector`](analysis/klt.md#trackingpyramidalklttrackermismatchvector) | [`tracking/include/pcl/tracking/impl/pyramidal_klt.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/pyramidal_klt.hpp#L517) | 分块插值窗口并归约梯度矩或残差向量 | 迭代位置确定后各像素可独立生成乘积。 |
| [`tracking::ParticleXYZRPY::weightedAverage`](analysis/particles.md#trackingparticlexyzrpyweightedaverage) | [`tracking/include/pcl/tracking/impl/tracking.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/tracking.hpp#L133) | 按粒子批量累计加权位置和角度分量 | 粒子表按状态类型固定步距，位置分量已有可合批的加权项，角度按该状态原定义处理。 |
| [`tracking::ParticleXYZR::weightedAverage`](analysis/particles.md#trackingparticlexyzrweightedaverage) | [`tracking/include/pcl/tracking/impl/tracking.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/tracking.hpp#L323) | 按粒子批量累计加权位置和角度分量 | 粒子表按状态类型固定步距，位置分量已有可合批的加权项，角度按该状态原定义处理。 |
| [`tracking::ParticleXYRPY::weightedAverage`](analysis/particles.md#trackingparticlexyrpyweightedaverage) | [`tracking/include/pcl/tracking/impl/tracking.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/tracking.hpp#L507) | 按粒子批量累计加权位置和角度分量 | 粒子表按状态类型固定步距，位置分量已有可合批的加权项，角度按该状态原定义处理。 |
| [`tracking::ParticleXYRP::weightedAverage`](analysis/particles.md#trackingparticlexyrpweightedaverage) | [`tracking/include/pcl/tracking/impl/tracking.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/tracking.hpp#L697) | 按粒子批量累计加权位置和角度分量 | 粒子表按状态类型固定步距，位置分量已有可合批的加权项，角度按该状态原定义处理。 |
| [`tracking::ParticleXYR::weightedAverage`](analysis/particles.md#trackingparticlexyrweightedaverage) | [`tracking/include/pcl/tracking/impl/tracking.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/tracking.hpp#L884) | 按粒子批量累计加权位置和角度分量 | 粒子表按状态类型固定步距，位置分量已有可合批的加权项，角度按该状态原定义处理。 |

## 定义归属

### `tracking::ParticleFilterTracker::genAliasTable`

`tracking/include/pcl/tracking/impl/particle_filter.hpp`

- 代表函数　[`template <typename PointInT, typename StateT> void pcl::tracking::ParticleFilterTracker<PointInT, StateT>::genAliasTable( std::vector<int>& a, std::vector<double>& q, const PointCloudStateConstPtr& particles)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/particle_filter.hpp#L57)

### `tracking::ParticleFilterTracker::normalizeWeight`

`tracking/include/pcl/tracking/impl/particle_filter.hpp`

- 代表函数　[`template <typename PointInT, typename StateT> void pcl::tracking::ParticleFilterTracker<PointInT, StateT>::normalizeWeight()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/particle_filter.hpp#L116)

### `tracking::ParticleFilterTracker::computeTransformedPointCloudWithNormal`

`tracking/include/pcl/tracking/impl/particle_filter.hpp`

- 代表函数　[`template <typename PointInT, typename StateT> template <typename PointT, pcl::traits::HasNormal<PointT>> void pcl::tracking::ParticleFilterTracker<PointInT, StateT>::computeTransformedPointCloudWithNormal( const StateT& hypothesis, pcl::Indices& indices, PointCloudIn& cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/particle_filter.hpp#L297)

### `tracking::PyramidalKLTTracker::setPointsToTrack`

`tracking/include/pcl/tracking/impl/pyramidal_klt.hpp`

- 代表函数　[`template <typename PointInT, typename IntensityT> inline void pcl::tracking::PyramidalKLTTracker<PointInT, IntensityT>::setPointsToTrack( const pcl::PointIndicesConstPtr& points)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/pyramidal_klt.hpp#L78)

### `tracking::PyramidalKLTTracker::derivatives`

`tracking/include/pcl/tracking/impl/pyramidal_klt.hpp`

- 代表函数　[`template <typename PointInT, typename IntensityT> void pcl::tracking::PyramidalKLTTracker<PointInT, IntensityT>::derivatives(const FloatImage& src, FloatImage& grad_x, FloatImage& grad_y) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/pyramidal_klt.hpp#L170)

### `tracking::PyramidalKLTTracker::downsample`

`tracking/include/pcl/tracking/impl/pyramidal_klt.hpp`

- 代表函数　[`template <typename PointInT, typename IntensityT> void pcl::tracking::PyramidalKLTTracker<PointInT, IntensityT>::downsample(const FloatImageConstPtr& input, FloatImageConstPtr& output) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/pyramidal_klt.hpp#L234)

### `tracking::PyramidalKLTTracker::convolveRows`

`tracking/include/pcl/tracking/impl/pyramidal_klt.hpp`

- 代表函数　[`template <typename PointInT, typename IntensityT> void pcl::tracking::PyramidalKLTTracker<PointInT, IntensityT>::convolveRows( const FloatImageConstPtr& input, FloatImage& output) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/pyramidal_klt.hpp#L294)

### `tracking::PyramidalKLTTracker::convolveCols`

`tracking/include/pcl/tracking/impl/pyramidal_klt.hpp`

- 代表函数　[`template <typename PointInT, typename IntensityT> void pcl::tracking::PyramidalKLTTracker<PointInT, IntensityT>::convolveCols(const FloatImageConstPtr& input, FloatImage& output) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/pyramidal_klt.hpp#L328)

### `tracking::PyramidalKLTTracker::computePyramids`

`tracking/include/pcl/tracking/impl/pyramidal_klt.hpp`

- 代表函数　[`template <typename PointInT, typename IntensityT> void pcl::tracking::PyramidalKLTTracker<PointInT, IntensityT>::computePyramids( const PointCloudInConstPtr& input, std::vector<FloatImageConstPtr>& pyramid, pcl::InterpolationType border_type) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/pyramidal_klt.hpp#L363)

### `tracking::PyramidalKLTTracker::spatialGradient`

`tracking/include/pcl/tracking/impl/pyramidal_klt.hpp`

- 代表函数　[`template <typename PointInT, typename IntensityT> void pcl::tracking::PyramidalKLTTracker<PointInT, IntensityT>::spatialGradient( const FloatImage& img, const FloatImage& grad_x, const FloatImage& grad_y, const Eigen::Array2i& location, const Eigen::Array4f& weight, Eigen::ArrayXXf& win, Eigen::ArrayXXf& grad_x_win, Eigen::ArrayXXf& grad_y_win, Eigen::Array3f& covariance) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/pyramidal_klt.hpp#L473)

### `tracking::PyramidalKLTTracker::mismatchVector`

`tracking/include/pcl/tracking/impl/pyramidal_klt.hpp`

- 代表函数　[`template <typename PointInT, typename IntensityT> void pcl::tracking::PyramidalKLTTracker<PointInT, IntensityT>::mismatchVector( const Eigen::ArrayXXf& prev, const Eigen::ArrayXXf& prev_grad_x, const Eigen::ArrayXXf& prev_grad_y, const FloatImage& next, const Eigen::Array2i& location, const Eigen::Array4f& weight, Eigen::Array2f& b) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/pyramidal_klt.hpp#L517)

### `tracking::ParticleXYZRPY::weightedAverage`

`tracking/include/pcl/tracking/impl/tracking.hpp`

- 代表函数　[`template <class InputIterator> static ParticleXYZRPY pcl::tracking::ParticleXYZRPY::weightedAverage(InputIterator first, InputIterator last)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/tracking.hpp#L133)

### `tracking::ParticleXYZR::weightedAverage`

`tracking/include/pcl/tracking/impl/tracking.hpp`

- 代表函数　[`template <class InputIterator> static ParticleXYZR pcl::tracking::ParticleXYZR::weightedAverage(InputIterator first, InputIterator last)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/tracking.hpp#L323)

### `tracking::ParticleXYRPY::weightedAverage`

`tracking/include/pcl/tracking/impl/tracking.hpp`

- 代表函数　[`template <class InputIterator> static ParticleXYRPY pcl::tracking::ParticleXYRPY::weightedAverage(InputIterator first, InputIterator last)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/tracking.hpp#L507)

### `tracking::ParticleXYRP::weightedAverage`

`tracking/include/pcl/tracking/impl/tracking.hpp`

- 代表函数　[`template <class InputIterator> static ParticleXYRP pcl::tracking::ParticleXYRP::weightedAverage(InputIterator first, InputIterator last)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/tracking.hpp#L697)

### `tracking::ParticleXYR::weightedAverage`

`tracking/include/pcl/tracking/impl/tracking.hpp`

- 代表函数　[`template <class InputIterator> static ParticleXYR pcl::tracking::ParticleXYR::weightedAverage(InputIterator first, InputIterator last)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/tracking.hpp#L884)
