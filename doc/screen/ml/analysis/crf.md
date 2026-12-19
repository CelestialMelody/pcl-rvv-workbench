# 稠密条件随机场

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

以 N 个位置和每位置 M 个标签组织一轮推断，先固定本次输入再计算下一轮。

核对小标签数、松弛系数、同分标签、极端势值和完整推断结果。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `DenseCrf::addPairwiseGaussian`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/densecrf.cpp#L86) · 推荐优化

各点使用同一组尺度系数，三维或六维输出可以分段写。

源码中的遍历范围为 `i < data_.size()`。

**批量操作**　批量按轴缩放并交错写入特征。

**验收**　保留各通道除法与格点初始化，检查零尺度和通道顺序。

## `DenseCrf::addPairwiseBilateral`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/densecrf.cpp#L104) · 推荐优化

各点使用同一组尺度系数，三维或六维输出可以分段写。

源码中的遍历范围为 `i < color_.size()`。

**批量操作**　批量按轴缩放并交错写入特征。

**验收**　保留各通道除法与格点初始化，检查零尺度和通道顺序。

## `DenseCrf::addPairwiseNormals`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/densecrf.cpp#L126) · 推荐优化

各点使用同一组尺度系数，三维或六维输出可以分段写。

源码中的遍历范围为 `i < coord.size()`。

**批量操作**　批量按轴缩放并交错写入特征。

**验收**　保留各通道除法与格点初始化，检查零尺度和通道顺序。

## `DenseCrf::mapInference`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/densecrf.cpp#L190) · 推荐优化

迭代完成后概率阵列固定，可同时更新分值和下标。

源码中的主要遍历范围为 `i < n_iterations`、`i < N_`、`j < M_`。

**批量操作**　推断后跨位置取最大概率标签。

**相关计算**　[`DenseCrf::expAndNormalize`](crf.md#densecrfexpandnormalize)、[`DenseCrf::runInference`](crf.md#densecrfruninference)。

**验收**　严格变大才换标签，同分保留首个。

## `DenseCrf::expAndNormalize`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/densecrf.cpp#L233) · 推荐优化

连续响应或标签可在当前模型固定后按块处理，保持普通精度、分支及归约次序。

源码中的主要遍历范围为 `i < N_`、`j < M_`。

**批量操作**　同一批位置按标签求最大值、归一并松弛更新。

**验收**　减最大值后保留标量 exp，维持逐行求和次序和 relax 等于一分支，临时容量沿用合法输入范围。

## `DenseCrf::runInference`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/densecrf.cpp#L265) · 推荐优化

进入逐势更新前存在独立全数组取负。

源码中的主要遍历范围为 `i < unary_.size()`、`pairwise_potential_`。

**批量操作**　成批生成下一轮的一元项初值。

**相关计算**　[`PairwisePotential::compute`](crf.md#pairwisepotentialcompute)、[`DenseCrf::expAndNormalize`](crf.md#densecrfexpandnormalize)。

**验收**　势函数调用按原顺序，归一化交给共享实现。

## `PairwisePotential::PairwisePotential`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/pairwise_potential.cpp#L42) · 推荐优化

格点计算结束后缩放项和输出彼此独立。

源码中的遍历范围为 `i < N`。

**批量操作**　按点批量求归一倒数或累加加权消息。

**相关计算**　[`Permutohedral::compute`](crf.md#permutohedralcompute)。

**验收**　保留稳定常量、维度及原有 out 累加值。

## `PairwisePotential::compute`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/pairwise_potential.cpp#L113) · 推荐优化

格点计算结束后缩放项和输出彼此独立。

源码中的主要遍历范围为 `i < N_`、`j < value_size`。

**批量操作**　按点批量求归一倒数或累加加权消息。

**相关计算**　[`Permutohedral::compute`](crf.md#permutohedralcompute)。

**验收**　保留稳定常量、维度及原有 out 累加值。

## `Permutohedral::compute`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/permutohedral.cpp#L258) · 推荐优化

模糊阶段新旧缓冲分开，按维完成后才交换。

源码中的主要遍历范围为 `i < in_size`、`j <= d_`、`k < value_size`、`i < M_`、`i < out_size`。

**批量操作**　跨格点并行模糊及按权重切片。

**验收**　散射同一格点的写入仍保序，检查输入输出偏移和缺邻格哨兵。

## `Permutohedral::computeOLD`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/permutohedral.cpp#L484) · 暂缓优化

格点索引会冲突，同一位置的连续通道可合批，但 value_size 可能很小。

遍历范围见 `i < (M_ + 2) * value_size`、`i < in_size`、`j <= d_`、`k < value_size`。

沿值维度并行做格点加权累积。

格点索引会冲突，同一位置的连续通道可合批，但 value_size 可能很小。

**批量操作**　沿值维度并行做格点加权累积。

**复筛**　统计 value_size 和格点取址时间。

通道够长且收益覆盖寻址则做，否则关闭。

对照项包括邻格缺失、输出归一化和通道次序。

## 本页定义

`ml/src/densecrf.cpp`

- [`void pcl::DenseCrf::addPairwiseGaussian(float sx, float sy, float sz, float w)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/densecrf.cpp#L86)，代表函数。
- [`void pcl::DenseCrf::addPairwiseBilateral( float sx, float sy, float sz, float sr, float sg, float sb, float w)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/densecrf.cpp#L104)，代表函数。
- [`void pcl::DenseCrf::addPairwiseNormals( std::vector<Eigen::Vector3i, Eigen::aligned_allocator<Eigen::Vector3i>>& coord, std::vector<Eigen::Vector3f, Eigen::aligned_allocator<Eigen::Vector3f>>& normals, float sx, float sy, float sz, float snx, float sny, float snz, float w)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/densecrf.cpp#L126)，代表函数。
- [`void pcl::DenseCrf::mapInference(int n_iterations, std::vector<int>& result, float relax)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/densecrf.cpp#L190)，代表函数。
- [`void pcl::DenseCrf::expAndNormalize(std::vector<float>& out, const std::vector<float>& in, float scale, float relax) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/densecrf.cpp#L233)，代表函数。
- [`void pcl::DenseCrf::runInference(float relax)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/densecrf.cpp#L265)，代表函数。

`ml/src/pairwise_potential.cpp`

- [`pcl::PairwisePotential::PairwisePotential(const std::vector<float>& feature, const int feature_dimension, const int N, const float w)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/pairwise_potential.cpp#L42)，代表函数。
- [`void pcl::PairwisePotential::compute(std::vector<float>& out, const std::vector<float>& in, std::vector<float>& tmp, int value_size) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/pairwise_potential.cpp#L113)，代表函数。

`ml/src/permutohedral.cpp`

- [`void pcl::Permutohedral::compute(std::vector<float>& out, const std::vector<float>& in, int value_size, int in_offset, int out_offset, int in_size, int out_size) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/permutohedral.cpp#L258)，代表函数。
- [`void pcl::Permutohedral::computeOLD(std::vector<float>& out, const std::vector<float>& in, int value_size, int in_offset, int out_offset, int in_size, int out_size) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/src/permutohedral.cpp#L484)，代表函数。
