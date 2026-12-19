# 图分割的边权和标签

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

图构造之前或边关系固定后，对数值权重做批处理，图增广与标签传播保持原顺序。

核对重复种子、零色差、边界邻居和最终前景。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `GrabCut::updateHardSegmentation`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp#L216) · 暂缓优化

标签映射和变化计数可并行，先确认实际掩码存储与状态写回能否合批。

遍历范围见 `i_point < number_of_indices`。

按三值标记并行更新标签并计数变化。

已确定前背景可直接选择，未知部分须查图节点状态。

**批量操作**　按三值标记并行更新标签并计数变化。

**复筛**　观察未知像素占比和 isSource 读取成本。

可跳过成块已知区域并净受益则投入，否则关闭。

对照项包括三种标记混合及 changed 计数。

## `GrabCut::computeNLinksNonOrganized`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp#L329) · 暂缓优化

不规则邻接表的有效连续长度及动态写入成本未知。

源码中的主要遍历范围为 `i_point < number_of_indices`、`indices_it != n_link.indices.cend()`。

**批量操作**　沿已知邻接表计算色差和边权。

**复筛**　采集实际边数、有效边比例和表布局，比较聚集、指数与追加开销。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `GrabCut::computeNLinksOrganized`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp#L355) · 推荐优化

有组织图的邻接方向固定，内区各行可并行求值。

源码中的主要遍历范围为 `y < image_->height`、`x < image_->width`。

**批量操作**　跨像素同步计算邻色差或由边距生成权重。

**相关计算**　[`GrabCut::computeBetaOrganized`](graph.md#grabcutcomputebetaorganized)。

**验收**　统计边数和 beta 后再更新权重，保留指数函数和边界缺项。

## `GrabCut::computeBetaNonOrganized`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp#L382) · 暂缓优化

不规则邻接表的有效连续长度及动态写入成本未知。

源码中的主要遍历范围为 `i_point < number_of_indices`、`links.indices`。

**批量操作**　沿已知邻接表计算色差和边权。

**复筛**　采集实际边数、有效边比例和表布局，比较聚集、指数与追加开销。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `GrabCut::computeBetaOrganized`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp#L421) · 推荐优化

有组织图的邻接方向固定，内区各行可并行求值。

源码中的主要遍历范围为 `y < input_->height`、`x < input_->width`。

**批量操作**　跨像素同步计算邻色差或由边距生成权重。

**验收**　统计边数和 beta 后再更新权重，保留指数函数和边界缺项。

## `MinCutSegmentation::calculateUnaryPotential`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/min_cut_segmentation.hpp#L352) · 推荐优化

种子集固定，只用 XY，可归约平方距离后再缩放。

源码中的遍历范围为 `foreground_points_`。

**批量操作**　批量求当前点到前景种子的最小平面距离。

**验收**　不引入 z 分量，核对半径与空种子行为。

## 本页定义

`segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp`

- [`template <typename PointT> int pcl::GrabCut<PointT>::updateHardSegmentation ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp#L216)，代表函数。
- [`template <typename PointT> void pcl::GrabCut<PointT>::computeNLinksNonOrganized ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp#L329)，代表函数。
- [`template <typename PointT> void pcl::GrabCut<PointT>::computeNLinksOrganized ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp#L355)，代表函数。
- [`template <typename PointT> void pcl::GrabCut<PointT>::computeBetaNonOrganized ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp#L382)，代表函数。
- [`template <typename PointT> void pcl::GrabCut<PointT>::computeBetaOrganized ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp#L421)，代表函数。

`segmentation/include/pcl/segmentation/impl/min_cut_segmentation.hpp`

- [`template <typename PointT> void pcl::MinCutSegmentation<PointT>::calculateUnaryPotential (int point, double& source_weight, double& sink_weight) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/min_cut_segmentation.hpp#L352)，代表函数。
