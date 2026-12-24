# 边缘响应与细化

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

卷积结果由相同尺寸的强度平面提供，按线性下标对齐。

用水平、斜向、零梯度和恰落角度边界的图像核对幅度、方向和像素位置。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `Edge::detectEdgeSobel`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L47) · 推荐优化

两次卷积后，各像素可独立计算幅值和方向。合并读写能减少重复取数，逐点求角的代价需单独核对。

源码中的遍历范围为 `i < output.size()`。

**批量操作**　批量计算幅值和写回分量，另评估批量求角。

**相关计算**　[`Convolution::filter`](stencil.md#convolutionfilter)。

**验收**　按[幅值与方向对照](#怎样比较幅值计算和方向计算)逐项检查输出，计时包含本入口的两次卷积。

## `Edge::sobelMagnitudeDirection`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L84) · 推荐优化

两次卷积后，各像素可独立计算幅值和方向。合并读写能减少重复取数，逐点求角的代价需单独核对。

源码中的遍历范围为 `i < output.size()`。

**批量操作**　批量计算幅值和写回分量，另评估批量求角。

**相关计算**　[`Convolution::filter`](stencil.md#convolutionfilter)。

**验收**　按[幅值与方向对照](#怎样比较幅值计算和方向计算)逐项检查输出，计时包含本入口的两次卷积。

## `Edge::detectEdgePrewitt`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L125) · 推荐优化

两次卷积后，各像素可独立计算幅值和方向。合并读写能减少重复取数，逐点求角的代价需单独核对。

源码中的遍历范围为 `i < output.size()`。

**批量操作**　批量计算幅值和写回分量，另评估批量求角。

**相关计算**　[`Convolution::filter`](stencil.md#convolutionfilter)。

**验收**　按[幅值与方向对照](#怎样比较幅值计算和方向计算)逐项检查输出，计时包含本入口的两次卷积。

## `Edge::detectEdgeRoberts`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L163) · 推荐优化

两次卷积后，各像素可独立计算幅值和方向。合并读写能减少重复取数，逐点求角的代价需单独核对。

源码中的遍历范围为 `i < output.size()`。

**批量操作**　批量计算幅值和写回分量，另评估批量求角。

**相关计算**　[`Convolution::filter`](stencil.md#convolutionfilter)。

**验收**　按[幅值与方向对照](#怎样比较幅值计算和方向计算)逐项检查输出，计时包含本入口的两次卷积。

## 怎样比较幅值计算和方向计算

上面四个入口都先求出两路图像强度变化，再逐像素计算变化的大小（梯度幅值）和方向。单输入 Sobel 在同一张图上做两次卷积，双输入版本从两张图分别取一组分量。各入口用自己的输入和卷积核验证。

1. **普通入口。** 保留原有两次卷积、幅值计算、逐点 `std::atan2(y,x)` 和四个输出字段，作为结果和总耗时的参照。
2. **只改幅值和写回。** 批量处理两路分量、平方和与开方，继续逐点求角。与普通入口比较，检查只改这部分能节省多少时间。
3. **另试批量求角。** 查目标构建是否已有合适的向量函数。保持上一步的幅值计算与写回方式，换用批量求角，再比较完整入口。缺少实现时，记录需要先恢复或拟合的函数。若方向必须精确一致，近似方案只作研究对照。

三种方法分别计入两次卷积、取数、必要的转换与回退以及结果写回。逐像素检查两路分量、幅值和以弧度表示的连续方向，覆盖零梯度、带符号零、极小分量、各象限和非有限值。先确认允许的角度误差。下游按区间将角度归类时，另查[分类边界](#edgediscretizeangles)和两侧相邻值，核对是否改变[比较的邻居](#edgesuppressnonmaxima)。类别相同仍要检查公开返回的角度。

## `Edge::discretizeAngles`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L227) · 推荐优化

将每个像素的梯度方向从弧度换成度，按区间归为 0、45、90 或 135 四类，称为方向分箱。各像素只更新自己的方向字段，可批量比较。

源码中的主要遍历范围为 `i < height`、`j < width`。

**批量操作**　按方向区间并行量化角度。

**验收**　检查正负 22.5、67.5、112.5、157.5 度处严格与非严格比较。

## `Edge::suppressNonMaxima`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L253) · 推荐优化

沿梯度方向比较当前像素和两侧邻居，只保留幅值不小于两侧的响应，这一步称为非极大值抑制。方向类别 0 选左右邻居，45 选左上和右下。相邻窗口可复用三行数据。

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
