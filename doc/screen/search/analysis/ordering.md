# 近邻结果重排

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `search::Search::sortResults`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/search.hpp#L192) · 推荐优化

半径查询要求有序结果时先构造顺序号，按距离排序后置换表不再改变，可批量读下标并连续写出。

**批量操作**　按排序给出的置换批量聚集下标。

**验收**　以 BruteForce、OrganizedNeighbor 和 Octree 的有序查询对照同距项与重复号，保留第二次距离排序，分开量排序和重排。

## 本页定义

`search/include/pcl/search/impl/search.hpp`

- [`template <typename PointT> void pcl::search::Search<PointT>::sortResults ( Indices& indices, std::vector<float>& distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/search/include/pcl/search/impl/search.hpp#L192)，代表函数。
