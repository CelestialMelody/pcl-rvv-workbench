# 圆与球的径向残差

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

按索引聚集坐标，广播半径和中心，分别处理径向差与平方距离带。

构造内外边界、中心、零半径、负方向和半径小于阈值的点。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `SampleConsensusModelCircle2D::getDistancesToModel`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp#L141) · 推荐优化

点与共同中心作差，距离数组可连续写回。

源码中的遍历范围为 `i < indices_->size()`。

该入口按样本顺序写满距离向量，需要给每一个位置保留结果，不能直接复用阈值筛选的跳过规则。

**批量操作**　批量开方并形成绝对径向差。

**验收**　保留二维或三维的分量数和开方后减半径的次序。

## `SampleConsensusModelCircle2D::selectWithinDistance`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp#L166) · 推荐优化

上下界每次只算一次，大部分比较无需开方。

源码中的遍历范围为 `i < indices_->size()`。

按每块掩码的命中数推进写指针，对下标和 error_sqr_dists_ 同步压缩，单查两者在零命中和验模失败后的状态。

**批量操作**　掩码判断平方距离是否在闭合环带内。

**验收**　内半径按原式截零，两个等号都保留，选择时仅对命中项开方记录绝对径向差。

## `SampleConsensusModelCircle2D::countWithinDistance`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp#L204) · 推荐优化

上下界每次只算一次，大部分比较无需开方。

源码中的主要遍历范围为 `i < indices_->size()`、`(i + 4) <= indices_->size()`。

入口先校验，AVX 与 AVX2 同时启用时选 AVX，否则满足 SSE、SSE2 和 SSE4.1 时选 SSE，RV64 落到 [Standard](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp#L222)，它也从指定位置接管 x86 尾部。

[RANSAC](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/ransac.hpp#L56)每个有效假设先调用计数，确定模型之后才收集下标，计数路径不分配命中数组。

只累加每批命中位数，最后与逐点计数比较，不引入选择入口的写回成本。

**批量操作**　掩码判断平方距离是否在闭合环带内。

**验收**　内半径按原式截零，两个等号都保留，选择时仅对命中项开方记录绝对径向差。

## `SampleConsensusModelCircle3D::getDistancesToModel`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp#L138) · 推荐优化

圆心、轴向和半径固定，每个归一化独立。

源码中的遍历范围为 `i < indices_->size()`。

该入口按样本顺序写满距离向量，需要给每一个位置保留结果，不能直接复用阈值筛选的跳过规则。

**批量操作**　跨点投影到圆平面再求最近圆周点。

**验收**　检查轴上零向量，计数及选择严格比较平方量，距离输出取范数。

## `SampleConsensusModelCircle3D::selectWithinDistance`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp#L185) · 推荐优化

圆心、轴向和半径固定，每个归一化独立。

源码中的遍历范围为 `i < indices_->size()`。

按每块掩码的命中数推进写指针，对下标和 error_sqr_dists_ 同步压缩，单查两者在零命中和验模失败后的状态。

**批量操作**　跨点投影到圆平面再求最近圆周点。

**验收**　检查轴上零向量，计数及选择严格比较平方量，距离输出取范数。

## `SampleConsensusModelCircle3D::countWithinDistance`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp#L237) · 推荐优化

圆心、轴向和半径固定，每个归一化独立。

源码中的遍历范围为 `i < indices_->size()`。

只累加每批命中位数，最后与逐点计数比较，不引入选择入口的写回成本。

**批量操作**　跨点投影到圆平面再求最近圆周点。

**验收**　检查轴上零向量，计数及选择严格比较平方量，距离输出取范数。

## `SampleConsensusModelSphere::getDistancesToModel`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp#L158) · 推荐优化

点与共同中心作差，距离数组可连续写回。

源码中的遍历范围为 `i < indices_->size()`。

该入口按样本顺序写满距离向量，需要给每一个位置保留结果，不能直接复用阈值筛选的跳过规则。

**批量操作**　批量开方并形成绝对径向差。

**验收**　保留二维或三维的分量数和开方后减半径的次序。

## `SampleConsensusModelSphere::selectWithinDistance`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp#L181) · 推荐优化

上下界每次只算一次，大部分比较无需开方。

源码中的遍历范围为 `i < indices_->size()`。

按每块掩码的命中数推进写指针，对下标和 error_sqr_dists_ 同步压缩，单查两者在零命中和验模失败后的状态。

**批量操作**　掩码判断平方距离是否在闭合环带内。

**验收**　内半径按原式截零，两个等号都保留，选择时仅对命中项开方记录绝对径向差。

## `SampleConsensusModelSphere::countWithinDistance`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp#L217) · 推荐优化

普通计数已避免开方，批量计算三维差和平方和后只需两次闭界比较及命中位计数。

源码中的主要遍历范围为 `i < indices_->size()`、`(i + 4) <= indices_->size()`。

入口先校验，AVX 与 AVX2 同时启用时选 AVX，否则满足 SSE、SSE2 和 SSE4.1 时选 SSE，RV64 落到 [Standard](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp#L235)，它也从指定位置接管 x86 尾部。

[RANSAC](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/ransac.hpp#L56)每个有效假设先调用计数，确定模型之后才收集下标，计数路径不分配命中数组。

只累加每批命中位数，最后与逐点计数比较，不引入选择入口的写回成本。

**批量操作**　掩码判断平方距离是否在闭合环带内。

半径不超过阈值时内界为零。

内外界的计算含 double 阈值，再存 float，检查零半径、零阈值、左右等号、相邻浮点值与重复下标。

**验收**　内半径按原式截零，两个等号都保留，选择时仅对命中项开方记录绝对径向差。

## 本页定义

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp`

- [`template <typename PointT> inline __m256 pcl::SampleConsensusModelCircle2D<PointT>::sqr_dist8 (const std::size_t i, const __m256 a_vec, const __m256 b_vec) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp#L120)，x86 分组距离助手。
- [`template <typename PointT> inline __m128 pcl::SampleConsensusModelCircle2D<PointT>::sqr_dist4 (const std::size_t i, const __m128 a_vec, const __m128 b_vec) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp#L130)，x86 分组距离助手。
- [`template <typename PointT> void pcl::SampleConsensusModelCircle2D<PointT>::getDistancesToModel (const Eigen::VectorXf &model_coefficients, std::vector<double> &distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp#L141)，代表函数。
- [`template <typename PointT> void pcl::SampleConsensusModelCircle2D<PointT>::selectWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold, Indices &inliers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp#L166)，代表函数。
- [`template <typename PointT> std::size_t pcl::SampleConsensusModelCircle2D<PointT>::countWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp#L204)，代表函数。
- [`template <typename PointT> std::size_t pcl::SampleConsensusModelCircle2D<PointT>::countWithinDistanceStandard ( const Eigen::VectorXf &model_coefficients, const double threshold, std::size_t i) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp#L222)，普通计数及 x86 尾部。
- [`template <typename PointT> std::size_t pcl::SampleConsensusModelCircle2D<PointT>::countWithinDistanceSSE ( const Eigen::VectorXf &model_coefficients, const double threshold, std::size_t i) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp#L246)，x86 分组计数参照。
- [`template <typename PointT> std::size_t pcl::SampleConsensusModelCircle2D<PointT>::countWithinDistanceAVX ( const Eigen::VectorXf &model_coefficients, const double threshold, std::size_t i) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp#L281)，x86 分组计数参照。

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp`

- [`template <typename PointT> void pcl::SampleConsensusModelCircle3D<PointT>::getDistancesToModel (const Eigen::VectorXf &model_coefficients, std::vector<double> &distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp#L138)，代表函数。
- [`template <typename PointT> void pcl::SampleConsensusModelCircle3D<PointT>::selectWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold, Indices &inliers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp#L185)，代表函数。
- [`template <typename PointT> std::size_t pcl::SampleConsensusModelCircle3D<PointT>::countWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp#L237)，代表函数。

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp`

- [`template <typename PointT> inline __m256 pcl::SampleConsensusModelSphere<PointT>::sqr_dist8 (const std::size_t i, const __m256 a_vec, const __m256 b_vec, const __m256 c_vec) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp#L135)，x86 分组距离助手。
- [`template <typename PointT> inline __m128 pcl::SampleConsensusModelSphere<PointT>::sqr_dist4 (const std::size_t i, const __m128 a_vec, const __m128 b_vec, const __m128 c_vec) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp#L146)，x86 分组距离助手。
- [`template <typename PointT> void pcl::SampleConsensusModelSphere<PointT>::getDistancesToModel ( const Eigen::VectorXf &model_coefficients, std::vector<double> &distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp#L158)，代表函数。
- [`template <typename PointT> void pcl::SampleConsensusModelSphere<PointT>::selectWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold, Indices &inliers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp#L181)，代表函数。
- [`template <typename PointT> std::size_t pcl::SampleConsensusModelSphere<PointT>::countWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp#L217)，代表函数。
- [`template <typename PointT> std::size_t pcl::SampleConsensusModelSphere<PointT>::countWithinDistanceStandard ( const Eigen::VectorXf &model_coefficients, const double threshold, std::size_t i) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp#L235)，普通计数及 x86 尾部。
- [`template <typename PointT> std::size_t pcl::SampleConsensusModelSphere<PointT>::countWithinDistanceSSE ( const Eigen::VectorXf &model_coefficients, const double threshold, std::size_t i) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp#L257)，x86 分组计数参照。
- [`template <typename PointT> std::size_t pcl::SampleConsensusModelSphere<PointT>::countWithinDistanceAVX ( const Eigen::VectorXf &model_coefficients, const double threshold, std::size_t i) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp#L293)，x86 分组计数参照。
