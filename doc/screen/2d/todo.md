# RVV 优化待办

[模块总览](report.md) · [推荐清单](recommended.md)

先核实共用计算，再按验证难度安排独立入口，同一行覆盖分析节的全部推荐角度。

| 顺序 | 代表函数 | 排序依据与依赖 | 状态 | 完成说明 |
| --- | --- | --- | --- | --- |
| 1 | [`Convolution::filter`](analysis/stencil.md#convolutionfilter) | 多个路径共用，先建立逐项对照 | 待安排 |  |
| 2 | [`Edge::detectEdgeSobel`](analysis/edge.md#edgedetectedgesobel) | 先核对[`Convolution::filter`](analysis/stencil.md#convolutionfilter)，再量本层增量 | 待安排 |  |
| 3 | [`Edge::sobelMagnitudeDirection`](analysis/edge.md#edgesobelmagnitudedirection) | 先核对[`Convolution::filter`](analysis/stencil.md#convolutionfilter)，再量本层增量 | 待安排 |  |
| 4 | [`Edge::detectEdgePrewitt`](analysis/edge.md#edgedetectedgeprewitt) | 先核对[`Convolution::filter`](analysis/stencil.md#convolutionfilter)，再量本层增量 | 待安排 |  |
| 5 | [`Edge::detectEdgeRoberts`](analysis/edge.md#edgedetectedgeroberts) | 先核对[`Convolution::filter`](analysis/stencil.md#convolutionfilter)，再量本层增量 | 待安排 |  |
| 6 | [`Edge::discretizeAngles`](analysis/edge.md#edgediscretizeangles) | 可独立检查按方向区间并行量化角度 | 待安排 |  |
| 7 | [`Edge::suppressNonMaxima`](analysis/edge.md#edgesuppressnonmaxima) | 可独立检查按方向选邻点并抑制非极大值 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 8 | [`Edge::detectEdgeCanny`](analysis/edge.md#edgedetectedgecanny) | 可独立检查把跟踪后的极大值标记映射成边缘图 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 9 | [`Edge::canny`](analysis/edge.md#edgecanny) | 可独立检查把跟踪后的极大值标记映射成边缘图 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 10 | [`kernel::gaussianKernel`](analysis/stencil.md#kernelgaussiankernel) | 可独立检查成批计算核坐标平方并按总和归一化 | 待安排 |  |
| 11 | [`kernel::loGKernel`](analysis/stencil.md#kernellogkernel) | 可独立检查成批计算核坐标平方并按总和归一化 | 待安排 |  |
| 12 | [`Morphology::erosionBinary`](analysis/morphology.md#morphologyerosionbinary) | 可独立检查并行判断活动核覆盖的多个中心像素 | 待安排 |  |
| 13 | [`Morphology::dilationBinary`](analysis/morphology.md#morphologydilationbinary) | 可独立检查并行判断活动核覆盖的多个中心像素 | 待安排 |  |
| 14 | [`Morphology::erosionGray`](analysis/morphology.md#morphologyerosiongray) | 可独立检查保序更新多个灰度窗口的极值 | 待安排 |  |
| 15 | [`Morphology::dilationGray`](analysis/morphology.md#morphologydilationgray) | 可独立检查保序更新多个灰度窗口的极值 | 待安排 |  |
| 16 | [`Morphology::subtractionBinary`](analysis/morphology.md#morphologysubtractionbinary) | 可独立检查按线性位置合并两张二值图 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 17 | [`Morphology::unionBinary`](analysis/morphology.md#morphologyunionbinary) | 可独立检查按线性位置合并两张二值图 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 18 | [`Morphology::intersectionBinary`](analysis/morphology.md#morphologyintersectionbinary) | 可独立检查按线性位置合并两张二值图 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 19 | [`Morphology::structuringElementCircular`](analysis/morphology.md#morphologystructuringelementcircular) | 可独立检查并行比较网格到圆心的平方距离 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
