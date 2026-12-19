# 粒子权重与可见性

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

同一轮的粒子集合先保持固定，重采样和跨轮更新按原次序进行。

核对零权重、等权、重复状态、非有限点和固定输入下的估计姿态。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `tracking::ParticleFilterTracker::normalizeWeight`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/particle_filter.hpp#L116) · 推荐优化

每次归约结束后下一次扫描的公共参数已经固定。

源码中的遍历范围为 `*particles_`。

非线性归一完成后点的 weight 已转为 float，随后才按 double 累加，不能用尚未窄化的结果求和。

**批量操作**　成批求权重极值、更新、求和再缩放。

非线性更新跳过零权，相等极值时整表设为均匀值。

求和按 double 顺序进行，最终除数先转成 float，和为零时再写均匀值。

**验收**　最小值含零而最大值跳过零，保留 fit_ratio、非线性权重函数和零和回退。

## `tracking::ParticleFilterTracker::computeTransformedPointCloudWithNormal`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/particle_filter.hpp#L297) · 推荐优化

坐标变换后还有独立的有效性和方向筛选。

源码中的遍历范围为 `i < cloud.size()`。

**批量操作**　对已变换的点批算夹角输入并压缩可见下标。

此处位置向量来自 getVector4fMap，不能照搬平面模型的末维清零。

**相关计算**　[`transformPointCloudWithNormals(cloud, Matrix4)`](../../common/analysis/coordinates.md#transformpointcloudwithnormalscloud-matrix4)、[`getAngle3D(Vector4f)`](../../common/analysis/angles.md#getangle3dvector4f)。

**验收**　先跳过无效坐标，按原夹角严格大于阈值收集，变换复用 common。

## `tracking::ParticleXYZRPY::weightedAverage`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/tracking.hpp#L133) · 推荐优化

粒子表按状态类型固定步距，位置分量已有可合批的加权项，角度按该状态原定义处理。

源码中的遍历范围为 `point != last`。

**批量操作**　按粒子批量累计加权位置和角度分量。

**验收**　保留不同状态的固定轴、逐项三角函数和末端反三角函数，核对角度跨界。

## `tracking::ParticleXYZR::weightedAverage`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/tracking.hpp#L323) · 推荐优化

粒子表按状态类型固定步距，位置分量已有可合批的加权项，角度按该状态原定义处理。

源码中的遍历范围为 `point != last`。

**批量操作**　按粒子批量累计加权位置和角度分量。

**验收**　保留不同状态的固定轴、逐项三角函数和末端反三角函数，核对角度跨界。

## `tracking::ParticleXYRPY::weightedAverage`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/tracking.hpp#L507) · 推荐优化

粒子表按状态类型固定步距，位置分量已有可合批的加权项，角度按该状态原定义处理。

源码中的遍历范围为 `point != last`。

**批量操作**　按粒子批量累计加权位置和角度分量。

**验收**　保留不同状态的固定轴、逐项三角函数和末端反三角函数，核对角度跨界。

## `tracking::ParticleXYRP::weightedAverage`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/tracking.hpp#L697) · 推荐优化

粒子表按状态类型固定步距，位置分量已有可合批的加权项，角度按该状态原定义处理。

源码中的遍历范围为 `point != last`。

**批量操作**　按粒子批量累计加权位置和角度分量。

**验收**　保留不同状态的固定轴、逐项三角函数和末端反三角函数，核对角度跨界。

## `tracking::ParticleXYR::weightedAverage`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/tracking.hpp#L884) · 推荐优化

粒子表按状态类型固定步距，位置分量已有可合批的加权项，角度按该状态原定义处理。

源码中的遍历范围为 `point != last`。

**批量操作**　按粒子批量累计加权位置和角度分量。

**验收**　保留不同状态的固定轴、逐项三角函数和末端反三角函数，核对角度跨界。

## 本页定义

`tracking/include/pcl/tracking/impl/particle_filter.hpp`

- [`template <typename PointInT, typename StateT> void pcl::tracking::ParticleFilterTracker<PointInT, StateT>::normalizeWeight()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/particle_filter.hpp#L116)，代表函数。
- [`template <typename PointInT, typename StateT> template <typename PointT, pcl::traits::HasNormal<PointT>> void pcl::tracking::ParticleFilterTracker<PointInT, StateT>::computeTransformedPointCloudWithNormal( const StateT& hypothesis, pcl::Indices& indices, PointCloudIn& cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/particle_filter.hpp#L297)，代表函数。

`tracking/include/pcl/tracking/impl/tracking.hpp`

- [`template <class InputIterator> static ParticleXYZRPY pcl::tracking::ParticleXYZRPY::weightedAverage(InputIterator first, InputIterator last)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/tracking.hpp#L133)，代表函数。
- [`template <class InputIterator> static ParticleXYZR pcl::tracking::ParticleXYZR::weightedAverage(InputIterator first, InputIterator last)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/tracking.hpp#L323)，代表函数。
- [`template <class InputIterator> static ParticleXYRPY pcl::tracking::ParticleXYRPY::weightedAverage(InputIterator first, InputIterator last)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/tracking.hpp#L507)，代表函数。
- [`template <class InputIterator> static ParticleXYRP pcl::tracking::ParticleXYRP::weightedAverage(InputIterator first, InputIterator last)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/tracking.hpp#L697)，代表函数。
- [`template <class InputIterator> static ParticleXYR pcl::tracking::ParticleXYR::weightedAverage(InputIterator first, InputIterator last)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/tracking.hpp#L884)，代表函数。
