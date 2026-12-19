# 不做优化

本组共 63 个函数定义

[模块总览](report.md) · [逐文件覆盖](coverage.md)

## 2d/include/pcl/2d/convolution.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::Vector2fMap pcl::PointXYZIEdge::getVector2fMap()` | [`2d/include/pcl/2d/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/convolution.h#L50) | — | 宏展开后只提供单个点的固定分量或 Eigen 映射。 |
| `pcl::Vector2fMapConst pcl::PointXYZIEdge::getVector2fMap() const` | [`2d/include/pcl/2d/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/convolution.h#L50) | — | 宏展开后只提供单个点的固定分量或 Eigen 映射。 |
| `pcl::Vector3fMap pcl::PointXYZIEdge::getVector3fMap()` | [`2d/include/pcl/2d/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/convolution.h#L50) | — | 宏展开后只提供单个点的固定分量或 Eigen 映射。 |
| `pcl::Vector3fMapConst pcl::PointXYZIEdge::getVector3fMap() const` | [`2d/include/pcl/2d/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/convolution.h#L50) | — | 宏展开后只提供单个点的固定分量或 Eigen 映射。 |
| `pcl::Vector4fMap pcl::PointXYZIEdge::getVector4fMap()` | [`2d/include/pcl/2d/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/convolution.h#L50) | — | 宏展开后只提供单个点的固定分量或 Eigen 映射。 |
| `pcl::Vector4fMapConst pcl::PointXYZIEdge::getVector4fMap() const` | [`2d/include/pcl/2d/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/convolution.h#L50) | — | 宏展开后只提供单个点的固定分量或 Eigen 映射。 |
| `pcl::Array3fMap pcl::PointXYZIEdge::getArray3fMap()` | [`2d/include/pcl/2d/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/convolution.h#L50) | — | 宏展开后只提供单个点的固定分量或 Eigen 映射。 |
| `pcl::Array3fMapConst pcl::PointXYZIEdge::getArray3fMap() const` | [`2d/include/pcl/2d/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/convolution.h#L50) | — | 宏展开后只提供单个点的固定分量或 Eigen 映射。 |
| `pcl::Array4fMap pcl::PointXYZIEdge::getArray4fMap()` | [`2d/include/pcl/2d/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/convolution.h#L50) | — | 宏展开后只提供单个点的固定分量或 Eigen 映射。 |
| `pcl::Array4fMapConst pcl::PointXYZIEdge::getArray4fMap() const` | [`2d/include/pcl/2d/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/convolution.h#L50) | — | 宏展开后只提供单个点的固定分量或 Eigen 映射。 |
| `pcl::Convolution::Convolution()` | [`2d/include/pcl/2d/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/convolution.h#L104) | — | 仅更新 `boundary_options_`，无逐项遍历。 |
| `inline void pcl::Convolution::setKernel(const pcl::PointCloud<PointT>& kernel)` | [`2d/include/pcl/2d/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/convolution.h#L109) | — | 仅更新 `kernel_`，无逐项遍历。 |
| `inline void pcl::Convolution::setBoundaryOptions(BOUNDARY_OPTIONS_ENUM boundary_options)` | [`2d/include/pcl/2d/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/convolution.h#L119) | — | 仅更新 `boundary_options_`，无逐项遍历。 |
| `void pcl::Convolution::applyFilter(pcl::PointCloud<PointT>&) override` | [`2d/include/pcl/2d/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/convolution.h#L134) | — | 函数体为空，仅保留接口或初始化列表。 |
| `const pcl::PointXYZIEdge& pcl::common::operator+=(pcl::PointXYZIEdge&, const pcl::PointXYZIEdge&)` | [`2d/include/pcl/2d/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/convolution.h#L146) | — | 注册宏逐字段处理单个点，点序列和写回位置由调用者决定。 |
| `const pcl::PointXYZIEdge& pcl::common::operator+=(pcl::PointXYZIEdge&, const float&)` | [`2d/include/pcl/2d/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/convolution.h#L146) | — | 注册宏逐字段处理单个点，点序列和写回位置由调用者决定。 |
| `const pcl::PointXYZIEdge pcl::common::operator+(const pcl::PointXYZIEdge&, const pcl::PointXYZIEdge&)` | [`2d/include/pcl/2d/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/convolution.h#L146) | — | 注册宏逐字段处理单个点，点序列和写回位置由调用者决定。 |
| `const pcl::PointXYZIEdge pcl::common::operator+(const float&, const pcl::PointXYZIEdge&)` | [`2d/include/pcl/2d/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/convolution.h#L146) | — | 注册宏逐字段处理单个点，点序列和写回位置由调用者决定。 |
| `const pcl::PointXYZIEdge pcl::common::operator+(const pcl::PointXYZIEdge&, const float&)` | [`2d/include/pcl/2d/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/convolution.h#L146) | — | 注册宏逐字段处理单个点，点序列和写回位置由调用者决定。 |
| `const pcl::PointXYZIEdge& pcl::common::operator*=(pcl::PointXYZIEdge&, const float&)` | [`2d/include/pcl/2d/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/convolution.h#L146) | — | 注册宏逐字段处理单个点，点序列和写回位置由调用者决定。 |
| `const pcl::PointXYZIEdge pcl::common::operator*(const float&, const pcl::PointXYZIEdge&)` | [`2d/include/pcl/2d/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/convolution.h#L146) | — | 注册宏逐字段处理单个点，点序列和写回位置由调用者决定。 |
| `const pcl::PointXYZIEdge pcl::common::operator*(const pcl::PointXYZIEdge&, const float&)` | [`2d/include/pcl/2d/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/convolution.h#L146) | — | 注册宏逐字段处理单个点，点序列和写回位置由调用者决定。 |
| `const pcl::PointXYZIEdge& pcl::common::operator-=(pcl::PointXYZIEdge&, const pcl::PointXYZIEdge&)` | [`2d/include/pcl/2d/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/convolution.h#L146) | — | 注册宏逐字段处理单个点，点序列和写回位置由调用者决定。 |
| `const pcl::PointXYZIEdge& pcl::common::operator-=(pcl::PointXYZIEdge&, const float&)` | [`2d/include/pcl/2d/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/convolution.h#L146) | — | 注册宏逐字段处理单个点，点序列和写回位置由调用者决定。 |
| `const pcl::PointXYZIEdge pcl::common::operator-(const pcl::PointXYZIEdge&, const pcl::PointXYZIEdge&)` | [`2d/include/pcl/2d/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/convolution.h#L146) | — | 注册宏逐字段处理单个点，点序列和写回位置由调用者决定。 |
| `const pcl::PointXYZIEdge pcl::common::operator-(const float&, const pcl::PointXYZIEdge&)` | [`2d/include/pcl/2d/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/convolution.h#L146) | — | 注册宏逐字段处理单个点，点序列和写回位置由调用者决定。 |
| `const pcl::PointXYZIEdge pcl::common::operator-(const pcl::PointXYZIEdge&, const float&)` | [`2d/include/pcl/2d/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/convolution.h#L146) | — | 注册宏逐字段处理单个点，点序列和写回位置由调用者决定。 |
| `const pcl::PointXYZIEdge& pcl::common::operator/=(pcl::PointXYZIEdge&, const float&)` | [`2d/include/pcl/2d/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/convolution.h#L146) | — | 注册宏逐字段处理单个点，点序列和写回位置由调用者决定。 |
| `const pcl::PointXYZIEdge pcl::common::operator/(const float&, const pcl::PointXYZIEdge&)` | [`2d/include/pcl/2d/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/convolution.h#L146) | — | 注册宏逐字段处理单个点，点序列和写回位置由调用者决定。 |
| `const pcl::PointXYZIEdge pcl::common::operator/(const pcl::PointXYZIEdge&, const float&)` | [`2d/include/pcl/2d/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/convolution.h#L146) | — | 注册宏逐字段处理单个点，点序列和写回位置由调用者决定。 |

## 2d/include/pcl/2d/edge.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::Edge::Edge()` | [`2d/include/pcl/2d/edge.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/edge.h#L128) | — | 函数体为空，仅保留接口或初始化列表。 |
| `void pcl::Edge::setOutputType(OUTPUT_TYPE output_type)` | [`2d/include/pcl/2d/edge.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/edge.h#L133) | — | 仅更新 `output_type_`，无逐项遍历。 |
| `void pcl::Edge::setHysteresisThresholdLow(float threshold)` | [`2d/include/pcl/2d/edge.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/edge.h#L139) | — | 仅更新 `hysteresis_threshold_low_`，无逐项遍历。 |
| `void pcl::Edge::setHysteresisThresholdHigh(float threshold)` | [`2d/include/pcl/2d/edge.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/edge.h#L145) | — | 仅更新 `hysteresis_threshold_high_`，无逐项遍历。 |
| `void pcl::Edge::applyFilter(pcl::PointCloud<PointOutT>& )` | [`2d/include/pcl/2d/edge.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/edge.h#L287) | — | 函数体为空，仅保留接口或初始化列表。 |
| `void pcl::Edge::setInputCloud(PointCloudInPtr input)` | [`2d/include/pcl/2d/edge.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/edge.h#L294) | — | 仅更新 `input_`，无逐项遍历。 |

## 2d/include/pcl/2d/impl/edge.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointInT, typename PointOutT> void pcl::Edge<PointInT, PointOutT>::cannyTraceEdge( int rowOffset, int colOffset, int row, int col, pcl::PointCloud<PointXYZI>& maxima)` | [`2d/include/pcl/2d/impl/edge.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L201) | — | 沿已确认的边递归标记，标记会改变随后邻接检查的结果。 |
| `template <typename PointInT, typename PointOutT> void pcl::Edge<PointInT, PointOutT>::detectEdgeLoG(const float kernel_sigma, const float kernel_size, pcl::PointCloud<PointOutT>& output)` | [`2d/include/pcl/2d/impl/edge.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L447) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## 2d/include/pcl/2d/impl/kernel.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> void pcl::kernel<PointT>::fetchKernel(pcl::PointCloud<PointT>& kernel)` | [`2d/include/pcl/2d/impl/kernel.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/kernel.hpp#L45) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <typename PointT> void pcl::kernel<PointT>::sobelKernelX(pcl::PointCloud<PointT>& kernel)` | [`2d/include/pcl/2d/impl/kernel.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/kernel.hpp#L148) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename PointT> void pcl::kernel<PointT>::prewittKernelX(pcl::PointCloud<PointT>& kernel)` | [`2d/include/pcl/2d/impl/kernel.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/kernel.hpp#L166) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename PointT> void pcl::kernel<PointT>::robertsKernelX(pcl::PointCloud<PointT>& kernel)` | [`2d/include/pcl/2d/impl/kernel.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/kernel.hpp#L184) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename PointT> void pcl::kernel<PointT>::sobelKernelY(pcl::PointCloud<PointT>& kernel)` | [`2d/include/pcl/2d/impl/kernel.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/kernel.hpp#L197) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename PointT> void pcl::kernel<PointT>::prewittKernelY(pcl::PointCloud<PointT>& kernel)` | [`2d/include/pcl/2d/impl/kernel.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/kernel.hpp#L215) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename PointT> void pcl::kernel<PointT>::robertsKernelY(pcl::PointCloud<PointT>& kernel)` | [`2d/include/pcl/2d/impl/kernel.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/kernel.hpp#L233) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename PointT> void pcl::kernel<PointT>::derivativeXCentralKernel(pcl::PointCloud<PointT>& kernel)` | [`2d/include/pcl/2d/impl/kernel.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/kernel.hpp#L246) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename PointT> void pcl::kernel<PointT>::derivativeXForwardKernel(pcl::PointCloud<PointT>& kernel)` | [`2d/include/pcl/2d/impl/kernel.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/kernel.hpp#L258) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename PointT> void pcl::kernel<PointT>::derivativeXBackwardKernel(pcl::PointCloud<PointT>& kernel)` | [`2d/include/pcl/2d/impl/kernel.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/kernel.hpp#L270) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename PointT> void pcl::kernel<PointT>::derivativeYCentralKernel(pcl::PointCloud<PointT>& kernel)` | [`2d/include/pcl/2d/impl/kernel.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/kernel.hpp#L282) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename PointT> void pcl::kernel<PointT>::derivativeYForwardKernel(pcl::PointCloud<PointT>& kernel)` | [`2d/include/pcl/2d/impl/kernel.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/kernel.hpp#L294) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename PointT> void pcl::kernel<PointT>::derivativeYBackwardKernel(pcl::PointCloud<PointT>& kernel)` | [`2d/include/pcl/2d/impl/kernel.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/kernel.hpp#L306) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename PointT> void pcl::kernel<PointT>::setKernelType(KERNEL_ENUM kernel_type)` | [`2d/include/pcl/2d/impl/kernel.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/kernel.hpp#L318) | — | 仅更新 `kernel_type_`，无逐项遍历。 |
| `template <typename PointT> void pcl::kernel<PointT>::setKernelSize(int kernel_size)` | [`2d/include/pcl/2d/impl/kernel.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/kernel.hpp#L325) | — | 仅更新 `kernel_size_`，无逐项遍历。 |
| `template <typename PointT> void pcl::kernel<PointT>::setKernelSigma(float kernel_sigma)` | [`2d/include/pcl/2d/impl/kernel.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/kernel.hpp#L332) | — | 仅更新 `sigma_`，无逐项遍历。 |

## 2d/include/pcl/2d/impl/morphology.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> void pcl::Morphology<PointT>::openingBinary(pcl::PointCloud<PointT>& output)` | [`2d/include/pcl/2d/impl/morphology.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L142) | — | 本层调用 `intermediate_output`，没有独立的批量读写。 |
| `template <typename PointT> void pcl::Morphology<PointT>::closingBinary(pcl::PointCloud<PointT>& output)` | [`2d/include/pcl/2d/impl/morphology.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L153) | — | 本层调用 `intermediate_output`，没有独立的批量读写。 |
| `template <typename PointT> void pcl::Morphology<PointT>::openingGray(pcl::PointCloud<PointT>& output)` | [`2d/include/pcl/2d/impl/morphology.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L248) | — | 本层调用 `intermediate_output`，没有独立的批量读写。 |
| `template <typename PointT> void pcl::Morphology<PointT>::closingGray(pcl::PointCloud<PointT>& output)` | [`2d/include/pcl/2d/impl/morphology.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L258) | — | 本层调用 `intermediate_output`，没有独立的批量读写。 |
| `template <typename PointT> void pcl::Morphology<PointT>::structuringElementRectangle(pcl::PointCloud<PointT>& kernel, const int height, const int width)` | [`2d/include/pcl/2d/impl/morphology.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L348) | — | 只把同一强度写入整块结构元素，收益等同常量填充。 |
| `template <typename PointT> void pcl::Morphology<PointT>::setStructuringElement(const PointCloudInPtr& structuring_element)` | [`2d/include/pcl/2d/impl/morphology.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L361) | — | 仅更新 `structuring_element_`，无逐项遍历。 |

## 2d/include/pcl/2d/kernel.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::kernel::kernel()` | [`2d/include/pcl/2d/kernel.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/kernel.h#L70) | — | 函数体为空，仅保留接口或初始化列表。 |

## 2d/include/pcl/2d/keypoint.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::Keypoint::Keypoint() = default` | [`2d/include/pcl/2d/keypoint.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/keypoint.h#L55) | — | 显式默认定义，未提供自有计算体。 |

## 2d/include/pcl/2d/morphology.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::Morphology::Morphology() = default` | [`2d/include/pcl/2d/morphology.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/morphology.h#L55) | — | 显式默认定义，未提供自有计算体。 |
