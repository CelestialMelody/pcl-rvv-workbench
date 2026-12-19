# 视点与方向直方图

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `CRHEstimation::computeFeature`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/crh.hpp#L50) · 推荐优化

变换前需组装 grid，变换后每个法向的平面幅值独立，空间直方图还要逐箱除以总权。

**批量操作**　按索引合并点与法向，批量求幅值并归一化。

**相关计算**　[`transformPointCloudWithNormals(cloud, Matrix4)`](../../common/analysis/coordinates.md#transformpointcloudwithnormalscloud-matrix4)。

**验收**　保留 atan2、投票次序和 KISS FFT，频域首项先改写自身实部，后续除数读更新值，检查零权、直流、交织实虚部及末项。

## `VFHEstimation::computeFeature`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/vfh.hpp#L163) · 推荐优化

未指定法向时按稠密标志聚集求均值，SPFH 之后仍有整表法向点积，可并行缩放、取整及限界。

**批量操作**　归约法向并批量生成视点箱号。

**相关计算**　[`VFHEstimation::computePointSPFHSignature`](histogram.md#vfhestimationcomputepointspfhsignature)。

**验收**　对照给定法向和全无效输入，均值按有效数除，视点增量按全部索引数算，保序更新同箱并核对四段特征与视点段。

## 本页定义

`features/include/pcl/features/impl/crh.hpp`

- [`template<typename PointInT, typename PointNT, typename PointOutT> void pcl::CRHEstimation<PointInT, PointNT, PointOutT>::computeFeature (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/crh.hpp#L50)，代表函数。

`features/include/pcl/features/impl/vfh.hpp`

- [`template <typename PointInT, typename PointNT, typename PointOutT> void pcl::VFHEstimation<PointInT, PointNT, PointOutT>::computeFeature (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/vfh.hpp#L163)，代表函数。
