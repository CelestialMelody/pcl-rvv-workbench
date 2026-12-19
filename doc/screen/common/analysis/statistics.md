# 点云质心与协方差

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

整云沿点步长读，索引重载按原序聚集，稠密标志与实际有限性检查遵循各自分支。

用空云、全无效、重复索引、大偏置小方差和 float、double 输入对照返回计数、未写输出及各矩阵元素。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `compute3DCentroid(ConstCloudIterator)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L56) · 暂缓优化

引用传入的迭代器有可观察的当前位置，能否廉价取得连续块待查。

源码中的遍历范围为 `cloud_iterator.isValid()`。

**批量操作**　分块累积迭代器提供的 XYZ。

**复筛**　核对 ConstCloudIterator 的实现与外部调用能否提供连续剩余段且精确推进游标。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `compute3DCentroid(cloud)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L88) · 推荐优化

三个有序和共用一次坐标读取和有限掩码。

源码中的遍历范围为 `cloud`。

[质心用例](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/test/common/test_centroid.cpp#L53)核对零有效点、8 个有效点和 4 个索引点的返回计数，另需验证更长的尾段。

稠密路径直接使用输入项数，另一条路径只对通过 isFinite 的点累加，计数为零时不得套用非空路径的赋值。

**批量操作**　并行累加三个坐标及有效点数。

**验收**　保持零计数行为，非空结果第四分量为一。

## `compute3DCentroid(cloud, indices)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L136) · 推荐优化

三个有序和共用一次坐标读取和有限掩码。

源码中的遍历范围为 `indices`。

[质心用例](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/test/common/test_centroid.cpp#L53)核对零有效点、8 个有效点和 4 个索引点的返回计数，另需验证更长的尾段。

稠密路径直接使用输入项数，另一条路径只对通过 isFinite 的点累加，计数为零时不得套用非空路径的赋值。

**批量操作**　并行累加三个坐标及有效点数。

**验收**　保持零计数行为，非空结果第四分量为一。

## `computeCovarianceMatrix(cloud, centroid)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L191) · 推荐优化

同一组偏差可供上三角各项复用。

源码中的遍历范围为 `cloud`。

**批量操作**　以给定质心为基准成批形成六个二阶积。

**验收**　按有效数返回，检查矩阵对称复制，归一化由调用者另做。

## `computeCovarianceMatrix(cloud, indices, centroid)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L280) · 推荐优化

同一组偏差可供上三角各项复用。

源码中的遍历范围为 `indices`。

**批量操作**　以给定质心为基准成批形成六个二阶积。

**验收**　按有效数返回，检查矩阵对称复制，归一化由调用者另做。

## `computeCovarianceMatrix(cloud)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L391) · 推荐优化

一批坐标可共用乘法输入，无需生成去中心点云。

源码中的遍历范围为 `cloud`。

**批量操作**　同步归约六个原点二阶矩。

**验收**　区分原点矩与给定质心重载，按原有效数缩放。

## `computeCovarianceMatrix(cloud, indices)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L445) · 推荐优化

一批坐标可共用乘法输入，无需生成去中心点云。

源码中的遍历范围为 `indices`。

**批量操作**　同步归约六个原点二阶矩。

**验收**　区分原点矩与给定质心重载，按原有效数缩放。

## `computeMeanAndCovarianceMatrix(cloud)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L508) · 推荐优化

九个分量共用点读取，主扫描内有足够独立乘加。

源码中的遍历范围为 `cloud`。

第一遍只找首个有限点 K，保持提前退出，主循环减 K 后累加六个二阶项和三个一次项，最后再恢复质心。

**批量操作**　同批累计平移后的一阶和二阶矩。

**验收**　先按源码确定平移基准，保留末端均值还原和消差顺序。

## `computeMeanAndCovarianceMatrix(cloud, indices)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L580) · 推荐优化

九个分量共用点读取，主扫描内有足够独立乘加。

源码中的遍历范围为 `indices`。

第一遍只找首个有限点 K，保持提前退出，主循环减 K 后累加六个二阶项和三个一次项，最后再恢复质心。

**批量操作**　同批累计平移后的一阶和二阶矩。

**验收**　先按源码确定平移基准，保留末端均值还原和消差顺序。

## `computeCentroidAndOBB(cloud)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L662) · 推荐优化

特征分解后轴固定，第二次扫描可批量求坐标及极值。

源码中的主要遍历范围为 `i<cloud.size()`、`i < cloud.size()`。

**批量操作**　将点投影到三个主轴并归约局部边界。

**相关计算**　[`computeMeanAndCovarianceMatrix(cloud)`](statistics.md#computemeanandcovariancematrixcloud)。

**验收**　复用矩统计，Eigen 小矩阵分解照旧，检查退化轴、中心、方向和尺寸。

## `computeCentroidAndOBB(cloud, indices)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L795) · 推荐优化

特征分解后轴固定，第二次扫描可批量求坐标及极值。

源码中的遍历范围为 `i<indices.size()`。

**批量操作**　将点投影到三个主轴并归约局部边界。

**相关计算**　[`computeMeanAndCovarianceMatrix(cloud, indices)`](statistics.md#computemeanandcovariancematrixcloud-indices)。

**验收**　复用矩统计，Eigen 小矩阵分解照旧，检查退化轴、中心、方向和尺寸。

## `computeNDCentroid(cloud)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L1110) · 推荐优化

静态字段表可识别常用坐标或颜色组合，跨点复用取址和累加，未知点型沿用原累加器。

源码中的遍历范围为 `cloud`。

**批量操作**　跨点累计已知字段列表的各维值。

**验收**　检查字段顺序与原分母，不额外过滤非有限值。

## `computeNDCentroid(cloud, indices)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L1132) · 推荐优化

静态字段表可识别常用坐标或颜色组合，跨点复用取址和累加，未知点型沿用原累加器。

源码中的遍历范围为 `indices`。

**批量操作**　跨点累计已知字段列表的各维值。

**验收**　检查字段顺序与原分母，不额外过滤非有限值。

## `computeCentroid(const PointCloud<PointInT>& cloud, PointOutT& centroid)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L1186) · 推荐优化

静态字段表可识别常用坐标或颜色组合，跨点复用取址和累加，未知点型沿用原累加器。

源码中的遍历范围为 `cloud`。

**批量操作**　成批累加兼容的坐标和颜色分量。

**验收**　先覆盖坐标型，标签计票等非独立更新回退，核对兼容字段与计数。

## `computeCentroid(const PointCloud<PointInT>& cloud, const Indices& indices, PointOutT& centroid)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L1205) · 推荐优化

静态字段表可识别常用坐标或颜色组合，跨点复用取址和累加，未知点型沿用原累加器。

源码中的遍历范围为 `indices`。

**批量操作**　成批累加兼容的坐标和颜色分量。

**验收**　先覆盖坐标型，标签计票等非独立更新回退，核对兼容字段与计数。

## 本页定义

`common/include/pcl/common/centroid.h`

- [`template <typename PointT> inline unsigned int pcl::compute3DCentroid (ConstCloudIterator<PointT> &cloud_iterator, Eigen::Vector4f &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L69)，参数适配或转发入口。
- [`template <typename PointT> inline unsigned int pcl::compute3DCentroid (ConstCloudIterator<PointT> &cloud_iterator, Eigen::Vector4d &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L76)，参数适配或转发入口。
- [`template <typename PointT> inline unsigned int pcl::compute3DCentroid (const pcl::PointCloud<PointT> &cloud, Eigen::Vector4f &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L95)，参数适配或转发入口。
- [`template <typename PointT> inline unsigned int pcl::compute3DCentroid (const pcl::PointCloud<PointT> &cloud, Eigen::Vector4d &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L102)，参数适配或转发入口。
- [`template <typename PointT> inline unsigned int pcl::compute3DCentroid (const pcl::PointCloud<PointT> &cloud, const Indices &indices, Eigen::Vector4f &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L124)，参数适配或转发入口。
- [`template <typename PointT> inline unsigned int pcl::compute3DCentroid (const pcl::PointCloud<PointT> &cloud, const Indices &indices, Eigen::Vector4d &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L132)，参数适配或转发入口。
- [`template <typename PointT> inline unsigned int pcl::compute3DCentroid (const pcl::PointCloud<PointT> &cloud, const pcl::PointIndices &indices, Eigen::Vector4f &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L155)，参数适配或转发入口。
- [`template <typename PointT> inline unsigned int pcl::compute3DCentroid (const pcl::PointCloud<PointT> &cloud, const pcl::PointIndices &indices, Eigen::Vector4d &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L163)，参数适配或转发入口。
- [`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const Eigen::Vector4f &centroid, Eigen::Matrix3f &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L189)，参数适配或转发入口。
- [`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const Eigen::Vector4d &centroid, Eigen::Matrix3d &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L197)，参数适配或转发入口。
- [`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrixNormalized (const pcl::PointCloud<PointT> &cloud, const Eigen::Vector4f &centroid, Eigen::Matrix3f &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L223)，复用协方差并归一化。
- [`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrixNormalized (const pcl::PointCloud<PointT> &cloud, const Eigen::Vector4d &centroid, Eigen::Matrix3d &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L231)，复用协方差并归一化。
- [`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const Indices &indices, const Eigen::Vector4f &centroid, Eigen::Matrix3f &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L258)，参数适配或转发入口。
- [`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const Indices &indices, const Eigen::Vector4d &centroid, Eigen::Matrix3d &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L267)，参数适配或转发入口。
- [`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const pcl::PointIndices &indices, const Eigen::Vector4f &centroid, Eigen::Matrix3f &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L295)，参数适配或转发入口。
- [`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const pcl::PointIndices &indices, const Eigen::Vector4d &centroid, Eigen::Matrix3d &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L304)，参数适配或转发入口。
- [`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrixNormalized (const pcl::PointCloud<PointT> &cloud, const Indices &indices, const Eigen::Vector4f &centroid, Eigen::Matrix3f &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L334)，复用协方差并归一化。
- [`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrixNormalized (const pcl::PointCloud<PointT> &cloud, const Indices &indices, const Eigen::Vector4d &centroid, Eigen::Matrix3d &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L343)，复用协方差并归一化。
- [`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrixNormalized (const pcl::PointCloud<PointT> &cloud, const pcl::PointIndices &indices, const Eigen::Vector4f &centroid, Eigen::Matrix3f &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L372)，复用协方差并归一化。
- [`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrixNormalized (const pcl::PointCloud<PointT> &cloud, const pcl::PointIndices &indices, const Eigen::Vector4d &centroid, Eigen::Matrix3d &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L381)，复用协方差并归一化。
- [`template <typename PointT> inline unsigned int pcl::computeMeanAndCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, Eigen::Matrix3f &covariance_matrix, Eigen::Vector4f &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L407)，参数适配或转发入口。
- [`template <typename PointT> inline unsigned int pcl::computeMeanAndCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, Eigen::Matrix3d &covariance_matrix, Eigen::Vector4d &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L415)，参数适配或转发入口。
- [`template <typename PointT> inline unsigned int pcl::computeMeanAndCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const Indices &indices, Eigen::Matrix3f &covariance_matrix, Eigen::Vector4f &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L442)，参数适配或转发入口。
- [`template <typename PointT> inline unsigned int pcl::computeMeanAndCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const Indices &indices, Eigen::Matrix3d &covariance_matrix, Eigen::Vector4d &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L451)，参数适配或转发入口。
- [`template <typename PointT> inline unsigned int pcl::computeMeanAndCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const pcl::PointIndices &indices, Eigen::Matrix3f &covariance_matrix, Eigen::Vector4f &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L479)，参数适配或转发入口。
- [`template <typename PointT> inline unsigned int pcl::computeMeanAndCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const pcl::PointIndices &indices, Eigen::Matrix3d &covariance_matrix, Eigen::Vector4d &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L488)，参数适配或转发入口。
- [`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, Eigen::Matrix3f &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L512)，参数适配或转发入口。
- [`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, Eigen::Matrix3d &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L519)，参数适配或转发入口。
- [`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const Indices &indices, Eigen::Matrix3f &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L543)，参数适配或转发入口。
- [`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const Indices &indices, Eigen::Matrix3d &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L551)，参数适配或转发入口。
- [`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const pcl::PointIndices &indices, Eigen::Matrix3f &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L576)，参数适配或转发入口。
- [`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const pcl::PointIndices &indices, Eigen::Matrix3d &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L584)，参数适配或转发入口。

`common/include/pcl/common/impl/centroid.hpp`

- [`template <typename PointT, typename Scalar> inline unsigned int pcl::compute3DCentroid (ConstCloudIterator<PointT> &cloud_iterator, Eigen::Matrix<Scalar, 4, 1> &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L56)，代表函数。
- [`template <typename PointT, typename Scalar> inline unsigned int pcl::compute3DCentroid (const pcl::PointCloud<PointT> &cloud, Eigen::Matrix<Scalar, 4, 1> &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L88)，代表函数。
- [`template <typename PointT, typename Scalar> inline unsigned int pcl::compute3DCentroid (const pcl::PointCloud<PointT> &cloud, const Indices &indices, Eigen::Matrix<Scalar, 4, 1> &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L136)，代表函数。
- [`template <typename PointT, typename Scalar> inline unsigned int pcl::compute3DCentroid (const pcl::PointCloud<PointT> &cloud, const pcl::PointIndices &indices, Eigen::Matrix<Scalar, 4, 1> &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L182)，参数适配或转发，共用同一结果。
- [`template <typename PointT, typename Scalar> inline unsigned pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const Eigen::Matrix<Scalar, 4, 1> &centroid, Eigen::Matrix<Scalar, 3, 3> &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L191)，代表函数。
- [`template <typename PointT, typename Scalar> inline unsigned int pcl::computeCovarianceMatrixNormalized (const pcl::PointCloud<PointT> &cloud, const Eigen::Matrix<Scalar, 4, 1> &centroid, Eigen::Matrix<Scalar, 3, 3> &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L268)，复用协方差并归一化。
- [`template <typename PointT, typename Scalar> inline unsigned int pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const Indices &indices, const Eigen::Matrix<Scalar, 4, 1> &centroid, Eigen::Matrix<Scalar, 3, 3> &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L280)，代表函数。
- [`template <typename PointT, typename Scalar> inline unsigned int pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const pcl::PointIndices &indices, const Eigen::Matrix<Scalar, 4, 1> &centroid, Eigen::Matrix<Scalar, 3, 3> &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L357)，参数适配或转发，共用同一结果。
- [`template <typename PointT, typename Scalar> inline unsigned int pcl::computeCovarianceMatrixNormalized (const pcl::PointCloud<PointT> &cloud, const Indices &indices, const Eigen::Matrix<Scalar, 4, 1> &centroid, Eigen::Matrix<Scalar, 3, 3> &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L367)，复用协方差并归一化。
- [`template <typename PointT, typename Scalar> inline unsigned int pcl::computeCovarianceMatrixNormalized (const pcl::PointCloud<PointT> &cloud, const pcl::PointIndices &indices, const Eigen::Matrix<Scalar, 4, 1> &centroid, Eigen::Matrix<Scalar, 3, 3> &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L381)，复用协方差并归一化。
- [`template <typename PointT, typename Scalar> inline unsigned int pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, Eigen::Matrix<Scalar, 3, 3> &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L391)，代表函数。
- [`template <typename PointT, typename Scalar> inline unsigned int pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const Indices &indices, Eigen::Matrix<Scalar, 3, 3> &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L445)，代表函数。
- [`template <typename PointT, typename Scalar> inline unsigned int pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const pcl::PointIndices &indices, Eigen::Matrix<Scalar, 3, 3> &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L499)，参数适配或转发，共用同一结果。
- [`template <typename PointT, typename Scalar> inline unsigned int pcl::computeMeanAndCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, Eigen::Matrix<Scalar, 3, 3> &covariance_matrix, Eigen::Matrix<Scalar, 4, 1> &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L508)，代表函数。
- [`template <typename PointT, typename Scalar> inline unsigned int pcl::computeMeanAndCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const Indices &indices, Eigen::Matrix<Scalar, 3, 3> &covariance_matrix, Eigen::Matrix<Scalar, 4, 1> &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L580)，代表函数。
- [`template <typename PointT, typename Scalar> inline unsigned int pcl::computeMeanAndCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const pcl::PointIndices &indices, Eigen::Matrix<Scalar, 3, 3> &covariance_matrix, Eigen::Matrix<Scalar, 4, 1> &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L653)，参数适配或转发，共用同一结果。
- [`template <typename PointT, typename Scalar> inline unsigned int pcl::computeCentroidAndOBB (const pcl::PointCloud<PointT> &cloud, Eigen::Matrix<Scalar, 3, 1> &centroid, Eigen::Matrix<Scalar, 3, 1> &obb_center, Eigen::Matrix<Scalar, 3, 1> &obb_dimensions, Eigen::Matrix<Scalar, 3, 3> &obb_rotational_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L662)，代表函数。
- [`template <typename PointT, typename Scalar> inline unsigned int pcl::computeCentroidAndOBB (const pcl::PointCloud<PointT> &cloud, const Indices &indices, Eigen::Matrix<Scalar, 3, 1> &centroid, Eigen::Matrix<Scalar, 3, 1> &obb_center, Eigen::Matrix<Scalar, 3, 1> &obb_dimensions, Eigen::Matrix<Scalar, 3, 3> &obb_rotational_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L795)，代表函数。
- [`template <typename PointT, typename Scalar> inline void pcl::computeNDCentroid (const pcl::PointCloud<PointT> &cloud, Eigen::Matrix<Scalar, Eigen::Dynamic, 1> &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L1110)，代表函数。
- [`template <typename PointT, typename Scalar> inline void pcl::computeNDCentroid (const pcl::PointCloud<PointT> &cloud, const Indices &indices, Eigen::Matrix<Scalar, Eigen::Dynamic, 1> &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L1132)，代表函数。
- [`template <typename PointT, typename Scalar> inline void pcl::computeNDCentroid (const pcl::PointCloud<PointT> &cloud, const pcl::PointIndices &indices, Eigen::Matrix<Scalar, Eigen::Dynamic, 1> &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L1155)，参数适配或转发，共用同一结果。
- [`template <typename PointInT, typename PointOutT> std::size_t pcl::computeCentroid (const pcl::PointCloud<PointInT>& cloud, PointOutT& centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L1186)，代表函数。
- [`template <typename PointInT, typename PointOutT> std::size_t pcl::computeCentroid (const pcl::PointCloud<PointInT>& cloud, const Indices& indices, PointOutT& centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L1205)，代表函数。
