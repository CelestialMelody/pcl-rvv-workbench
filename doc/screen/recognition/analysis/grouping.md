# 一致性分组与场景投票

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `GeometricConsistencyGrouping::clusterCorrespondences`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/cg/geometric_consistency.hpp#L56) · 暂缓优化

外层决定是否扩充集合，检查一个候选时成员不变，但首次超过门限就能退出。

**批量操作**　固定待测对应后分批比较当前一致集的距离差。

**复筛**　记录首次失败位置与实际集合长度，限定下标有效，批量范数差能抵消多读且保留严格大于、接受顺序和最终分组才试，否则停。

## `Hough3DGrouping::houghVoting`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/cg/hough_3d.hpp#L137) · 推荐优化

训练和场景参考系就绪后，每条对应独立生成三个坐标，可在写入 scene_votes 时同步更新各轴极值。

**批量操作**　按对应记录生成场景投票坐标并归约范围。

**验收**　核对插值开关对最大距离更新的影响、零最大距离和权重开关，保持 vote 或 voteInt 的提交次序，比较投票表和最终变换。

## 本页定义

`recognition/include/pcl/recognition/impl/cg/geometric_consistency.hpp`

- [`template<typename PointModelT, typename PointSceneT> void pcl::GeometricConsistencyGrouping<PointModelT, PointSceneT>::clusterCorrespondences (std::vector<Correspondences> &model_instances)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/cg/geometric_consistency.hpp#L56)，代表函数。

`recognition/include/pcl/recognition/impl/cg/hough_3d.hpp`

- [`template<typename PointModelT, typename PointSceneT, typename PointModelRfT, typename PointSceneRfT> bool pcl::Hough3DGrouping<PointModelT, PointSceneT, PointModelRfT, PointSceneRfT>::houghVoting ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/cg/hough_3d.hpp#L137)，代表函数。
