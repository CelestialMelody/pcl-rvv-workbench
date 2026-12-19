# 区域点对统计

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `PPFRGBRegionEstimation::computeFeature`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/ppfrgb.hpp#L122) · 暂缓优化

半径搜索后同一中心的邻居已固定，区别于全点对输出，这里只累加非自身且成功的点对。

**批量操作**　按有效点对掩码累计七个特征分量。

**相关计算**　[`computeRGBPairFeatures`](pairs.md#computergbpairfeatures)。

**复筛**　统计成功比例与七项归约的成本，分母保留完整邻居数，逐项对照零邻居、失败日志和 alpha_m，仍有独立收益才试，否则只做共享助手。

## 本页定义

`features/include/pcl/features/impl/ppfrgb.hpp`

- [`template <typename PointInT, typename PointNT, typename PointOutT> void pcl::PPFRGBRegionEstimation<PointInT, PointNT, PointOutT>::computeFeature (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/ppfrgb.hpp#L122)，代表函数。
