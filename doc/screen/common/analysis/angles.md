# 共享三维夹角

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

按扫描入口提供的向量对并行，比较每一对的返回值。法向模型会折为锐角，跟踪还要保留原角度，不能混用两套输出约定。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `getAngle3D(Vector4f)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L46) · 推荐优化

法向平面和法向球逐索引反复提供四分量向量，可批量归一、点乘与钳位。

调用位置见[`SampleConsensusModelNormalPlane::selectWithinDistance`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_plane.hpp#L48)、[`SampleConsensusModelNormalPlane::countWithinDistanceStandard`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_plane.hpp#L128)、[`SampleConsensusModelNormalSphere::countWithinDistance`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_sphere.hpp#L109)、[`tracking::ParticleFilterTracker::computeTransformedPointCloudWithNormal`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/include/pcl/tracking/impl/particle_filter.hpp#L297)。

**批量操作**　批量计算四维夹角的余弦输入。

普通实现分别归一化，float 点积转换到 double 后钳位。

SSE 与 AVX 锐角助手对点积取绝对值再近似求角，只供模型路径参考，跟踪的方向判断必须保留完整夹角。

**验收**　用法向平面和球的逐点输入对照归一化、零向量、第四分量、弧度与角度，保留双精度 acos 和下游阈值。

## `getAngle3D(Vector3f)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L58) · 推荐优化

圆柱模型求距、选点和计数都对法线与径向三维向量求角，两组分量可以按点并行。

调用位置见[`SampleConsensusModelCylinder::getDistancesToModel`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp#L143)、[`SampleConsensusModelCylinder::selectWithinDistance`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp#L182)、[`SampleConsensusModelCylinder::countWithinDistance`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp#L230)。

**批量操作**　批量计算三维夹角的余弦输入。

**验收**　以圆柱三条路径逐点核对零径向量、近平行与反向，保留钳位、双精度 acos、单位和阈值。

## 本页定义

`common/include/pcl/common/impl/common.hpp`

- [`inline double pcl::getAngle3D (const Eigen::Vector4f &v1, const Eigen::Vector4f &v2, const bool in_degree)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L46)，代表函数。
- [`inline double pcl::getAngle3D (const Eigen::Vector3f &v1, const Eigen::Vector3f &v2, const bool in_degree)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L58)，代表函数。
- [`inline __m128 pcl::acos_SSE (const __m128 &x)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L71)，x86 向量参考。
- [`inline __m128 pcl::getAcuteAngle3DSSE (const __m128 &x1, const __m128 &y1, const __m128 &z1, const __m128 &x2, const __m128 &y2, const __m128 &z2)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L93)，x86 向量参考。
- [`inline __m256 pcl::acos_AVX (const __m256 &x)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L104)，x86 向量参考。
- [`inline __m256 pcl::getAcuteAngle3DAVX (const __m256 &x1, const __m256 &y1, const __m256 &z1, const __m256 &x2, const __m256 &y2, const __m256 &z2)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L112)，x86 向量参考。
