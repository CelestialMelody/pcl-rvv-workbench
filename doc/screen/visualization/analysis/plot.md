# 绘图的直方图统计

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

图形对象建立之前先在主存对样本进行统计。

以相同的边界和箱数对照箱中心与每个计数。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `visualization::PCLPlotter::computeHistogram`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/pcl_plotter.cpp#L579) · 推荐优化

极值扫描和箱定位均可在更新冲突发生前批量执行。

源码中的主要遍历范围为 `i < data.size()`、`i < nbins`、`data`。

**批量操作**　并行求有限极值、生成箱中心并量化样本。

**验收**　首元素参与初始化，保留常值范围宽度一、上端落最后一箱和重复增量。

## 本页定义

`visualization/src/pcl_plotter.cpp`

- [`void pcl::visualization::PCLPlotter::computeHistogram ( std::vector<double> const &data, int const nbins, std::vector<std::pair<double, double> > &histogram)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/pcl_plotter.cpp#L579)，代表函数。
