# 内点投影回写

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

只处理既定内点列表，按 copy_data_fields 区分全云原位索引和紧凑输出。

对照重复索引、附加字段、尺寸、无效模型和退化方向。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `SampleConsensusModelCircle2D::projectPoints`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp#L354) · 推荐优化

每个内点使用固定模型，能合并坐标加载、乘加和结果写入。

源码中的主要遍历范围为 `i < projected_points.size()`、`inliers`、`i < inliers.size()`。

比较复制全云后按原下标覆写和只生成内点云两条路径，重复下标的写入顺序不得变化。

**批量操作**　广播模型参数并行计算多个内点的投影。

**验收**　先试连续输出，保留字段复制分支，原下标散写有冲突时回退，核对零长度归一和每个目的位置。

## `SampleConsensusModelCircle3D::projectPoints`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp#L316) · 推荐优化

每个内点使用固定模型，能合并坐标加载、乘加和结果写入。

源码中的主要遍历范围为 `i < projected_points.size()`、`inliers`、`i < inliers.size()`。

比较复制全云后按原下标覆写和只生成内点云两条路径，重复下标的写入顺序不得变化。

**批量操作**　广播模型参数并行计算多个内点的投影。

**验收**　先试连续输出，保留字段复制分支，原下标散写有冲突时回退，核对零长度归一和每个目的位置。

## `SampleConsensusModelCone::projectPoints`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp#L375) · 推荐优化

每个内点使用固定模型，能合并坐标加载、乘加和结果写入。

源码中的主要遍历范围为 `i < projected_points.size()`、`inliers`、`i < inliers.size()`。

比较复制全云后按原下标覆写和只生成内点云两条路径，重复下标的写入顺序不得变化。

**批量操作**　广播模型参数并行计算多个内点的投影。

**验收**　先试连续输出，保留字段复制分支，原下标散写有冲突时回退，核对零长度归一和每个目的位置。

## `SampleConsensusModelCylinder::projectPoints`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp#L312) · 推荐优化

每个内点使用固定模型，能合并坐标加载、乘加和结果写入。

源码中的主要遍历范围为 `i < projected_points.size()`、`inliers`、`i < inliers.size()`。

比较复制全云后按原下标覆写和只生成内点云两条路径，重复下标的写入顺序不得变化。

**批量操作**　广播模型参数并行计算多个内点的投影。

**验收**　先试连续输出，保留字段复制分支，原下标散写有冲突时回退，核对零长度归一和每个目的位置。

## `SampleConsensusModelLine::projectPoints`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp#L248) · 推荐优化

每个内点使用固定模型，能合并坐标加载、乘加和结果写入。

源码中的主要遍历范围为 `i < projected_points.size()`、`inliers`、`i < inliers.size()`。

比较复制全云后按原下标覆写和只生成内点云两条路径，重复下标的写入顺序不得变化。

**批量操作**　广播模型参数并行计算多个内点的投影。

**验收**　先试连续输出，保留字段复制分支，原下标散写有冲突时回退，核对零长度归一和每个目的位置。

## `SampleConsensusModelPlane::projectPoints`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp#L363) · 推荐优化

每个内点使用固定模型，能合并坐标加载、乘加和结果写入。

源码中的主要遍历范围为 `i < input_->size()`、`inliers`、`i < inliers.size()`。

比较复制全云后按原下标覆写和只生成内点云两条路径，重复下标的写入顺序不得变化。

**批量操作**　广播模型参数并行计算多个内点的投影。

**验收**　先试连续输出，保留字段复制分支，原下标散写有冲突时回退，核对零长度归一和每个目的位置。

## `SampleConsensusModelSphere::projectPoints`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp#L373) · 推荐优化

每个内点使用固定模型，能合并坐标加载、乘加和结果写入。

源码中的主要遍历范围为 `i < projected_points.points.size()`、`inliers`、`i < inliers.size()`。

比较复制全云后按原下标覆写和只生成内点云两条路径，重复下标的写入顺序不得变化。

**批量操作**　广播模型参数并行计算多个内点的投影。

**验收**　先试连续输出，保留字段复制分支，原下标散写有冲突时回退，核对零长度归一和每个目的位置。

## `SampleConsensusModelStick::projectPoints`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp#L294) · 推荐优化

每个内点使用固定模型，能合并坐标加载、乘加和结果写入。

源码中的主要遍历范围为 `i < projected_points.size()`、`inliers`、`i < inliers.size()`。

比较复制全云后按原下标覆写和只生成内点云两条路径，重复下标的写入顺序不得变化。

**批量操作**　广播模型参数并行计算多个内点的投影。

**验收**　先试连续输出，保留字段复制分支，原下标散写有冲突时回退，核对零长度归一和每个目的位置。

## `SampleConsensusModelTorus::projectPoints`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp#L471) · 推荐优化

共享环面投影以外，入口还要按点生成残差、判阈值或回写字段，按各自输出验收。

源码中的主要遍历范围为 `i < input_->size()`、`inliers`、`i < inliers.size()`。

关闭字段复制的分支中，复制按 i 写而投影按 inlier 写，先限定所有目标下标有效且无冲突，越界风险单独登记，不用异常样例作数值基线。

**批量操作**　广播模型参数并行计算多个内点的投影。

**相关计算**　[`SampleConsensusModelTorus::projectPointToTorus`](normal.md#sampleconsensusmodeltorusprojectpointtotorus)。

**验收**　先试连续输出，保留字段复制分支，原下标散写有冲突时回退，核对零长度归一和每个目的位置。

## 本页定义

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp`

- [`template <typename PointT> void pcl::SampleConsensusModelCircle2D<PointT>::projectPoints ( const Indices &inliers, const Eigen::VectorXf &model_coefficients, PointCloud &projected_points, bool copy_data_fields) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp#L354)，代表函数。

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp`

- [`template <typename PointT> void pcl::SampleConsensusModelCircle3D<PointT>::projectPoints ( const Indices &inliers, const Eigen::VectorXf &model_coefficients, PointCloud &projected_points, bool copy_data_fields) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp#L316)，代表函数。

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp`

- [`template <typename PointT, typename PointNT> void pcl::SampleConsensusModelCone<PointT, PointNT>::projectPoints ( const Indices &inliers, const Eigen::VectorXf &model_coefficients, PointCloud &projected_points, bool copy_data_fields) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp#L375)，代表函数。

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp`

- [`template <typename PointT, typename PointNT> void pcl::SampleConsensusModelCylinder<PointT, PointNT>::projectPoints ( const Indices &inliers, const Eigen::VectorXf &model_coefficients, PointCloud &projected_points, bool copy_data_fields) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp#L312)，代表函数。

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp`

- [`template <typename PointT> void pcl::SampleConsensusModelLine<PointT>::projectPoints ( const Indices &inliers, const Eigen::VectorXf &model_coefficients, PointCloud &projected_points, bool copy_data_fields) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp#L248)，代表函数。

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp`

- [`template <typename PointT> void pcl::SampleConsensusModelPlane<PointT>::projectPoints ( const Indices &inliers, const Eigen::VectorXf &model_coefficients, PointCloud &projected_points, bool copy_data_fields) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp#L363)，代表函数。

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp`

- [`template <typename PointT> void pcl::SampleConsensusModelSphere<PointT>::projectPoints ( const Indices &inliers, const Eigen::VectorXf &model_coefficients, PointCloud &projected_points, bool copy_data_fields) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp#L373)，代表函数。

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp`

- [`template <typename PointT> void pcl::SampleConsensusModelStick<PointT>::projectPoints ( const Indices &inliers, const Eigen::VectorXf &model_coefficients, PointCloud &projected_points, bool copy_data_fields) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp#L294)，代表函数。

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp`

- [`template <typename PointT, typename PointNT> void pcl::SampleConsensusModelTorus<PointT, PointNT>::projectPoints( const Indices& inliers, const Eigen::VectorXf& model_coefficients, PointCloud& projected_points, bool copy_data_fields) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp#L471)，代表函数。
