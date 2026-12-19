# 边缘响应与细化

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

卷积结果由相同尺寸的强度平面提供，按线性下标对齐。

用水平、斜向、零梯度和恰落角度边界的图像核对幅度、方向和像素位置。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `Edge::detectEdgeSobel`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L47) · 推荐优化

两方向卷积结束后每个像素都有独立梯度，合并平方、开方和写回即可节省标量运算，方向角先保留原函数。

源码中的遍历范围为 `i < output.size()`。

**批量操作**　合并双向梯度分量写回与平方和开方。

**相关计算**　[`Convolution::filter`](stencil.md#convolutionfilter)。

**验收**　方向保留逐点 atan2，检查有符号零与各分量，计时包括两次卷积。

## `Edge::sobelMagnitudeDirection`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L84) · 推荐优化

两方向卷积结束后每个像素都有独立梯度，合并平方、开方和写回即可节省标量运算，方向角先保留原函数。

源码中的遍历范围为 `i < output.size()`。

**批量操作**　合并双向梯度分量写回与平方和开方。

**相关计算**　[`Convolution::filter`](stencil.md#convolutionfilter)。

**验收**　方向保留逐点 atan2，检查有符号零与各分量，计时包括两次卷积。

## `Edge::detectEdgePrewitt`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L125) · 推荐优化

两方向卷积结束后每个像素都有独立梯度，合并平方、开方和写回即可节省标量运算，方向角先保留原函数。

源码中的遍历范围为 `i < output.size()`。

**批量操作**　合并双向梯度分量写回与平方和开方。

**相关计算**　[`Convolution::filter`](stencil.md#convolutionfilter)。

**验收**　方向保留逐点 atan2，检查有符号零与各分量，计时包括两次卷积。

## `Edge::detectEdgeRoberts`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L163) · 推荐优化

两方向卷积结束后每个像素都有独立梯度，合并平方、开方和写回即可节省标量运算，方向角先保留原函数。

源码中的遍历范围为 `i < output.size()`。

**批量操作**　合并双向梯度分量写回与平方和开方。

**相关计算**　[`Convolution::filter`](stencil.md#convolutionfilter)。

**验收**　方向保留逐点 atan2，检查有符号零与各分量，计时包括两次卷积。

## `Edge::discretizeAngles`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L227) · 推荐优化

各像素只更新自身方向，可用比较掩码取代多级跳转。

源码中的主要遍历范围为 `i < height`、`j < width`。

**批量操作**　按方向区间并行量化角度。

**验收**　检查正负 22.5、67.5、112.5、157.5 度处严格与非严格比较。

## `Edge::suppressNonMaxima`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L253) · 推荐优化

相邻内区窗口读相同的三行，方向决定比较对象。

源码中的主要遍历范围为 `maxima`、`i < height - 1`、`j < width - 1`。

**批量操作**　按方向选邻点并抑制非极大值。

**验收**　先按低阈值屏蔽，平顶按原来的大于等于规则处理，边框单查。

## `Edge::detectEdgeCanny`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L309) · 推荐优化

递归跟踪结束后标记已固定，整幅二值输出可成批写回。

源码中的主要遍历范围为 `i < height`、`j < width`、`i < input_->size()`。

**批量操作**　把跟踪后的极大值标记映射成边缘图。

**相关计算**　[`Convolution::filter`](stencil.md#convolutionfilter)、[`Edge::detectEdgeSobel`](edge.md#edgedetectedgesobel)、[`Edge::discretizeAngles`](edge.md#edgediscretizeangles)、[`Edge::suppressNonMaxima`](edge.md#edgesuppressnonmaxima)。

**验收**　平滑和求导沿用原调用，递归改写邻居不并行，最终只将 float 最大值映为 255。

## `Edge::canny`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L373) · 推荐优化

递归跟踪结束后标记已固定，整幅二值输出可成批写回。

源码中的主要遍历范围为 `i < height`、`j < width`。

**批量操作**　把跟踪后的极大值标记映射成边缘图。

**相关计算**　[`Convolution::filter`](stencil.md#convolutionfilter)、[`Edge::sobelMagnitudeDirection`](edge.md#edgesobelmagnitudedirection)、[`Edge::discretizeAngles`](edge.md#edgediscretizeangles)、[`Edge::suppressNonMaxima`](edge.md#edgesuppressnonmaxima)。

**验收**　平滑和求导沿用原调用，递归改写邻居不并行，最终只将 float 最大值映为 255。

## 本页定义

`2d/include/pcl/2d/impl/edge.hpp`

- [`template <typename PointInT, typename PointOutT> void pcl::Edge<PointInT, PointOutT>::detectEdgeSobel(pcl::PointCloud<PointOutT>& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L47)，代表函数。
- [`template <typename PointInT, typename PointOutT> void pcl::Edge<PointInT, PointOutT>::sobelMagnitudeDirection( const pcl::PointCloud<PointInT>& input_x, const pcl::PointCloud<PointInT>& input_y, pcl::PointCloud<PointOutT>& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L84)，代表函数。
- [`template <typename PointInT, typename PointOutT> void pcl::Edge<PointInT, PointOutT>::detectEdgePrewitt(pcl::PointCloud<PointOutT>& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L125)，代表函数。
- [`template <typename PointInT, typename PointOutT> void pcl::Edge<PointInT, PointOutT>::detectEdgeRoberts(pcl::PointCloud<PointOutT>& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L163)，代表函数。
- [`template <typename PointInT, typename PointOutT> void pcl::Edge<PointInT, PointOutT>::discretizeAngles(pcl::PointCloud<PointOutT>& thet)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L227)，代表函数。
- [`template <typename PointInT, typename PointOutT> void pcl::Edge<PointInT, PointOutT>::suppressNonMaxima( const pcl::PointCloud<PointXYZIEdge>& edges, pcl::PointCloud<PointXYZI>& maxima, float tLow)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L253)，代表函数。
- [`template <typename PointInT, typename PointOutT> void pcl::Edge<PointInT, PointOutT>::detectEdgeCanny(pcl::PointCloud<PointOutT>& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L309)，代表函数。
- [`template <typename PointInT, typename PointOutT> void pcl::Edge<PointInT, PointOutT>::canny(const pcl::PointCloud<PointInT>& input_x, const pcl::PointCloud<PointInT>& input_y, pcl::PointCloud<PointOutT>& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L373)，代表函数。
