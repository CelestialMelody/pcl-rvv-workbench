# RVV 优化待办

[模块总览](report.md) · [推荐清单](recommended.md)

先核实共用计算，再按验证难度安排独立入口，同一行覆盖分析节的全部推荐角度。

**方向计算的依赖更新（2026-12-22）。** 初筛之后，PCL 公共数学头已提供 [`pcl::atan2_RVV_f32m2`](../../topic/common/rvv-math/atan2/tutorial.md#寄存器接口的输入与输出)。第 2 至 5 项仍逐点求角。试用公共函数时分别核对返回角度及下游分类，并测完整入口。第 6 项只处理已有角度。

| 顺序 | 代表函数 | 排序依据与依赖 | 状态 | 完成说明 |
| --- | --- | --- | --- | --- |
| 1 | [`Convolution::filter`](analysis/stencil.md#convolutionfilter) | 多个路径共用，先建立逐项对照 | 待安排 |  |
| 2 | [`Edge::detectEdgeSobel`](analysis/edge.md#edgedetectedgesobel) | 固定[卷积](analysis/stencil.md#convolutionfilter)，按[三种对照](analysis/edge.md#怎样比较幅值计算和方向计算)复核 [RVV atan2](../../topic/common/rvv-math/atan2/report.md#结论) 的适用性 | 待安排 |  |
| 3 | [`Edge::sobelMagnitudeDirection`](analysis/edge.md#edgesobelmagnitudedirection) | 固定[卷积](analysis/stencil.md#convolutionfilter)，按[三种对照](analysis/edge.md#怎样比较幅值计算和方向计算)复核 [RVV atan2](../../topic/common/rvv-math/atan2/report.md#结论) 的适用性 | 待安排 |  |
| 4 | [`Edge::detectEdgePrewitt`](analysis/edge.md#edgedetectedgeprewitt) | 固定[卷积](analysis/stencil.md#convolutionfilter)，按[三种对照](analysis/edge.md#怎样比较幅值计算和方向计算)复核 [RVV atan2](../../topic/common/rvv-math/atan2/report.md#结论) 的适用性 | 待安排 |  |
| 5 | [`Edge::detectEdgeRoberts`](analysis/edge.md#edgedetectedgeroberts) | 固定[卷积](analysis/stencil.md#convolutionfilter)，按[三种对照](analysis/edge.md#怎样比较幅值计算和方向计算)复核 [RVV atan2](../../topic/common/rvv-math/atan2/report.md#结论) 的适用性 | 待安排 |  |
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
