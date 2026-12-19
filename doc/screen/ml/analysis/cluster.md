# 聚类与特征距离

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

固定本次中心后才能跨样本算距，中心写回与下一轮分开。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `Kmeans::computeCentroids`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/kmeans.cpp#L89) · 推荐优化

向量内部连续，距离或中心各分量无需查树。

源码中的主要遍历范围为 `centroids_`、`centroid`、`clusters_to_points_[cid]`、`i < num_dimensions_`。

**批量操作**　跨特征维求平方距离或累加簇中心。

**验收**　按原簇成员顺序更新中心，核对维数和除数。

## `Kmeans::kMeans`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/kmeans.cpp#L121) · 暂缓优化

中心固定的一轮可合批算距离，但数据布局与更新时点决定是否能复用中心。

遍历范围见 `not_converged`、`pid < num_points_`、`centroids_`。

按样本并行比较候选中心。

中心固定的一轮可合批算距离，但数据布局与更新时点决定是否能复用中心。

**批量操作**　按样本并行比较候选中心。

**相关计算**　[`Kmeans::distance`](learning.md#kmeansdistance)。

**复筛**　按调用记录有效长度和索引跨度，比较含整理的整次耗时。

长批次可抵消间接读取则投入，短散批次占主导则关闭。

对照项包括初始分配、空簇和收敛轮数。

## 本页定义

`ml/src/kmeans.cpp`

- [`void pcl::Kmeans::computeCentroids()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/kmeans.cpp#L89)，代表函数。
- [`void pcl::Kmeans::kMeans()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/kmeans.cpp#L121)，代表函数。
