# 推荐优化

本组共 19 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 推荐理由 |
| --- | --- | --- | --- |
| [`Convolution::filter`](analysis/stencil.md#convolutionfilter) | [`2d/include/pcl/2d/impl/convolution.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/convolution.hpp#L45) | 沿列累加二维强度卷积 | 核在整张有组织点云上复用，可省去内区逐像素的边界判断。 |
| [`Edge::detectEdgeSobel`](analysis/edge.md#edgedetectedgesobel) | [`2d/include/pcl/2d/impl/edge.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L47) | 批量计算幅值和写回分量，另评估批量求角 | 两次卷积后，各像素可独立计算幅值和方向。合并读写能减少重复取数，逐点求角的代价需单独核对。 |
| [`Edge::sobelMagnitudeDirection`](analysis/edge.md#edgesobelmagnitudedirection) | [`2d/include/pcl/2d/impl/edge.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L84) | 批量计算幅值和写回分量，另评估批量求角 | 两次卷积后，各像素可独立计算幅值和方向。合并读写能减少重复取数，逐点求角的代价需单独核对。 |
| [`Edge::detectEdgePrewitt`](analysis/edge.md#edgedetectedgeprewitt) | [`2d/include/pcl/2d/impl/edge.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L125) | 批量计算幅值和写回分量，另评估批量求角 | 两次卷积后，各像素可独立计算幅值和方向。合并读写能减少重复取数，逐点求角的代价需单独核对。 |
| [`Edge::detectEdgeRoberts`](analysis/edge.md#edgedetectedgeroberts) | [`2d/include/pcl/2d/impl/edge.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L163) | 批量计算幅值和写回分量，另评估批量求角 | 两次卷积后，各像素可独立计算幅值和方向。合并读写能减少重复取数，逐点求角的代价需单独核对。 |
| [`Edge::discretizeAngles`](analysis/edge.md#edgediscretizeangles) | [`2d/include/pcl/2d/impl/edge.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L227) | 按方向区间并行量化角度 | 各像素只更新自身方向，可用比较掩码取代多级跳转。 |
| [`Edge::suppressNonMaxima`](analysis/edge.md#edgesuppressnonmaxima) | [`2d/include/pcl/2d/impl/edge.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L253) | 按方向选邻点并抑制非极大值 | 相邻内区窗口读相同的三行，方向决定比较对象。 |
| [`Edge::detectEdgeCanny`](analysis/edge.md#edgedetectedgecanny) | [`2d/include/pcl/2d/impl/edge.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L309) | 把跟踪后的极大值标记映射成边缘图 | 递归跟踪结束后标记已固定，整幅二值输出可成批写回。 |
| [`Edge::canny`](analysis/edge.md#edgecanny) | [`2d/include/pcl/2d/impl/edge.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L373) | 把跟踪后的极大值标记映射成边缘图 | 递归跟踪结束后标记已固定，整幅二值输出可成批写回。 |
| [`kernel::gaussianKernel`](analysis/stencil.md#kernelgaussiankernel) | [`2d/include/pcl/2d/impl/kernel.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/kernel.hpp#L95) | 成批计算核坐标平方并按总和归一化 | 核边长可调，构造后的连续系数共享归一化因子，指数仍可逐点求值。 |
| [`kernel::loGKernel`](analysis/stencil.md#kernellogkernel) | [`2d/include/pcl/2d/impl/kernel.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/kernel.hpp#L121) | 成批计算核坐标平方并按总和归一化 | 核边长可调，构造后的连续系数共享归一化因子，指数仍可逐点求值。 |
| [`Morphology::erosionBinary`](analysis/morphology.md#morphologyerosionbinary) | [`2d/include/pcl/2d/impl/morphology.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L46) | 并行判断活动核覆盖的多个中心像素 | 每个输出中心只读邻域，按列保留尚未结束的掩码，比较不同命中率下多做的核访问。 |
| [`Morphology::dilationBinary`](analysis/morphology.md#morphologydilationbinary) | [`2d/include/pcl/2d/impl/morphology.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L97) | 并行判断活动核覆盖的多个中心像素 | 每个输出中心只读邻域，按列保留尚未结束的掩码，比较不同命中率下多做的核访问。 |
| [`Morphology::erosionGray`](analysis/morphology.md#morphologyerosiongray) | [`2d/include/pcl/2d/impl/morphology.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L163) | 保序更新多个灰度窗口的极值 | 同一核偏移影响多个独立中心，减少标量条件更新。 |
| [`Morphology::dilationGray`](analysis/morphology.md#morphologydilationgray) | [`2d/include/pcl/2d/impl/morphology.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L205) | 保序更新多个灰度窗口的极值 | 同一核偏移影响多个独立中心，减少标量条件更新。 |
| [`Morphology::subtractionBinary`](analysis/morphology.md#morphologysubtractionbinary) | [`2d/include/pcl/2d/impl/morphology.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L268) | 按线性位置合并两张二值图 | 输出尺寸取两维较小值，双输入比较后可直接生成零或一。 |
| [`Morphology::unionBinary`](analysis/morphology.md#morphologyunionbinary) | [`2d/include/pcl/2d/impl/morphology.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L288) | 按线性位置合并两张二值图 | 输出尺寸取两维较小值，双输入比较后可直接生成零或一。 |
| [`Morphology::intersectionBinary`](analysis/morphology.md#morphologyintersectionbinary) | [`2d/include/pcl/2d/impl/morphology.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L308) | 按线性位置合并两张二值图 | 输出尺寸取两维较小值，双输入比较后可直接生成零或一。 |
| [`Morphology::structuringElementCircular`](analysis/morphology.md#morphologystructuringelementcircular) | [`2d/include/pcl/2d/impl/morphology.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L328) | 并行比较网格到圆心的平方距离 | 半径可调，每一行复用纵向平方项，比较后连续写核。 |

## 定义归属

### `Convolution::filter`

`2d/include/pcl/2d/impl/convolution.hpp`

- 代表函数　[`template <typename PointT> void pcl::Convolution<PointT>::filter(pcl::PointCloud<PointT>& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/convolution.hpp#L45)

### `Edge::detectEdgeSobel`

`2d/include/pcl/2d/impl/edge.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT> void pcl::Edge<PointInT, PointOutT>::detectEdgeSobel(pcl::PointCloud<PointOutT>& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L47)

### `Edge::sobelMagnitudeDirection`

`2d/include/pcl/2d/impl/edge.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT> void pcl::Edge<PointInT, PointOutT>::sobelMagnitudeDirection( const pcl::PointCloud<PointInT>& input_x, const pcl::PointCloud<PointInT>& input_y, pcl::PointCloud<PointOutT>& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L84)

### `Edge::detectEdgePrewitt`

`2d/include/pcl/2d/impl/edge.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT> void pcl::Edge<PointInT, PointOutT>::detectEdgePrewitt(pcl::PointCloud<PointOutT>& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L125)

### `Edge::detectEdgeRoberts`

`2d/include/pcl/2d/impl/edge.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT> void pcl::Edge<PointInT, PointOutT>::detectEdgeRoberts(pcl::PointCloud<PointOutT>& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L163)

### `Edge::discretizeAngles`

`2d/include/pcl/2d/impl/edge.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT> void pcl::Edge<PointInT, PointOutT>::discretizeAngles(pcl::PointCloud<PointOutT>& thet)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L227)

### `Edge::suppressNonMaxima`

`2d/include/pcl/2d/impl/edge.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT> void pcl::Edge<PointInT, PointOutT>::suppressNonMaxima( const pcl::PointCloud<PointXYZIEdge>& edges, pcl::PointCloud<PointXYZI>& maxima, float tLow)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L253)

### `Edge::detectEdgeCanny`

`2d/include/pcl/2d/impl/edge.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT> void pcl::Edge<PointInT, PointOutT>::detectEdgeCanny(pcl::PointCloud<PointOutT>& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L309)

### `Edge::canny`

`2d/include/pcl/2d/impl/edge.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT> void pcl::Edge<PointInT, PointOutT>::canny(const pcl::PointCloud<PointInT>& input_x, const pcl::PointCloud<PointInT>& input_y, pcl::PointCloud<PointOutT>& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L373)

### `kernel::gaussianKernel`

`2d/include/pcl/2d/impl/kernel.hpp`

- 代表函数　[`template <typename PointT> void pcl::kernel<PointT>::gaussianKernel(pcl::PointCloud<PointT>& kernel)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/kernel.hpp#L95)

### `kernel::loGKernel`

`2d/include/pcl/2d/impl/kernel.hpp`

- 代表函数　[`template <typename PointT> void pcl::kernel<PointT>::loGKernel(pcl::PointCloud<PointT>& kernel)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/kernel.hpp#L121)

### `Morphology::erosionBinary`

`2d/include/pcl/2d/impl/morphology.hpp`

- 代表函数　[`template <typename PointT> void pcl::Morphology<PointT>::erosionBinary(pcl::PointCloud<PointT>& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L46)

### `Morphology::dilationBinary`

`2d/include/pcl/2d/impl/morphology.hpp`

- 代表函数　[`template <typename PointT> void pcl::Morphology<PointT>::dilationBinary(pcl::PointCloud<PointT>& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L97)

### `Morphology::erosionGray`

`2d/include/pcl/2d/impl/morphology.hpp`

- 代表函数　[`template <typename PointT> void pcl::Morphology<PointT>::erosionGray(pcl::PointCloud<PointT>& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L163)

### `Morphology::dilationGray`

`2d/include/pcl/2d/impl/morphology.hpp`

- 代表函数　[`template <typename PointT> void pcl::Morphology<PointT>::dilationGray(pcl::PointCloud<PointT>& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L205)

### `Morphology::subtractionBinary`

`2d/include/pcl/2d/impl/morphology.hpp`

- 代表函数　[`template <typename PointT> void pcl::Morphology<PointT>::subtractionBinary(pcl::PointCloud<PointT>& output, const pcl::PointCloud<PointT>& input1, const pcl::PointCloud<PointT>& input2)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L268)

### `Morphology::unionBinary`

`2d/include/pcl/2d/impl/morphology.hpp`

- 代表函数　[`template <typename PointT> void pcl::Morphology<PointT>::unionBinary(pcl::PointCloud<PointT>& output, const pcl::PointCloud<PointT>& input1, const pcl::PointCloud<PointT>& input2)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L288)

### `Morphology::intersectionBinary`

`2d/include/pcl/2d/impl/morphology.hpp`

- 代表函数　[`template <typename PointT> void pcl::Morphology<PointT>::intersectionBinary(pcl::PointCloud<PointT>& output, const pcl::PointCloud<PointT>& input1, const pcl::PointCloud<PointT>& input2)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L308)

### `Morphology::structuringElementCircular`

`2d/include/pcl/2d/impl/morphology.hpp`

- 代表函数　[`template <typename PointT> void pcl::Morphology<PointT>::structuringElementCircular(pcl::PointCloud<PointT>& kernel, const int radius)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp#L328)
