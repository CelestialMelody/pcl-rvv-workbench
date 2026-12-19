# 有组织点云搜索

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

按投影视窗或当前扩展边确定可访问点，区分有效掩码、堆更新与数量截断。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `search::OrganizedNeighbor::radiusSearch`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/organized.hpp#L48) · 推荐优化

固定查询与投影视窗内可批算距离，按原序截到 max_nn，再按原条件排序。

源码中的主要遍历范围为 `xEnd != yEnd`、`idx < xEnd`。

**批量操作**　批量比较平方半径并紧凑写距离和下标。

**相关计算**　[`search::Search::sortResults`](ordering.md#searchsearchsortresults)。

**验收**　保留等号及有效掩码，命中超过 max_nn 时只取所需前缀再按设置排序。

## `search::OrganizedNeighbor::nearestKSearch`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/organized.hpp#L113) · 暂缓优化

队列更新可能改变后续应检查的范围。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/organized.hpp#L113)中的 `idx < idxTo`、`!stop`、`const auto& result : results` 核对批量边界。

**批量操作**　在当前扩展边上批算候选距离。

**复筛**　检查每条边的边界锁定位置，能固定一段才试，逐点改变则停。

## `search::OrganizedNeighbor::setInputCloud`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/organized.h#L129) · 推荐优化

常用点型输入可识别，批检有限性并按原位置写入掩码或映射，用户表示回退。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/organized.h#L129)中的 `const auto& idx : *indices_`、`idx<input_->size()` 核对批量边界。

**批量操作**　按列批量判断有限坐标并直接生成掩码。

**验收**　有索引时保留未选零值及重复点语义，核对后续投影校验。

## 本页定义

`search/include/pcl/search/impl/organized.hpp`

- [`template<typename PointT> int pcl::search::OrganizedNeighbor<PointT>::radiusSearch (const PointT &query, const double radius, Indices &k_indices, std::vector<float> &k_sqr_distances, unsigned int max_nn) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/organized.hpp#L48)，代表函数。
- [`template<typename PointT> int pcl::search::OrganizedNeighbor<PointT>::nearestKSearch (const PointT &query, int k, Indices &k_indices, std::vector<float> &k_sqr_distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/organized.hpp#L113)，代表函数。

`search/include/pcl/search/organized.h`

- [`bool pcl::search::OrganizedNeighbor::setInputCloud (const PointCloudConstPtr& cloud, const IndicesConstPtr &indices = IndicesConstPtr ()) override`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/organized.h#L129)，代表函数。
