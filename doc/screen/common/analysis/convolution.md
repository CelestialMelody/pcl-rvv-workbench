# 高斯核构造与分离卷积

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

先区分共享核的生成与各行、各列的卷积，另核对字段访问器是否可重排。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `GaussianKernel::convolveRows(PointT, field_accessor)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/gaussian.hpp#L48) · 暂缓优化

std::function 可能有状态或依赖调用次序。

源码中的主要遍历范围为 `j < input.height`、`i < radius`、`i < input.width - radius`、`k >= 0`、`i < input.width`。

**批量操作**　对固定只读访问器按列并行卷积。

**复筛**　查现有调用能否识别无副作用的固定字段读取且允许跨列重排。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `GaussianKernel::convolveCols(PointT, field_accessor)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/gaussian.hpp#L81) · 暂缓优化

std::function 可能有状态或依赖调用次序。

源码中的主要遍历范围为 `i < input.width`、`j < radius`、`j < input.height - radius`、`k >= 0`、`j < input.height`。

**批量操作**　对固定只读访问器按列并行卷积。

**复筛**　查现有调用能否识别无副作用的固定字段读取且允许跨列重排。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `GaussianKernel::compute(float sigma, Eigen::VectorXf &kernel, unsigned kernel_width) const`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/gaussian.cpp#L41) · 暂缓优化

生成长度和提前截断决定可利用批量。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/gaussian.cpp#L41)中的 `i < 0`、`std::fabs(kernel[i]/max_gauss) < factor`、`i < g_width` 核对批量边界。

**批量操作**　批算高斯样本及归一化。

**复筛**　记录实际截断长度，长核且指数可批算则做，短核则停。

## `GaussianKernel::compute(derivative)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/gaussian.cpp#L76) · 暂缓优化

生成长度和提前截断决定可利用批量。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/gaussian.cpp#L76)中的 `i < 0`、`std::fabs(derivative[i]/max_deriv) < factor`、`std::fabs(kernel[i]/max_gauss) < factor`、`i < g_width` 核对批量边界。

**批量操作**　批算高斯样本及归一化。

**复筛**　记录实际截断长度，长核且指数可批算则做，短核则停。

## `GaussianKernel::convolveRows(PointCloud<float>)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/gaussian.cpp#L134) · 推荐优化

每个核位置的系数可跨列广播，避免为每个中心重复控制内层循环。

源码中的主要遍历范围为 `j < unaliased_input->height`、`i < radius`、`i < unaliased_input->width - radius`、`k >= 0`、`i < unaliased_input->width`。

**批量操作**　对多个中心同步累计一维核乘积。

**验收**　保持核方向和累加顺序，检查输入别名保护以及边缘写入。

## `GaussianKernel::convolveCols(PointCloud<float>)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/gaussian.cpp#L176) · 推荐优化

每个核位置的系数可跨列广播，避免为每个中心重复控制内层循环。

源码中的主要遍历范围为 `i < unaliased_input->width`、`j < radius`、`j < unaliased_input->height - radius`、`k >= 0`、`j < unaliased_input->height`。

**批量操作**　对多个中心同步累计一维核乘积。

**验收**　保持核方向和累加顺序，检查输入别名保护以及边缘写入。

## 本页定义

`common/include/pcl/common/impl/gaussian.hpp`

- [`template <typename PointT> void pcl::GaussianKernel::convolveRows(const pcl::PointCloud<PointT> &input, std::function <float (const PointT& p)> field_accessor, const Eigen::VectorXf& kernel, pcl::PointCloud<float> &output) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/gaussian.hpp#L48)，代表函数。
- [`template <typename PointT> void pcl::GaussianKernel::convolveCols(const pcl::PointCloud<PointT> &input, std::function <float (const PointT& p)> field_accessor, const Eigen::VectorXf& kernel, pcl::PointCloud<float> &output) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/gaussian.hpp#L81)，代表函数。

`common/src/gaussian.cpp`

- [`void pcl::GaussianKernel::compute (float sigma, Eigen::VectorXf &kernel, unsigned kernel_width) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/gaussian.cpp#L41)，代表函数。
- [`void pcl::GaussianKernel::compute (float sigma, Eigen::VectorXf &kernel, Eigen::VectorXf &derivative, unsigned kernel_width) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/gaussian.cpp#L76)，代表函数。
- [`void pcl::GaussianKernel::convolveRows (const pcl::PointCloud<float>& input, const Eigen::VectorXf& kernel, pcl::PointCloud<float>& output) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/gaussian.cpp#L134)，代表函数。
- [`void pcl::GaussianKernel::convolveCols (const pcl::PointCloud<float>& input, const Eigen::VectorXf& kernel, pcl::PointCloud<float>& output) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/gaussian.cpp#L176)，代表函数。
