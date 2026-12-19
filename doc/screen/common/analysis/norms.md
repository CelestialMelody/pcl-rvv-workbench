# 描述子距离与标量统计

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

以数组长度为批量上界，按原精度做有序归约，先验证尾段和特殊值。

对照全零、同值、极端差值、非有限值和非整批维度下的分数与排序。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `getMeanStd`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L123) · 推荐优化

两路统计共享连续输入，可减少标量乘加。

源码中的遍历范围为 `values`。

**批量操作**　同批累加值与平方和。

**验收**　区分空和单元素处理，保留平方所用精度及样本方差分母。

## `L1_Norm`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L87) · 推荐优化

两端同维数组连续，绝对值、平方、开方或极值可跨维计算。

源码中的遍历范围为 `i < dim`。

**批量操作**　逐维计算差值或加权差再归约。

**验收**　保留各公式的权重、开方位置以及最大值比较次序。

## `L2_Norm_SQR`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L97) · 推荐优化

两端同维数组连续，绝对值、平方、开方或极值可跨维计算。

源码中的遍历范围为 `i < dim`。

**批量操作**　逐维计算差值或加权差再归约。

**验收**　保留各公式的权重、开方位置以及最大值比较次序。

## `Linf_Norm`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L117) · 推荐优化

两端同维数组连续，绝对值、平方、开方或极值可跨维计算。

源码中的遍历范围为 `i < dim`。

**批量操作**　逐维计算差值或加权差再归约。

**验收**　保留各公式的权重、开方位置以及最大值比较次序。

## `JM_Norm`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L127) · 推荐优化

平方根可沿维度并行，末端标量函数只需保留一次。

源码中的遍历范围为 `i < dim`。

**批量操作**　成批开方并归约分量贡献。

**验收**　检查负输入及零和，保留最后开方或对数分支。

## `B_Norm`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L139) · 推荐优化

平方根可沿维度并行，末端标量函数只需保留一次。

源码中的遍历范围为 `i < dim`。

**批量操作**　成批开方并归约分量贡献。

**验收**　检查负输入及零和，保留最后开方或对数分支。

## `Sublinear_Norm`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L156) · 推荐优化

两端同维数组连续，绝对值、平方、开方或极值可跨维计算。

源码中的遍历范围为 `i < dim`。

**批量操作**　逐维计算差值或加权差再归约。

**验收**　保留各公式的权重、开方位置以及最大值比较次序。

## `CS_Norm`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L168) · 推荐优化

同一维的和与差可共用输入，跳过无效除法。

源码中的遍历范围为 `i < dim`。

**批量操作**　用非零和掩码并行求平方差比值。

**验收**　两分量互为相反数时贡献为零。

## `Div_Norm`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L182) · 暂缓优化

逐维 log 可能主导时间且未发现目标向量映射。

源码中的遍历范围为 `i < dim`。

**批量操作**　掩码计算正比值并对数加权。

**复筛**　查目标 log 映射或在实际正比值区间逐点验证向量公式的误差、异常和排名稳定性。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `PF_Norm`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L196) · 推荐优化

两端同维数组连续，绝对值、平方、开方或极值可跨维计算。

源码中的遍历范围为 `i < dim`。

**批量操作**　逐维计算差值或加权差再归约。

**验收**　保留各公式的权重、开方位置以及最大值比较次序。

## `K_Norm`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L207) · 推荐优化

两端同维数组连续，绝对值、平方、开方或极值可跨维计算。

源码中的遍历范围为 `i < dim`。

**批量操作**　逐维计算差值或加权差再归约。

**验收**　保留各公式的权重、开方位置以及最大值比较次序。

## `KL_Norm`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L218) · 暂缓优化

逐维 log 可能主导时间且未发现目标向量映射。

源码中的遍历范围为 `i < dim`。

**批量操作**　掩码计算正比值并对数加权。

**复筛**　查目标 log 映射或在实际正比值区间逐点验证向量公式的误差、异常和排名稳定性。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `HIK_Norm`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L232) · 推荐优化

按维连续读取，最小值选择无需分支。

源码中的遍历范围为 `i < dim`。

**批量操作**　对两段直方图取逐维较小值并求和。

**验收**　保留 std::min 对相等值和 NaN 的参数次序。

## `getMeanStdDev`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/common.cpp#L74) · 推荐优化

两路统计共享连续输入，可减少标量乘加。

源码中的遍历范围为 `values`。

**批量操作**　同批累加值与平方和。

**验收**　区分空和单元素处理，保留平方所用精度及样本方差分母。

## `FeatureHistogram::getMeanValue`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/feature_histogram.cpp#L108) · 推荐优化

中间箱使用固定的三项权重，可同步求首个最大位置。

源码中的遍历范围为 `bin < histogram_.size() - 1`。

**批量操作**　并行平滑相邻三箱并定位峰值。

**验收**　两端用反射规则单算，验收返回的箱中心。

## `FeatureHistogram::getVariance`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/feature_histogram.cpp#L145) · 推荐优化

箱号可连续生成并与频数配对。

源码中的遍历范围为 `bin < number_of_bins_`。

**批量操作**　并行累加每箱加权偏差。

**验收**　核对空直方图及非均匀频数的方差。

## 本页定义

`common/include/pcl/common/impl/common.hpp`

- [`inline void pcl::getMeanStd (const std::vector<float> &values, double &mean, double &stddev)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L123)，代表函数。

`common/include/pcl/common/impl/norms.hpp`

- [`template <typename FloatVectorT> inline float pcl::L1_Norm (FloatVectorT a, FloatVectorT b, int dim)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L87)，代表函数。
- [`template <typename FloatVectorT> inline float pcl::L2_Norm_SQR (FloatVectorT a, FloatVectorT b, int dim)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L97)，代表函数。
- [`template <typename FloatVectorT> inline float pcl::L2_Norm (FloatVectorT a, FloatVectorT b, int dim)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L110)，平方和的开方入口。
- [`template <typename FloatVectorT> inline float pcl::Linf_Norm (FloatVectorT a, FloatVectorT b, int dim)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L117)，代表函数。
- [`template <typename FloatVectorT> inline float pcl::JM_Norm (FloatVectorT a, FloatVectorT b, int dim)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L127)，代表函数。
- [`template <typename FloatVectorT> inline float pcl::B_Norm (FloatVectorT a, FloatVectorT b, int dim)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L139)，代表函数。
- [`template <typename FloatVectorT> inline float pcl::Sublinear_Norm (FloatVectorT a, FloatVectorT b, int dim)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L156)，代表函数。
- [`template <typename FloatVectorT> inline float pcl::CS_Norm (FloatVectorT a, FloatVectorT b, int dim)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L168)，代表函数。
- [`template <typename FloatVectorT> inline float pcl::Div_Norm (FloatVectorT a, FloatVectorT b, int dim)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L182)，代表函数。
- [`template <typename FloatVectorT> inline float pcl::PF_Norm (FloatVectorT a, FloatVectorT b, int dim, float P1, float P2)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L196)，代表函数。
- [`template <typename FloatVectorT> inline float pcl::K_Norm (FloatVectorT a, FloatVectorT b, int dim, float P1, float P2)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L207)，代表函数。
- [`template <typename FloatVectorT> inline float pcl::KL_Norm (FloatVectorT a, FloatVectorT b, int dim)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L218)，代表函数。
- [`template <typename FloatVectorT> inline float pcl::HIK_Norm(FloatVectorT a, FloatVectorT b, int dim)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L232)，代表函数。

`common/src/common.cpp`

- [`void pcl::getMeanStdDev (const std::vector<float> &values, double &mean, double &stddev)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/common.cpp#L74)，代表函数。

`common/src/feature_histogram.cpp`

- [`float pcl::FeatureHistogram::getMeanValue ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/feature_histogram.cpp#L108)，代表函数。
- [`float pcl::FeatureHistogram::getVariance (float mean)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/feature_histogram.cpp#L145)，代表函数。
