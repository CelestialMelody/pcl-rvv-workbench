# 穷举近邻搜索

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

固定一个查询，对候选集或投影框行按块求距离，容器更新保持顺序。

核对稠密与稀疏、重复下标、等距、半径边界、截断和排序开关。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `search::BruteForce::getDistSqr`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/brute_force.hpp#L45) · 推荐优化

三维平凡表示可以跨候选点求距，长表示可沿维度求平方和，堆维护及半径截断在外层。

源码中的遍历范围为 `i < nr_dimensions`。

调用见 [稠密 K 近邻](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/brute_force.hpp#L89)、[非稠密 K 近邻](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/brute_force.hpp#L157)、[稠密半径](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/brute_force.hpp#L240) 和 [非稠密半径](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/brute_force.hpp#L295)，各入口保留自己的队列或截断语义。

**批量操作**　批量求候选与固定查询的平方距离。

**验收**　默认三维直接跨点，已知长向量可沿维归约，虚表示不能假定无副作用。

## `search::BruteForce::nearestKSearch`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/brute_force.hpp#L72) · 推荐优化

满堆后块首最差距离可排除整批不可能改进的点。

源码中的主要遍历范围为 `iIt != iEnd`、`iIt != indices_->cend()`、`entry.index < std::min<pcl::index_t>(k, input_->size())`、`entry.index < static_cast<pcl::index_t>(input_->size())`、`!queue.empty()`。

k 小于一直接返回，其他情况按 is_dense 选择候选遍历，先装初始队列，再检查剩余距离，最后逆序弹出写结果。

**批量操作**　分块筛出可能进入当前堆的候选。

**相关计算**　[`search::BruteForce::getDistSqr`](brute.md#searchbruteforcegetdistsqr)。

**验收**　按序初始化堆并逐个复查幸存项，保持比较方向、有效判断和反向弹出次序。

## `search::BruteForce::radiusSearch`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/brute_force.hpp#L356) · 推荐优化

候选范围固定，两个输出共用同一命中掩码。

源码中的主要遍历范围为 `*indices_`、`index < input_->size()`。

半径非正时直接返回，零限额代表不限制，非零限额的截断发生在可选排序之前。

**批量操作**　批量比较平方半径并紧凑写距离和下标。

**相关计算**　[`search::BruteForce::getDistSqr`](brute.md#searchbruteforcegetdistsqr)、[`search::Search::sortResults`](ordering.md#searchsearchsortresults)。

**验收**　保留等号及有效掩码，命中超过 max_nn 时只取所需前缀再按设置排序。

## 本页定义

`search/include/pcl/search/impl/brute_force.hpp`

- [`template <typename PointT> float pcl::search::BruteForce<PointT>::getDistSqr ( const PointT& point1, const PointT& point2) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/brute_force.hpp#L45)，代表函数。
- [`template <typename PointT> int pcl::search::BruteForce<PointT>::nearestKSearch ( const PointT& point, int k, Indices& k_indices, std::vector<float>& k_distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/brute_force.hpp#L72)，代表函数。
- [`template <typename PointT> int pcl::search::BruteForce<PointT>::denseKSearch ( const PointT &point, int k, Indices &k_indices, std::vector<float> &k_distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/brute_force.hpp#L89)，稠密候选遍历。
- [`template <typename PointT> int pcl::search::BruteForce<PointT>::sparseKSearch ( const PointT &point, int k, Indices &k_indices, std::vector<float> &k_distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/brute_force.hpp#L157)，非稠密候选遍历。
- [`template <typename PointT> int pcl::search::BruteForce<PointT>::denseRadiusSearch ( const PointT& point, double radius, Indices &k_indices, std::vector<float> &k_sqr_distances, unsigned int max_nn) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/brute_force.hpp#L240)，稠密候选遍历。
- [`template <typename PointT> int pcl::search::BruteForce<PointT>::sparseRadiusSearch ( const PointT& point, double radius, Indices &k_indices, std::vector<float> &k_sqr_distances, unsigned int max_nn) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/brute_force.hpp#L295)，非稠密候选遍历。
- [`template <typename PointT> int pcl::search::BruteForce<PointT>::radiusSearch ( const PointT& point, double radius, Indices &k_indices, std::vector<float> &k_sqr_distances, unsigned int max_nn) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/brute_force.hpp#L356)，代表函数。
