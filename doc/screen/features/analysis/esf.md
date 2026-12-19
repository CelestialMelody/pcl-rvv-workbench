# ESF 体素与距离分箱

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

建立体素占据表后才可追踪线段，固定同一随机序列对照距离、分箱及最终向量。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `ESFEstimation::computeESF`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/esf.hpp#L51) · 推荐优化

随机采样结束后距离表已固定，可独立归约两组极值，随后批算箱号并缩放输出。

源码中的主要遍历范围为 `nn_idx < sample_size`、`nn_idx < d2v.size()`、`h_a3_in`、`h_a3_out`、`h_a3_mix`。

固定目标数为 20000，d2v 的三个等长区段共同决定 maxd2，d3v 单独决定 maxd3。

分箱先并行做除法、缩放和 pcl_round，保留 0.999 与 0.001 的分支方向及同箱更新次序。

**批量操作**　归约已采样的距离极值并加权拼接及归一化直方图。

**验收**　随机三点、体素追踪和冲突计票保持顺序，保存同一采样序列核对极值、权重与最终各箱。

## `ESFEstimation::voxelize9`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/esf.hpp#L424) · 暂缓优化

分正负执行向上或向下取整，后续 27 个邻格的离散写可能主导。

遍历范围见 `cluster`、`x < 2`、`y < 2`、`z < 2`。

跨点计算格坐标和邻格有效掩码。

分正负执行向上或向下取整，后续 27 个邻格的离散写可能主导。

**批量操作**　跨点计算格坐标和邻格有效掩码。

**复筛**　分段记录输入长度和本段在入口的时间占比。

连续计算足以覆盖装载和收尾则投入，否则关闭。

对照项包括整格、正负零与边界截断。

## `ESFEstimation::cleanup9`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/esf.hpp#L452) · 暂缓优化

分正负执行向上或向下取整，后续 27 个邻格的离散写可能主导。

遍历范围见 `cluster`、`x < 2`、`y < 2`、`z < 2`。

跨点计算格坐标和邻格有效掩码。

分正负执行向上或向下取整，后续 27 个邻格的离散写可能主导。

**批量操作**　跨点计算格坐标和邻格有效掩码。

**复筛**　分段记录输入长度和本段在入口的时间占比。

连续计算足以覆盖装载和收尾则投入，否则关闭。

对照项包括整格、正负零与边界截断。

## `ESFEstimation::scale_points_unit_sphere`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/esf.hpp#L480) · 推荐优化

质心和缩放之间存在独立的全云最大值扫描。

源码中的遍历范围为 `local_cloud_`。

**批量操作**　批量求去中心后到原点的最大距离。

**相关计算**　[`compute3DCentroid(cloud)`](../../common/analysis/statistics.md#compute3dcentroidcloud)、[`demeanPointCloud(cloud, PointCloud)`](../../common/analysis/coordinates.md#demeanpointcloudcloud-pointcloud)、[`transformPointCloud(cloud, Matrix4)`](../../common/analysis/coordinates.md#transformpointcloudcloud-matrix4)。

**验收**　复用去均值与坐标变换，保持零半径结果。

## 本页定义

`features/include/pcl/features/impl/esf.hpp`

- [`template <typename PointInT, typename PointOutT> void pcl::ESFEstimation<PointInT, PointOutT>::computeESF ( PointCloudIn &pc, std::vector<float> &hist)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/esf.hpp#L51)，代表函数。
- [`template <typename PointInT, typename PointOutT> void pcl::ESFEstimation<PointInT, PointOutT>::voxelize9 (PointCloudIn &cluster)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/esf.hpp#L424)，代表函数。
- [`template <typename PointInT, typename PointOutT> void pcl::ESFEstimation<PointInT, PointOutT>::cleanup9 (PointCloudIn &cluster)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/esf.hpp#L452)，代表函数。
- [`template <typename PointInT, typename PointOutT> void pcl::ESFEstimation<PointInT, PointOutT>::scale_points_unit_sphere ( const pcl::PointCloud<PointInT> &pc, float scalefactor, Eigen::Vector4f& centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/esf.hpp#L480)，代表函数。
