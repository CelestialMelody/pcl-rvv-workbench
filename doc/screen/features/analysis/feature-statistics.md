# 特征筛选与多尺度统计

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

每个尺度的数据就绪后再按分量或点号并行，保留原有尺度顺序。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `StatisticalMultiscaleInterestRegionExtraction::computeF`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/statistical_multiscale_interest_region_extraction.hpp#L138) · 推荐优化

搜索、投票或变换给定输入后，数值数组上的独立计算仍可分块，终值按普通次序核对。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/statistical_multiscale_interest_region_extraction.hpp#L138)中的 `scale_i < scale_values_.size()`、`point_i < input_->size()`、`point_j < input_->size()` 核对批量边界。

数学调用先保留原精度。

若逐项调用主导，再核对实际自变量范围、特殊值、目标向量映射和误差，能保持下游判定才替换，否则只做外围运算。

**批量操作**　按测地距离矩阵行计算核贡献并累计点密度。

**验收**　分离核指数和随后的加权统计，核对零距离、极小权重和每层 F。

## 本页定义

`features/include/pcl/features/impl/statistical_multiscale_interest_region_extraction.hpp`

- [`template <typename PointT> void pcl::StatisticalMultiscaleInterestRegionExtraction<PointT>::computeF ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/statistical_multiscale_interest_region_extraction.hpp#L138)，代表函数。
