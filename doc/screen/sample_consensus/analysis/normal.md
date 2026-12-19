# 法向加权残差

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

位置与法向按相同下标聚集，先并行几何距离和点积，夹角调用维持普通精度。

用非单位、反向、零法向和曲率极端值对照，阈值附近逐点比命中。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `SampleConsensusModelCone::getDistancesToModel`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp#L149) · 推荐优化

轴线参数共用，投影与法向夹角前的运算独立。

源码中的遍历范围为 `i < indices_->size()`。

该入口按样本顺序写满距离向量，需要给每一个位置保留结果，不能直接复用阈值筛选的跳过规则。

**批量操作**　同批计算轴距和模型表面方向再加权。

**相关计算**　[`getAngle3D(Vector4f)`](../../common/analysis/angles.md#getangle3dvector4f)。

**验收**　保留锥角或柱半径公式，遵循各自欧氏项预检，最终严格小于，覆盖轴上退化点。

## `SampleConsensusModelCone::selectWithinDistance`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp#L205) · 推荐优化

轴线参数共用，投影与法向夹角前的运算独立。

源码中的遍历范围为 `i < indices_->size()`。

按每块掩码的命中数推进写指针，对下标和 error_sqr_dists_ 同步压缩，单查两者在零命中和验模失败后的状态。

**批量操作**　同批计算轴距和模型表面方向再加权。

**相关计算**　[`getAngle3D(Vector4f)`](../../common/analysis/angles.md#getangle3dvector4f)。

**验收**　保留锥角或柱半径公式，遵循各自欧氏项预检，最终严格小于，覆盖轴上退化点。

## `SampleConsensusModelCone::countWithinDistance`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp#L273) · 推荐优化

轴线参数共用，投影与法向夹角前的运算独立。

源码中的遍历范围为 `i < indices_->size()`。

只累加每批命中位数，最后与逐点计数比较，不引入选择入口的写回成本。

**批量操作**　同批计算轴距和模型表面方向再加权。

**相关计算**　[`getAngle3D(Vector4f)`](../../common/analysis/angles.md#getangle3dvector4f)。

**验收**　保留锥角或柱半径公式，遵循各自欧氏项预检，最终严格小于，覆盖轴上退化点。

## `SampleConsensusModelCylinder::getDistancesToModel`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp#L143) · 推荐优化

轴线参数共用，投影与法向夹角前的运算独立。

源码中的遍历范围为 `i < indices_->size()`。

该入口按样本顺序写满距离向量，需要给每一个位置保留结果，不能直接复用阈值筛选的跳过规则。

**批量操作**　同批计算轴距和模型表面方向再加权。

**相关计算**　[`getAngle3D(Vector3f)`](../../common/analysis/angles.md#getangle3dvector3f)。

**验收**　保留锥角或柱半径公式，遵循各自欧氏项预检，最终严格小于，覆盖轴上退化点。

## `SampleConsensusModelCylinder::selectWithinDistance`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp#L182) · 推荐优化

轴线参数共用，投影与法向夹角前的运算独立。

源码中的遍历范围为 `i < indices_->size()`。

按每块掩码的命中数推进写指针，对下标和 error_sqr_dists_ 同步压缩，单查两者在零命中和验模失败后的状态。

**批量操作**　同批计算轴距和模型表面方向再加权。

**相关计算**　[`getAngle3D(Vector3f)`](../../common/analysis/angles.md#getangle3dvector3f)。

**验收**　保留锥角或柱半径公式，遵循各自欧氏项预检，最终严格小于，覆盖轴上退化点。

## `SampleConsensusModelCylinder::countWithinDistance`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp#L230) · 推荐优化

轴线参数共用，投影与法向夹角前的运算独立。

源码中的遍历范围为 `i < indices_->size()`。

只累加每批命中位数，最后与逐点计数比较，不引入选择入口的写回成本。

**批量操作**　同批计算轴距和模型表面方向再加权。

**相关计算**　[`getAngle3D(Vector3f)`](../../common/analysis/angles.md#getangle3dvector3f)。

**验收**　保留锥角或柱半径公式，遵循各自欧氏项预检，最终严格小于，覆盖轴上退化点。

## `SampleConsensusModelNormalPlane::selectWithinDistance`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_plane.hpp#L48) · 推荐优化

同一平面对应一批点和法向，权重随点独立变化。

源码中的遍历范围为 `i < indices_->size()`。

按每块掩码的命中数推进写指针，对下标和 error_sqr_dists_ 同步压缩，单查两者在零命中和验模失败后的状态。

**批量操作**　同时计算平面距离、法向夹角输入和曲率权重。

缺法向或模型无效时清空 inliers 后直接返回，有效模型才清空误差表。

小于阈值时两路同步追加，error_sqr_dists_ 存本次 distance，未再平方。

近似夹角需另查非单位输入、零法向与阈值两侧，不能保证分类时保留原 acos。

**相关计算**　[`getAngle3D(Vector4f)`](../../common/analysis/angles.md#getangle3dvector4f)。

**验收**　保留法向归一、锐角折叠和曲率修正，严格小于才命中，不能直接套用 x86 近似反余弦。

## `SampleConsensusModelNormalPlane::countWithinDistance`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_plane.hpp#L104) · 推荐优化

同一平面对应一批点和法向，权重随点独立变化。

源码中的主要遍历范围为 `i < indices_->size()`、`(i + 4) <= indices_->size()`。

入口先校验，AVX 与 AVX2 同时启用时选 AVX，否则满足 SSE、SSE2 和 SSE4.1 时选 SSE，RV64 落到 [Standard](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_plane.hpp#L128)，它也从指定位置接管 x86 尾部。

[RANSAC](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/ransac.hpp#L56)每个有效假设先调用计数，确定模型之后才收集下标，计数路径不分配命中数组。

[法平面对照](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/test/sample_consensus/test_sample_consensus_plane_models.cpp#L478)从 10000 点中随机取子集，构造归一化法向，允许 x86 与普通计数相差至多 2，不能据此放宽 RVV 的判断。

**待查角度**　[x86 锐角助手](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L93)对点积绝对值截顶后作近似，先在普通归一化后的余弦区间 [−1, 1] 检查端点、零向量、非单位法向和阈值两侧，只有逐点分类保持一致才试近似，否则保留普通 acos。

只累加每批命中位数，最后与逐点计数比较，不引入选择入口的写回成本。

**批量操作**　同时计算平面距离、法向夹角输入和曲率权重。

[计数用例](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/test/sample_consensus/test_sample_consensus_plane_models.cpp#L524)的差值断言仅在对应 x86 宏下执行。

RV64 需另查逐点命中位、有效起点、整批和尾段。

**相关计算**　[`getAngle3D(Vector4f)`](../../common/analysis/angles.md#getangle3dvector4f)。

**验收**　保留法向归一、锐角折叠和曲率修正，严格小于才命中，不能直接套用 x86 近似反余弦。

## `SampleConsensusModelNormalPlane::getDistancesToModel`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_plane.hpp#L291) · 推荐优化

同一平面对应一批点和法向，权重随点独立变化。

源码中的遍历范围为 `i < indices_->size()`。

该入口按样本顺序写满距离向量，需要给每一个位置保留结果，不能直接复用阈值筛选的跳过规则。

**批量操作**　同时计算平面距离、法向夹角输入和曲率权重。

**相关计算**　[`getAngle3D(Vector4f)`](../../common/analysis/angles.md#getangle3dvector4f)。

**验收**　保留法向归一、锐角折叠和曲率修正，严格小于才命中，不能直接套用 x86 近似反余弦。

## `SampleConsensusModelNormalSphere::selectWithinDistance`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_sphere.hpp#L48) · 推荐优化

径向分量可跨点归一，选择与计数还能先筛欧氏项。

源码中的遍历范围为 `i < indices_->size()`。

按每块掩码的命中数推进写指针，对下标和 error_sqr_dists_ 同步压缩，单查两者在零命中和验模失败后的状态。

**批量操作**　按球心差向量并行求径向偏差与法向权重。

**相关计算**　[`getAngle3D(Vector4f)`](../../common/analysis/angles.md#getangle3dvector4f)。

**验收**　距离表不提前剔除，保留超过阈值的早退和最终严格比较。

## `SampleConsensusModelNormalSphere::countWithinDistance`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_sphere.hpp#L109) · 推荐优化

径向分量可跨点归一，选择与计数还能先筛欧氏项。

源码中的遍历范围为 `i < indices_->size()`。

只累加每批命中位数，最后与逐点计数比较，不引入选择入口的写回成本。

**批量操作**　按球心差向量并行求径向偏差与法向权重。

**相关计算**　[`getAngle3D(Vector4f)`](../../common/analysis/angles.md#getangle3dvector4f)。

**验收**　距离表不提前剔除，保留超过阈值的早退和最终严格比较。

## `SampleConsensusModelNormalSphere::getDistancesToModel`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_sphere.hpp#L160) · 推荐优化

径向分量可跨点归一，选择与计数还能先筛欧氏项。

源码中的遍历范围为 `i < indices_->size()`。

该入口按样本顺序写满距离向量，需要给每一个位置保留结果，不能直接复用阈值筛选的跳过规则。

**批量操作**　按球心差向量并行求径向偏差与法向权重。

**相关计算**　[`getAngle3D(Vector4f)`](../../common/analysis/angles.md#getangle3dvector4f)。

**验收**　距离表不提前剔除，保留超过阈值的早退和最终严格比较。

## `SampleConsensusModelTorus::projectPointToTorus`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp#L412) · 推荐优化

环面求距、选择、计数和投影反复使用相同参数与归一化公式，可按逐点投影向量独立验收。

计算位置见[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp#L412)。

调用位置见[`SampleConsensusModelTorus::getDistancesToModel`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp#L274)、[`SampleConsensusModelTorus::selectWithinDistance`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp#L301)、[`SampleConsensusModelTorus::countWithinDistance`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp#L336)、[`SampleConsensusModelTorus::projectPoints`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp#L471)。

**批量操作**　同时求多点沿法向的圆环投影及两次归一化。

**验收**　点积接近 dummy_precision 的回退、圆心重合、各入口投影点与残差。

## 本页定义

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp`

- [`template <typename PointT, typename PointNT> void pcl::SampleConsensusModelCone<PointT, PointNT>::getDistancesToModel ( const Eigen::VectorXf &model_coefficients, std::vector<double> &distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp#L149)，代表函数。
- [`template <typename PointT, typename PointNT> void pcl::SampleConsensusModelCone<PointT, PointNT>::selectWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold, Indices &inliers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp#L205)，代表函数。
- [`template <typename PointT, typename PointNT> std::size_t pcl::SampleConsensusModelCone<PointT, PointNT>::countWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp#L273)，代表函数。

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp`

- [`template <typename PointT, typename PointNT> void pcl::SampleConsensusModelCylinder<PointT, PointNT>::getDistancesToModel ( const Eigen::VectorXf &model_coefficients, std::vector<double> &distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp#L143)，代表函数。
- [`template <typename PointT, typename PointNT> void pcl::SampleConsensusModelCylinder<PointT, PointNT>::selectWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold, Indices &inliers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp#L182)，代表函数。
- [`template <typename PointT, typename PointNT> std::size_t pcl::SampleConsensusModelCylinder<PointT, PointNT>::countWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp#L230)，代表函数。

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_plane.hpp`

- [`template <typename PointT, typename PointNT> void pcl::SampleConsensusModelNormalPlane<PointT, PointNT>::selectWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold, Indices &inliers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_plane.hpp#L48)，代表函数。
- [`template <typename PointT, typename PointNT> std::size_t pcl::SampleConsensusModelNormalPlane<PointT, PointNT>::countWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_plane.hpp#L104)，代表函数。
- [`template <typename PointT, typename PointNT> std::size_t pcl::SampleConsensusModelNormalPlane<PointT, PointNT>::countWithinDistanceStandard ( const Eigen::VectorXf &model_coefficients, const double threshold, std::size_t i) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_plane.hpp#L128)，普通计数及 x86 尾部。
- [`template <typename PointT, typename PointNT> std::size_t pcl::SampleConsensusModelNormalPlane<PointT, PointNT>::countWithinDistanceSSE ( const Eigen::VectorXf &model_coefficients, const double threshold, std::size_t i) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_plane.hpp#L166)，x86 分组计数参照。
- [`template <typename PointT, typename PointNT> std::size_t pcl::SampleConsensusModelNormalPlane<PointT, PointNT>::countWithinDistanceAVX ( const Eigen::VectorXf &model_coefficients, const double threshold, std::size_t i) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_plane.hpp#L219)，x86 分组计数参照。
- [`template <typename PointT, typename PointNT> void pcl::SampleConsensusModelNormalPlane<PointT, PointNT>::getDistancesToModel ( const Eigen::VectorXf &model_coefficients, std::vector<double> &distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_plane.hpp#L291)，代表函数。

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_sphere.hpp`

- [`template <typename PointT, typename PointNT> void pcl::SampleConsensusModelNormalSphere<PointT, PointNT>::selectWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold, Indices &inliers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_sphere.hpp#L48)，代表函数。
- [`template <typename PointT, typename PointNT> std::size_t pcl::SampleConsensusModelNormalSphere<PointT, PointNT>::countWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_sphere.hpp#L109)，代表函数。
- [`template <typename PointT, typename PointNT> void pcl::SampleConsensusModelNormalSphere<PointT, PointNT>::getDistancesToModel ( const Eigen::VectorXf &model_coefficients, std::vector<double> &distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_sphere.hpp#L160)，代表函数。

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp`

- [`template <typename PointT, typename PointNT> void pcl::SampleConsensusModelTorus<PointT, PointNT>::projectPointToTorus( const Eigen::Vector3f& p_in, const Eigen::Vector3f& p_n, const Eigen::VectorXf& model_coefficients, Eigen::Vector3f& pt_out) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp#L412)，代表函数。
