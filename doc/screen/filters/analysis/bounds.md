# 体素网格的坐标边界

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

一个坐标读取服务最小和最大两路比较，消息类型先按字段类型和偏移分流。

检查全无效、重复索引、空域、坐标类型不符及第四分量。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `getMinMax3D(PCLPointCloud2, XYZ)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid.hpp#L50) · 推荐优化

字段偏移在扫描期间固定，类型检查后可直接按步长加载。

源码中的遍历范围为 `i < nr_points`。

**批量操作**　按点步长抽取 XYZ 后并行求界。

**验收**　保留稠密与有限分支及输出末分量零。

## `getMinMax3D(PCLPointCloud2, indices, XYZ)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid.hpp#L130) · 推荐优化

字段偏移在扫描期间固定，类型检查后可直接按步长加载。

源码中的遍历范围为 `indices`。

**批量操作**　按点步长抽取 XYZ 后并行求界。

**验收**　保留稠密与有限分支及输出末分量零。

## `getMinMax3D(PCLPointCloud2, XYZ, distance_field_name)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid.hpp#L209) · 推荐优化

字段判断和六个极值共用同批点，节省分支和重复地址计算。

源码中的遍历范围为 `cp < nr_points`。

**批量操作**　先按距离字段掩码筛选再归约坐标边界。

**验收**　分别测试正反选、开闭区间、距离 NaN 和不匹配的字段，按各重载原比较式处理。

## `getMinMax3D(PCLPointCloud2, indices, XYZ, distance_field_name)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid.hpp#L323) · 推荐优化

字段判断和六个极值共用同批点，节省分支和重复地址计算。

源码中的遍历范围为 `indices`。

**批量操作**　先按距离字段掩码筛选再归约坐标边界。

**验收**　分别测试正反选、开闭区间、距离 NaN 和不匹配的字段，按各重载原比较式处理。

## `getMinMax3D(PointT, distance_field_name)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid.hpp#L431) · 推荐优化

字段判断和六个极值共用同批点，节省分支和重复地址计算。

源码中的遍历范围为 `*cloud`。

**批量操作**　先按距离字段掩码筛选再归约坐标边界。

**验收**　分别测试正反选、开闭区间、距离 NaN 和不匹配的字段，按各重载原比较式处理。

## `getMinMax3D(PointT, indices, distance_field_name)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid.hpp#L512) · 推荐优化

字段判断和六个极值共用同批点，节省分支和重复地址计算。

源码中的遍历范围为 `indices`。

**批量操作**　先按距离字段掩码筛选再归约坐标边界。

**验收**　分别测试正反选、开闭区间、距离 NaN 和不匹配的字段，按各重载原比较式处理。

## 本页定义

`filters/include/pcl/filters/impl/voxel_grid.hpp`

- [`template <typename T> void pcl::getMinMax3D (const pcl::PCLPointCloud2ConstPtr &cloud, int x_idx, int y_idx, int z_idx, Eigen::Matrix<T, 4, 1> &min_pt, Eigen::Matrix<T, 4, 1> &max_pt)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid.hpp#L50)，代表函数。
- [`template <typename T> void pcl::getMinMax3D (const pcl::PCLPointCloud2ConstPtr &cloud, const pcl::Indices &indices, int x_idx, int y_idx, int z_idx, Eigen::Matrix<T, 4, 1> &min_pt, Eigen::Matrix<T, 4, 1> &max_pt)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid.hpp#L130)，代表函数。
- [`template <typename T, typename D> void pcl::getMinMax3D (const pcl::PCLPointCloud2ConstPtr &cloud, int x_idx, int y_idx, int z_idx, const std::string &distance_field_name, D min_distance, D max_distance, Eigen::Matrix<T, 4, 1> &min_pt, Eigen::Matrix<T, 4, 1> &max_pt, bool limit_negative)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid.hpp#L209)，代表函数。
- [`template <typename T, typename D> void pcl::getMinMax3D (const pcl::PCLPointCloud2ConstPtr &cloud, const pcl::Indices &indices, int x_idx, int y_idx, int z_idx, const std::string &distance_field_name, D min_distance, D max_distance, Eigen::Matrix<T, 4, 1> &min_pt, Eigen::Matrix<T, 4, 1> &max_pt, bool limit_negative)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid.hpp#L323)，代表函数。
- [`template <typename PointT> void pcl::getMinMax3D (const typename pcl::PointCloud<PointT>::ConstPtr &cloud, const std::string &distance_field_name, float min_distance, float max_distance, Eigen::Vector4f &min_pt, Eigen::Vector4f &max_pt, bool limit_negative)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid.hpp#L431)，代表函数。
- [`template <typename PointT> void pcl::getMinMax3D (const typename pcl::PointCloud<PointT>::ConstPtr &cloud, const Indices &indices, const std::string &distance_field_name, float min_distance, float max_distance, Eigen::Vector4f &min_pt, Eigen::Vector4f &max_pt, bool limit_negative)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid.hpp#L512)，代表函数。
