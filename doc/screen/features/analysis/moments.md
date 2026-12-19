# 邻域矩与主轴统计

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

从已确定的点集读取坐标或法线，各点贡献先独立形成，最后仍由原矩阵分解或标量公式收尾。

对照重复点、稀疏邻域、退化轴与平面，检查矩阵元素及方向。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `features::computeApproximateNormals`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/from_meshes.h#L16) · 推荐优化

面贡献写同一顶点仍须保序，初始化和累加后的归一化、定向则按顶点独立。

源码中的主要遍历范围为 `normals.points`、`polygons`、`polygon.vertices`、`i < nr_points`。

**批量操作**　批量归一与定向网格法向或生成局部协方差。

初始法向清零只有填充成本，先与普通填充比较。

多个面共享顶点时不能把累加改成无冲突散写。

**验收**　共享顶点散加保持顺序，核对零法向、方向翻转与 epsilon。

## `features::computeApproximateCovariances`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/from_meshes.h#L62) · 推荐优化

三角面累加之后的逐点处理独立，协方差也按点写入。

源码中的遍历范围为 `normals.points`。

**批量操作**　批量归一与定向网格法向或生成局部协方差。

**验收**　共享顶点散加保持顺序，核对零法向、方向翻转与 epsilon。

## `BOARDLocalReferenceFrameEstimation::normalDisambiguation`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/board.hpp#L157) · 推荐优化

点表确定后可复用一批分量形成各项贡献，间接读与保序归约计入整次成本。

源码中的遍历范围为 `normal_indices`。

**批量操作**　成批聚集参考法向或邻点偏差并归约。

**验收**　保持零法向、重复中心跳过、有效点数及方向票数相等的回退。

## `CVFHEstimation::filterNormalsWithHighCurvature`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/cvfh.hpp#L161) · 推荐优化

曲率字段按既有下标聚集，两个输出共用一次比较。

源码中的遍历范围为 `indices_to_use`。

**批量操作**　按曲率掩码把输入下标稳定分成两组。

**验收**　严格大于才写入 indices_out，等号与 NaN 走另一组，检查两组相对次序。

## `IntensityGradientEstimation::computePointIntensityGradient`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/intensity_gradient.hpp#L50) · 推荐优化

点表确定后可复用一批分量形成各项贡献，间接读与保序归约计入整次成本。

源码中的遍历范围为 `indices`。

**批量操作**　批量生成中心偏差、投影与二阶积。

**验收**　保留小样本退出、归约顺序、特征求解与末端不变量。

## `MomentInvariantsEstimation::computePointMomentInvariants(cloud, indices)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_invariants.hpp#L48) · 推荐优化

点表确定后可复用一批分量形成各项贡献，间接读与保序归约计入整次成本。

源码中的遍历范围为 `indices`。

**批量操作**　批量生成中心偏差、投影与二阶积。

**验收**　保留小样本退出、归约顺序、特征求解与末端不变量。

## `MomentInvariantsEstimation::computePointMomentInvariants(cloud)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_invariants.hpp#L82) · 推荐优化

点表确定后可复用一批分量形成各项贡献，间接读与保序归约计入整次成本。

源码中的遍历范围为 `cloud.points`。

**批量操作**　批量生成中心偏差、投影与二阶积。

**验收**　保留小样本退出、归约顺序、特征求解与末端不变量。

## `MomentOfInertiaEstimation::computeOBB`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L219) · 推荐优化

同一次姿态评估中轴和均值固定，归约可共用加载。

源码中的遍历范围为 `i_point < number_of_points`。

**批量操作**　按点计算主轴投影、坐标矩或惯量贡献。

**验收**　不改变角度枚举，验证投影坐标、中心偏移、归一分母及极值位置。

## `MomentOfInertiaEstimation::computeMeanValue`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L315) · 推荐优化

同一次姿态评估中轴和均值固定，归约可共用加载。

源码中的遍历范围为 `i_point < number_of_points`。

**批量操作**　按点计算主轴投影、坐标矩或惯量贡献。

**验收**　不改变角度枚举，验证投影坐标、中心偏移、归一分母及极值位置。

## `MomentOfInertiaEstimation::computeCovarianceMatrix(covariance_matrix)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L355) · 推荐优化

同一次姿态评估中轴和均值固定，归约可共用加载。

源码中的遍历范围为 `i_point < number_of_points`。

**批量操作**　按点计算主轴投影、坐标矩或惯量贡献。

**验收**　不改变角度枚举，验证投影坐标、中心偏移、归一分母及极值位置。

## `MomentOfInertiaEstimation::computeCovarianceMatrix(cloud, covariance_matrix)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L376) · 推荐优化

同一次姿态评估中轴和均值固定，归约可共用加载。

源码中的遍历范围为 `i_point < number_of_points`。

**批量操作**　按点计算主轴投影、坐标矩或惯量贡献。

**验收**　不改变角度枚举，验证投影坐标、中心偏移、归一分母及极值位置。

## `MomentOfInertiaEstimation::calculateMomentOfInertia`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L473) · 推荐优化

同一次姿态评估中轴和均值固定，归约可共用加载。

源码中的遍历范围为 `i_point < number_of_points`。

**批量操作**　按点计算主轴投影、坐标矩或惯量贡献。

**验收**　不改变角度枚举，验证投影坐标、中心偏移、归一分母及极值位置。

## `MomentOfInertiaEstimation::getProjectedCloud`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L496) · 推荐优化

同一次姿态评估中轴和均值固定，归约可共用加载。

源码中的遍历范围为 `i_point < number_of_points`。

**批量操作**　按点计算主轴投影、坐标矩或惯量贡献。

**验收**　不改变角度枚举，验证投影坐标、中心偏移、归一分母及极值位置。

## `OURCVFHEstimation::filterNormalsWithHighCurvature`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/our_cvfh.hpp#L170) · 推荐优化

曲率字段按既有下标聚集，两个输出共用一次比较。

源码中的遍历范围为 `indices_to_use`。

**批量操作**　按曲率掩码把输入下标稳定分成两组。

**验收**　严格大于才写入 indices_out，等号与 NaN 走另一组，检查两组相对次序。

## `PrincipalCurvaturesEstimation::computePointPrincipalCurvatures`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/principal_curvatures.hpp#L66) · 推荐优化

点表确定后可复用一批分量形成各项贡献，间接读与保序归约计入整次成本。

源码中的遍历范围为 `idx < indices.size()`。

**批量操作**　批量生成中心偏差、投影与二阶积。

**验收**　保留小样本退出、归约顺序、特征求解与末端不变量。

## `ROPSEstimation::transformCloud`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rops_estimation.hpp#L383) · 推荐优化

固定局部系数可广播，成批写入相邻局部点。

源码中的遍历范围为 `local_points`。

**批量操作**　批量变换局部点并在旋转后同步求界。

**验收**　保持输入列表次序和各坐标最小最大值。

## `ROPSEstimation::rotateCloud`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rops_estimation.hpp#L407) · 推荐优化

固定局部系数可广播，成批写入相邻局部点。

源码中的主要遍历范围为 `cloud.points`、`i < 3`。

**批量操作**　批量变换局部点并在旋转后同步求界。

**验收**　保持输入列表次序和各坐标最小最大值。

## `ROPSEstimation::computeCentralMoments`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rops_estimation.hpp#L491) · 推荐优化

搜索、投票或变换给定输入后，数值数组上的独立计算仍可分块，终值按普通次序核对。

源码中的主要遍历范围为 `i < number_of_bins_`、`j < number_of_bins_`、`i_moment < number_of_moments_to_compute`。

**批量操作**　批量计算二维箱均值和中心矩。

**验收**　保持只对正值累计熵，log 留在普通路径，检查零概率和幂次。

## `SHOTLocalReferenceFrameEstimation::getLocalRF`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/shot_lrf.hpp#L49) · 推荐优化

点表确定后可复用一批分量形成各项贡献，间接读与保序归约计入整次成本。

源码中的主要遍历范围为 `i_idx < n_indices.size()`、`ne < valid_nn_points`、`i <= points/2`。

**批量操作**　成批聚集参考法向或邻点偏差并归约。

**验收**　保持零法向、重复中心跳过、有效点数及方向票数相等的回退。

## `flipNormalTowardsNormalsMean`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/normal_3d.h#L203) · 推荐优化

点表确定后可复用一批分量形成各项贡献，间接读与保序归约计入整次成本。

源码中的遍历范围为 `normal_indices`。

**批量操作**　批量累加参考法向。

**验收**　保持无有效法向与均值抵消分支，核对点积零时方向。

## 本页定义

`features/include/pcl/features/from_meshes.h`

- [`template <typename PointT, typename PointNT> inline void pcl::features::computeApproximateNormals(const pcl::PointCloud<PointT>& cloud, const std::vector<pcl::Vertices>& polygons, pcl::PointCloud<PointNT>& normals)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/from_meshes.h#L16)，代表函数。
- [`template <typename PointT, typename PointNT> inline void pcl::features::computeApproximateCovariances(const pcl::PointCloud<PointT>& cloud, const pcl::PointCloud<PointNT>& normals, std::vector<Eigen::Matrix3d, Eigen::aligned_allocator<Eigen::Matrix3d> >& covariances, double epsilon = 0.001)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/from_meshes.h#L62)，代表函数。

`features/include/pcl/features/impl/board.hpp`

- [`template<typename PointInT, typename PointNT, typename PointOutT> void pcl::BOARDLocalReferenceFrameEstimation<PointInT, PointNT, PointOutT>::normalDisambiguation ( pcl::PointCloud<PointNT> const &normal_cloud, pcl::Indices const &normal_indices, Eigen::Vector3f &normal)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/board.hpp#L157)，代表函数。

`features/include/pcl/features/impl/cvfh.hpp`

- [`template<typename PointInT, typename PointNT, typename PointOutT> void pcl::CVFHEstimation<PointInT, PointNT, PointOutT>::filterNormalsWithHighCurvature ( const pcl::PointCloud<PointNT> & cloud, pcl::Indices &indices_to_use, pcl::Indices &indices_out, pcl::Indices &indices_in, float threshold)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/cvfh.hpp#L161)，代表函数。

`features/include/pcl/features/impl/intensity_gradient.hpp`

- [`template <typename PointInT, typename PointNT, typename PointOutT, typename IntensitySelectorT> void pcl::IntensityGradientEstimation <PointInT, PointNT, PointOutT, IntensitySelectorT>::computePointIntensityGradient ( const pcl::PointCloud <PointInT> &cloud, const pcl::Indices &indices, const Eigen::Vector3f &point, float mean_intensity, const Eigen::Vector3f &normal, Eigen::Vector3f &gradient)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/intensity_gradient.hpp#L50)，代表函数。

`features/include/pcl/features/impl/moment_invariants.hpp`

- [`template <typename PointInT, typename PointOutT> void pcl::MomentInvariantsEstimation<PointInT, PointOutT>::computePointMomentInvariants ( const pcl::PointCloud<PointInT> &cloud, const pcl::Indices &indices, float &j1, float &j2, float &j3)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_invariants.hpp#L48)，代表函数。
- [`template <typename PointInT, typename PointOutT> void pcl::MomentInvariantsEstimation<PointInT, PointOutT>::computePointMomentInvariants ( const pcl::PointCloud<PointInT> &cloud, float &j1, float &j2, float &j3)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_invariants.hpp#L82)，代表函数。

`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`

- [`template <typename PointT> void pcl::MomentOfInertiaEstimation<PointT>::computeOBB ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L219)，代表函数。
- [`template <typename PointT> void pcl::MomentOfInertiaEstimation<PointT>::computeMeanValue ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L315)，代表函数。
- [`template <typename PointT> void pcl::MomentOfInertiaEstimation<PointT>::computeCovarianceMatrix (Eigen::Matrix <float, 3, 3>& covariance_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L355)，代表函数。
- [`template <typename PointT> void pcl::MomentOfInertiaEstimation<PointT>::computeCovarianceMatrix (PointCloudConstPtr cloud, Eigen::Matrix <float, 3, 3>& covariance_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L376)，代表函数。
- [`template <typename PointT> float pcl::MomentOfInertiaEstimation<PointT>::calculateMomentOfInertia (const Eigen::Vector3f& current_axis, const Eigen::Vector3f& mean_value) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L473)，代表函数。
- [`template <typename PointT> void pcl::MomentOfInertiaEstimation<PointT>::getProjectedCloud (const Eigen::Vector3f& normal_vector, const Eigen::Vector3f& point, typename pcl::PointCloud <PointT>::Ptr projected_cloud) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L496)，代表函数。

`features/include/pcl/features/impl/our_cvfh.hpp`

- [`template<typename PointInT, typename PointNT, typename PointOutT> void pcl::OURCVFHEstimation<PointInT, PointNT, PointOutT>::filterNormalsWithHighCurvature (const pcl::PointCloud<PointNT> & cloud, pcl::Indices &indices_to_use, pcl::Indices &indices_out, pcl::Indices &indices_in, float threshold)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/our_cvfh.hpp#L170)，代表函数。

`features/include/pcl/features/impl/principal_curvatures.hpp`

- [`template <typename PointInT, typename PointNT, typename PointOutT> void pcl::PrincipalCurvaturesEstimation<PointInT, PointNT, PointOutT>::computePointPrincipalCurvatures ( const pcl::PointCloud<PointNT> &normals, int p_idx, const pcl::Indices &indices, float &pcx, float &pcy, float &pcz, float &pc1, float &pc2)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/principal_curvatures.hpp#L66)，代表函数。

`features/include/pcl/features/impl/rops_estimation.hpp`

- [`template <typename PointInT, typename PointOutT> void pcl::ROPSEstimation <PointInT, PointOutT>::transformCloud (const PointInT& point, const Eigen::Matrix3f& matrix, const pcl::Indices& local_points, PointCloudIn& transformed_cloud) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rops_estimation.hpp#L383)，代表函数。
- [`template <typename PointInT, typename PointOutT> void pcl::ROPSEstimation <PointInT, PointOutT>::rotateCloud (const PointInT& axis, const float angle, const PointCloudIn& cloud, PointCloudIn& rotated_cloud, Eigen::Vector3f& min, Eigen::Vector3f& max) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rops_estimation.hpp#L407)，代表函数。
- [`template <typename PointInT, typename PointOutT> void pcl::ROPSEstimation <PointInT, PointOutT>::computeCentralMoments (const Eigen::MatrixXf& matrix, std::vector <float>& moments) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rops_estimation.hpp#L491)，代表函数。

`features/include/pcl/features/impl/shot_lrf.hpp`

- [`template<typename PointInT, typename PointOutT> float pcl::SHOTLocalReferenceFrameEstimation<PointInT, PointOutT>::getLocalRF (const int& current_point_idx, Eigen::Matrix3f &rf)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/shot_lrf.hpp#L49)，代表函数。

`features/include/pcl/features/normal_3d.h`

- [`template<typename PointNT> inline bool pcl::flipNormalTowardsNormalsMean ( pcl::PointCloud<PointNT> const &normal_cloud, pcl::Indices const &normal_indices, Eigen::Vector3f &normal)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/normal_3d.h#L203)，代表函数。
