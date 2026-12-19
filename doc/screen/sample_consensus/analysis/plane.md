# 平面与直线残差

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

模型参数在一次虚函数调用中固定，按 indices 的顺序取点，轴向约束入口先校验模型。

覆盖退化模型、乱序重复点、低于、等于和高于阈值及空集合。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `SampleConsensusModelLine::getDistancesToModel`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp#L106) · 推荐优化

方向固定，三分量乘减及平方和可跨点完成。

源码中的遍历范围为 `i < indices_->size()`。

该入口按样本顺序写满距离向量，需要给每一个位置保留结果，不能直接复用阈值筛选的跳过规则。

**批量操作**　同批计算相对直线上一点的叉积模方。

**验收**　计数与选择按平方阈值严格比较，选择写平方误差，距离表才开方。

## `SampleConsensusModelLine::selectWithinDistance`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp#L134) · 推荐优化

方向固定，三分量乘减及平方和可跨点完成。

源码中的遍历范围为 `i < indices_->size()`。

按每块掩码的命中数推进写指针，对下标和 error_sqr_dists_ 同步压缩，单查两者在零命中和验模失败后的状态。

**批量操作**　同批计算相对直线上一点的叉积模方。

**验收**　计数与选择按平方阈值严格比较，选择写平方误差，距离表才开方。

## `SampleConsensusModelLine::countWithinDistance`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp#L171) · 推荐优化

方向固定，三分量乘减及平方和可跨点完成。

源码中的遍历范围为 `i < indices_->size()`。

只累加每批命中位数，最后与逐点计数比较，不引入选择入口的写回成本。

**批量操作**　同批计算相对直线上一点的叉积模方。

**验收**　计数与选择按平方阈值严格比较，选择写平方误差，距离表才开方。

## `SampleConsensusModelPlane::getDistancesToModel`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp#L121) · 推荐优化

每个点只需三个坐标，常数项在整批复用。

源码中的遍历范围为 `i < indices_->size()`。

该入口按样本顺序写满距离向量，需要给每一个位置保留结果，不能直接复用阈值筛选的跳过规则。

**批量操作**　广播平面系数并行求齐次点积绝对值。

**验收**　第四分量用一，阈值为严格小于，筛选保存绝对距离而非平方。

## `SampleConsensusModelPlane::selectWithinDistance`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp#L152) · 推荐优化

每个点只需三个坐标，常数项在整批复用。

源码中的遍历范围为 `i < indices_->size()`。

按每块掩码的命中数推进写指针，对下标和 error_sqr_dists_ 同步压缩，单查两者在零命中和验模失败后的状态。

**批量操作**　广播平面系数并行求齐次点积绝对值。

**验收**　第四分量用一，阈值为严格小于，筛选保存绝对距离而非平方。

## `SampleConsensusModelPlane::countWithinDistance`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp#L190) · 推荐优化

每个点只需三个坐标，常数项在整批复用。

源码中的主要遍历范围为 `i < indices_->size()`、`(i + 4) <= indices_->size()`。

入口先校验，AVX 与 AVX2 同时启用时选 AVX，否则满足 SSE、SSE2 和 SSE4.1 时选 SSE，RV64 落到 [Standard](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp#L210)，它也从指定位置接管 x86 尾部。

[RANSAC](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/ransac.hpp#L56)每个有效假设先调用计数，确定模型之后才收集下标，计数路径不分配命中数组。

[平面对照](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/test/sample_consensus/test_sample_consensus_plane_models.cpp#L414)每轮生成 1000 点，随机选取下标，直接调用各实现断言计数相等，实际参与数取决于下标表。

只对严格通过的位计数，点积按普通路径的计算类型与阈值比较，阈值处测试一个可精确表示的平面及其相邻浮点数。

只累加每批命中位数，最后与逐点计数比较，不引入选择入口的写回成本。

**批量操作**　广播平面系数并行求齐次点积绝对值。

普通路径按 indices_ 取 XYZ，末分量填一，模型系数点积的绝对值与 double 阈值严格比较。

先查系数乘加次序、抵消、阈值窄化及末批，不额外写命中表。

**验收**　第四分量用一，阈值为严格小于，筛选保存绝对距离而非平方。

## `SampleConsensusModelStick::getDistancesToModel`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp#L106) · 推荐优化

同一轴距可供不同区间判断。

源码中的遍历范围为 `i < indices_->size()`。

该入口按样本顺序写满距离向量，需要给每一个位置保留结果，不能直接复用阈值筛选的跳过规则。

**批量操作**　成批计算棒模型轴距并区分距离带。

**验收**　距离表检查加倍惩罚，选择保留平方距离，计数核对四倍平方阈值及内外数相减截零。

## `SampleConsensusModelStick::selectWithinDistance`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp#L146) · 推荐优化

同一轴距可供不同区间判断。

源码中的遍历范围为 `i < indices_->size()`。

按每块掩码的命中数推进写指针，对下标和 error_sqr_dists_ 同步压缩，单查两者在零命中和验模失败后的状态。

**批量操作**　成批计算棒模型轴距并区分距离带。

**验收**　距离表检查加倍惩罚，选择保留平方距离，计数核对四倍平方阈值及内外数相减截零。

## `SampleConsensusModelStick::countWithinDistance`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp#L196) · 推荐优化

同一轴距可供不同区间判断。

源码中的遍历范围为 `i < indices_->size()`。

**批量操作**　成批计算棒模型轴距并区分距离带。

**验收**　距离表检查加倍惩罚，选择保留平方距离，计数核对四倍平方阈值及内外数相减截零。

## 本页定义

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp`

- [`template <typename PointT> void pcl::SampleConsensusModelLine<PointT>::getDistancesToModel ( const Eigen::VectorXf &model_coefficients, std::vector<double> &distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp#L106)，代表函数。
- [`template <typename PointT> void pcl::SampleConsensusModelLine<PointT>::selectWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold, Indices &inliers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp#L134)，代表函数。
- [`template <typename PointT> std::size_t pcl::SampleConsensusModelLine<PointT>::countWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp#L171)，代表函数。

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_parallel_line.hpp`

- [`template <typename PointT> void pcl::SampleConsensusModelParallelLine<PointT>::selectWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold, Indices &inliers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_parallel_line.hpp#L48)，约束检查后转交基础模型。
- [`template <typename PointT> std::size_t pcl::SampleConsensusModelParallelLine<PointT>::countWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_parallel_line.hpp#L63)，约束检查后转交基础模型。
- [`template <typename PointT> void pcl::SampleConsensusModelParallelLine<PointT>::getDistancesToModel ( const Eigen::VectorXf &model_coefficients, std::vector<double> &distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_parallel_line.hpp#L77)，约束检查后转交基础模型。

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_parallel_plane.hpp`

- [`template <typename PointT> void pcl::SampleConsensusModelParallelPlane<PointT>::selectWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold, Indices &inliers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_parallel_plane.hpp#L47)，约束检查后转交基础模型。
- [`template <typename PointT> std::size_t pcl::SampleConsensusModelParallelPlane<PointT>::countWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_parallel_plane.hpp#L62)，约束检查后转交基础模型。
- [`template <typename PointT> void pcl::SampleConsensusModelParallelPlane<PointT>::getDistancesToModel ( const Eigen::VectorXf &model_coefficients, std::vector<double> &distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_parallel_plane.hpp#L76)，约束检查后转交基础模型。

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_perpendicular_plane.hpp`

- [`template <typename PointT> void pcl::SampleConsensusModelPerpendicularPlane<PointT>::selectWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold, Indices &inliers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_perpendicular_plane.hpp#L48)，约束检查后转交基础模型。
- [`template <typename PointT> std::size_t pcl::SampleConsensusModelPerpendicularPlane<PointT>::countWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_perpendicular_plane.hpp#L63)，约束检查后转交基础模型。
- [`template <typename PointT> void pcl::SampleConsensusModelPerpendicularPlane<PointT>::getDistancesToModel ( const Eigen::VectorXf &model_coefficients, std::vector<double> &distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_perpendicular_plane.hpp#L77)，约束检查后转交基础模型。

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp`

- [`template <typename PointT> void pcl::SampleConsensusModelPlane<PointT>::getDistancesToModel ( const Eigen::VectorXf &model_coefficients, std::vector<double> &distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp#L121)，代表函数。
- [`template <typename PointT> void pcl::SampleConsensusModelPlane<PointT>::selectWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold, Indices &inliers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp#L152)，代表函数。
- [`template <typename PointT> std::size_t pcl::SampleConsensusModelPlane<PointT>::countWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp#L190)，代表函数。
- [`template <typename PointT> std::size_t pcl::SampleConsensusModelPlane<PointT>::countWithinDistanceStandard ( const Eigen::VectorXf &model_coefficients, const double threshold, std::size_t i) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp#L210)，普通计数及 x86 尾部。
- [`template <typename PointT> std::size_t pcl::SampleConsensusModelPlane<PointT>::countWithinDistanceSSE ( const Eigen::VectorXf &model_coefficients, const double threshold, std::size_t i) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp#L234)，x86 分组计数参照。
- [`template <typename PointT> std::size_t pcl::SampleConsensusModelPlane<PointT>::countWithinDistanceAVX ( const Eigen::VectorXf &model_coefficients, const double threshold, std::size_t i) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp#L269)，x86 分组计数参照。

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp`

- [`template <typename PointT> void pcl::SampleConsensusModelStick<PointT>::getDistancesToModel ( const Eigen::VectorXf &model_coefficients, std::vector<double> &distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp#L106)，代表函数。
- [`template <typename PointT> void pcl::SampleConsensusModelStick<PointT>::selectWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold, Indices &inliers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp#L146)，代表函数。
- [`template <typename PointT> std::size_t pcl::SampleConsensusModelStick<PointT>::countWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp#L196)，代表函数。

`sample_consensus/include/pcl/sample_consensus/sac_model_plane.h`

- [`inline __m256 pcl::SampleConsensusModelPlane::dist8 (const std::size_t i, const __m256 &a_vec, const __m256 &b_vec, const __m256 &c_vec, const __m256 &d_vec, const __m256 &abs_help) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_plane.h#L299)，x86 分组距离助手。
- [`inline __m128 pcl::SampleConsensusModelPlane::dist4 (const std::size_t i, const __m128 &a_vec, const __m128 &b_vec, const __m128 &c_vec, const __m128 &d_vec, const __m128 &abs_help) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_plane.h#L312)，x86 分组距离助手。
