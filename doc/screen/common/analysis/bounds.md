# 几何范围与极值

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

聚集读取只用于带下标的重载，极值同时携带原始位置以恢复相等时的选择次序。

用并列极值、空集、边界点、NaN 和重复索引检查返回值及位置。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `getMaxSegment(const PointCloud<PointT> &cloud, PointT &pmin, PointT &pmax)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/distances.h#L105) · 推荐优化

内层点对互不影响，可批量形成距离平方。

源码中的主要遍历范围为 `i < cloud.size()`、`j < cloud.size()`。

**批量操作**　固定一端并行求另一端的距离和极值。

**验收**　保留双循环遍历次序下的首个最优点对及无解返回值。

## `getMaxSegment(const PointCloud<PointT> &cloud, const Indices &indices, PointT &pmin, PointT &pmax)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/distances.h#L145) · 推荐优化

内层点对互不影响，可批量形成距离平方。

源码中的主要遍历范围为 `i < indices.size()`、`j < indices.size()`。

**批量操作**　固定一端并行求另一端的距离和极值。

**验收**　保留双循环遍历次序下的首个最优点对及无解返回值。

## `getPointsInBox`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L153) · 推荐优化

整云扫描只有命中位置依赖前缀计数。

源码中的遍历范围为 `i < cloud.size()`。

**批量操作**　三轴区间并行比较并压缩原下标。

**验收**　按块累计命中数，坐标等于上下界时保留，验证输出顺序。

## `getMaxDistance(cloud)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L196) · 推荐优化

每个点与相同枢轴作差，候选极值可随位置归约。

源码中的遍历范围为 `i < cloud.size()`。

**批量操作**　成批求到枢轴的距离并保留最远点。

**验收**　维持原距离计算精度与无命中输出，不能因改用平方距离改变并列。

## `getMaxDistance(cloud, indices)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L243) · 推荐优化

每个点与相同枢轴作差，候选极值可随位置归约。

源码中的遍历范围为 `i < indices.size()`。

**批量操作**　成批求到枢轴的距离并保留最远点。

**验收**　维持原距离计算精度与无命中输出，不能因改用平方距离改变并列。

## `getMinMax3D(cloud)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L304) · 推荐优化

普通路径按单点做 Eigen 分量比较，可同时处理多点。

源码中的遍历范围为 `cloud.points`。

**批量操作**　一次读点更新四分量最小值和最大值。

**验收**　稠密分支不额外剔除无效值，非稠密检查 XYZ，第四分量也要对照。

## `getMinMax3D(cloud, indices)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L347) · 推荐优化

普通路径按单点做 Eigen 分量比较，可同时处理多点。

源码中的遍历范围为 `indices`。

**批量操作**　一次读点更新四分量最小值和最大值。

**验收**　稠密分支不额外剔除无效值，非稠密检查 XYZ，第四分量也要对照。

## `getMinMax(histogram, len)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L399) · 推荐优化

一段 float 可在一次加载后同时更新两个端点。

源码中的遍历范围为 `i < len`。

**批量操作**　成批读直方图分量并求两端极值。

**验收**　保留比较遇 NaN 的覆盖次序，消息版按字段 count 读取，不能当成点数。

## `calculatePolygonArea`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L413) · 推荐优化

相邻端点只读，可错位加载并有序归约。

源码中的遍历范围为 `i < num_points`。

**批量操作**　并行累加多边形相邻边的叉积。

**验收**　闭合边另算一次，检查方向反转及退化多边形。

## `getMinMax(PCLPointCloud2, field_name)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/common.cpp#L47) · 推荐优化

一段 float 可在一次加载后同时更新两个端点。

源码中的遍历范围为 `i < cloud.fields[field_idx].count`。

**批量操作**　成批读直方图分量并求两端极值。

**验收**　保留比较遇 NaN 的覆盖次序，消息版按字段 count 读取，不能当成点数。

## 本页定义

`common/include/pcl/common/distances.h`

- [`template <typename PointT> double inline pcl::getMaxSegment (const pcl::PointCloud<PointT> &cloud, PointT &pmin, PointT &pmax)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/distances.h#L105)，代表函数。
- [`template <typename PointT> double inline pcl::getMaxSegment (const pcl::PointCloud<PointT> &cloud, const Indices &indices, PointT &pmin, PointT &pmax)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/distances.h#L145)，代表函数。

`common/include/pcl/common/impl/common.hpp`

- [`template <typename PointT> inline void pcl::getPointsInBox (const pcl::PointCloud<PointT> &cloud, Eigen::Vector4f &min_pt, Eigen::Vector4f &max_pt, Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L153)，代表函数。
- [`template<typename PointT> inline void pcl::getMaxDistance (const pcl::PointCloud<PointT> &cloud, const Eigen::Vector4f &pivot_pt, Eigen::Vector4f &max_pt)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L196)，代表函数。
- [`template<typename PointT> inline void pcl::getMaxDistance (const pcl::PointCloud<PointT> &cloud, const Indices &indices, const Eigen::Vector4f &pivot_pt, Eigen::Vector4f &max_pt)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L243)，代表函数。
- [`template <typename PointT> inline void pcl::getMinMax3D (const pcl::PointCloud<PointT> &cloud, PointT &min_pt, PointT &max_pt)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L294)，参数适配或转发，共用同一结果。
- [`template <typename PointT> inline void pcl::getMinMax3D (const pcl::PointCloud<PointT> &cloud, Eigen::Vector4f &min_pt, Eigen::Vector4f &max_pt)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L304)，代表函数。
- [`template <typename PointT> inline void pcl::getMinMax3D (const pcl::PointCloud<PointT> &cloud, const pcl::PointIndices &indices, Eigen::Vector4f &min_pt, Eigen::Vector4f &max_pt)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L339)，参数适配或转发，共用同一结果。
- [`template <typename PointT> inline void pcl::getMinMax3D (const pcl::PointCloud<PointT> &cloud, const Indices &indices, Eigen::Vector4f &min_pt, Eigen::Vector4f &max_pt)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L347)，代表函数。
- [`template <typename PointT> inline void pcl::getMinMax (const PointT &histogram, int len, float &min_p, float &max_p)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L399)，代表函数。
- [`template <typename PointT> inline float pcl::calculatePolygonArea (const pcl::PointCloud<PointT> &polygon)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L413)，代表函数。

`common/src/common.cpp`

- [`void pcl::getMinMax (const pcl::PCLPointCloud2 &cloud, int, const std::string &field_name, float &min_p, float &max_p)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/common.cpp#L47)，代表函数。
