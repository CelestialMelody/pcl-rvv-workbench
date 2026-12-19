# 下标补集与消息提取

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `ExtractIndices::applyFilterIndices`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/extract_indices.hpp#L117) · 暂缓优化

反选或请求移除表才需要补集，全集是连续整数，可用块内命中掩码代替逐号集合差。

**批量操作**　分块比较已排序下标与连续编号并压缩差集。

**复筛**　固定合法范围，核对重复号、反选、空表、移除表共享和顺序，比较直接跳过区间的普通实现与掩码法，后者有净收益才试，否则不做。

## `ExtractIndices<PCLPointCloud2>::applyFilter(消息)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/extract_indices.cpp#L44) · 推荐优化

非组织化输出可从原下标或有序差集批量读点，直接写出连续记录，组织化分支逐字段填值保留。

**批量操作**　按点步距批量聚集固定长度记录。

**验收**　检查等长直返、正反选、空集、重复号、点内填充、行宽与稠密标志，计入排序和分配。

## `ExtractIndices<PCLPointCloud2>::applyFilter(Indices)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/extract_indices.cpp#L146) · 暂缓优化

反选或请求移除表才需要补集，全集是连续整数，可用块内命中掩码代替逐号集合差。

**批量操作**　分块比较已排序下标与连续编号并压缩差集。

**复筛**　固定合法范围，核对重复号、反选、空表、移除表共享和顺序，比较直接跳过区间的普通实现与掩码法，后者有净收益才试，否则不做。

## 本页定义

`filters/include/pcl/filters/impl/extract_indices.hpp`

- [`template <typename PointT> void pcl::ExtractIndices<PointT>::applyFilterIndices (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/extract_indices.hpp#L117)，代表函数。

`filters/src/extract_indices.cpp`

- [`void pcl::ExtractIndices<pcl::PCLPointCloud2>::applyFilter (PCLPointCloud2 &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/extract_indices.cpp#L44)，代表函数。
- [`void pcl::ExtractIndices<pcl::PCLPointCloud2>::applyFilter (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/extract_indices.cpp#L146)，代表函数。
