# 隐式形状模型

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

训练时保留聚类迭代次序，比较距离、中心和归属。只处理点集或描述子本身的数值运算。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `features::ISMVoteList::shiftMean`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L233) · 暂缓优化

搜索、随机中心选择和共享距离以外的工作占比待查。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L233)中的 `j < n_pts` 核对批量边界。

**批量操作**　批处理邻域权重或聚类距离更新后的连续统计。

**复筛**　扣除共享求距后检查独立扫描长度，仍有长数组才做，否则停。

## `features::ISMVoteList::getDensityAtPoint`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L260) · 暂缓优化

搜索、随机中心选择和共享距离以外的工作占比待查。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L260)中的 `j < num_of_pts` 核对批量边界。

**批量操作**　批处理邻域权重或聚类距离更新后的连续统计。

**复筛**　扣除共享求距后检查独立扫描长度，仍有长数组才做，否则停。

## 本页定义

`recognition/include/pcl/recognition/impl/implicit_shape_model.hpp`

- [`template <typename PointT> Eigen::Vector3f pcl::features::ISMVoteList<PointT>::shiftMean (const Eigen::Vector3f& snap_pt, const double in_sigma_dist)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L233)，代表函数。
- [`template <typename PointT> double pcl::features::ISMVoteList<PointT>::getDensityAtPoint ( const PointT &point, double sigma_dist)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L260)，代表函数。
