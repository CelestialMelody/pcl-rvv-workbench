# 描述子最近中心

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `ism::ImplicitShapeModelEstimation::findObjects`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L722) · 推荐优化

对每个有效描述子，当前路径反复把中心行搬入临时向量，跨中心累加可免去逐行复制，后续投票仍按关键点顺序。

**批量操作**　按中心成批读取各维特征并选择最小距离。

**相关计算**　[`ism::ImplicitShapeModelEstimation::computeDistance`](descriptor.md#ismimplicitshapemodelestimationcomputedistance)。

**验收**　对照极小描述子和、同距中心严格小于更新、最近簇号及投票顺序，另量特征提取和共享距离助手。

## 本页定义

`recognition/include/pcl/recognition/impl/implicit_shape_model.hpp`

- [`template <int FeatureSize, typename PointT, typename NormalT> typename pcl::features::ISMVoteList<PointT>::Ptr pcl::ism::ImplicitShapeModelEstimation<FeatureSize, PointT, NormalT>::findObjects ( ISMModelPtr model, typename pcl::PointCloud<PointT>::Ptr in_cloud, typename pcl::PointCloud<Normal>::Ptr in_normals, int in_class_of_interest)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L722)，代表函数。
