# RVV 优化待办

[模块总览](report.md) · [推荐清单](recommended.md)

先核实共用计算，再按验证难度安排独立入口，同一行覆盖分析节的全部推荐角度。

| 顺序 | 代表函数 | 排序依据与依赖 | 状态 | 完成说明 |
| --- | --- | --- | --- | --- |
| 1 | [`DOTMOD::detectTemplates`](analysis/templates.md#dotmoddetecttemplates) | 输入与输出可单独构造，先验证按字节判交计数，再缩放各模板得分并保序追加检测 | 部分完成 | 直接读窗计分及响应存储复用已接入，末次缩放、严格阈值比较与按序追加仍待合批。[报告](../../topic/recognition/dotmod/report.md) |
| 2 | [`ColorGradientDOTModality::computeMaxColorGradients`](analysis/gradient.md#colorgradientdotmodalitycomputemaxcolorgradients) | 可独立检查跨列计算通道差分并选最强梯度 | 待安排 |  |
| 3 | [`ColorGradientModality::computeMaxColorGradients`](analysis/gradient.md#colorgradientmodalitycomputemaxcolorgradients) | 可独立检查跨列计算通道差分并选最强梯度 | 待安排 |  |
| 4 | [`ColorGradientModality::computeMaxColorGradientsSobel`](analysis/gradient.md#colorgradientmodalitycomputemaxcolorgradientssobel) | 可独立检查跨列计算通道差分并选最强梯度 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 5 | [`ColorGradientModality::quantizeColorGradients`](analysis/gradient.md#colorgradientmodalityquantizecolorgradients) | 可独立检查对角度、颜色极值或法向分量并行分箱 | 待安排 |  |
| 6 | [`ColorGradientModality::filterQuantizedColorGradients`](analysis/gradient.md#colorgradientmodalityfilterquantizedcolorgradients) | 可独立检查跨窗口中心同步统计有限种类的箱并择优 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 7 | [`ColorModality::quantizeColors`](analysis/gradient.md#colormodalityquantizecolors) | 可独立检查对角度、颜色极值或法向分量并行分箱 | 待安排 |  |
| 8 | [`ColorModality::filterQuantizedColors`](analysis/gradient.md#colormodalityfilterquantizedcolors) | 可独立检查跨窗口中心同步统计有限种类的箱并择优 | 待安排 |  |
| 9 | [`GlobalHypothesesVerification::getTotalExplainedInformation`](analysis/votes.md#globalhypothesesverificationgettotalexplainedinformation) | 可独立检查按两种门槛分别累计解释得分和重复量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 10 | [`occlusion_reasoning::filter(ConstPtr, ConstPtr)`](analysis/occlusion.md#occlusion_reasoningfilterconstptr-constptr) | 可独立检查分批投影、掩码读取有效深度并压缩原下标 | 待安排 |  |
| 11 | [`occlusion_reasoning::filter(Ptr, Ptr, check_invalid_depth)`](analysis/occlusion.md#occlusion_reasoningfilterptr-ptr-check_invalid_depth) | 可独立检查分批投影、掩码读取有效深度并压缩原下标 | 待安排 |  |
| 12 | [`occlusion_reasoning::getOccludedCloud`](analysis/occlusion.md#occlusion_reasoninggetoccludedcloud) | 可独立检查分批投影、掩码读取有效深度并压缩原下标 | 待安排 |  |
| 13 | [`occlusion_reasoning::ZBuffering::filter`](analysis/occlusion.md#occlusion_reasoningzbufferingfilter) | 可独立检查分批投影、掩码读取有效深度并压缩原下标 | 待安排 |  |
| 14 | [`ism::ImplicitShapeModelEstimation::shiftCloud`](analysis/occlusion.md#ismimplicitshapemodelestimationshiftcloud) | 可独立检查跨点广播平移并更新三坐标 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 15 | [`ism::ImplicitShapeModelEstimation::computeDistance`](analysis/descriptor.md#ismimplicitshapemodelestimationcomputedistance) | 多个路径共用，先建立逐项对照 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 16 | [`LineRGBD::computeTransformedTemplatePoints`](analysis/occlusion.md#linergbdcomputetransformedtemplatepoints) | 可独立检查跨点广播平移并更新三坐标 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 17 | [`SurfaceNormalModality::quantizeSurfaceNormals`](analysis/gradient.md#surfacenormalmodalityquantizesurfacenormals) | 可独立检查对角度、颜色极值或法向分量并行分箱 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 18 | [`SurfaceNormalModality::filterQuantizedSurfaceNormals`](analysis/gradient.md#surfacenormalmodalityfilterquantizedsurfacenormals) | 可独立检查跨窗口中心同步统计有限种类的箱并择优 | 待安排 |  |
| 19 | [`LINEMOD::matchTemplates`](analysis/templates.md#linemodmatchtemplates) | 可独立检查跨位置生成能量图并累加线性化模板响应 | 待安排 |  |
| 20 | [`LINEMOD::detectTemplates`](analysis/templates.md#linemoddetecttemplates) | 可独立检查跨位置生成能量图并累加线性化模板响应 | 待安排 |  |
| 21 | [`LINEMOD::detectTemplatesSemiScaleInvariant`](analysis/templates.md#linemoddetecttemplatessemiscaleinvariant) | 可独立检查跨位置生成能量图并累加线性化模板响应 | 待安排 |  |
| 22 | [`QuantizedMap::spreadQuantizedMap`](analysis/mask.md#quantizedmapspreadquantizedmap) | 可独立检查横纵两遍按位或扩展量化码 | 待安排 |  |
| 23 | [`ColorGradientModality::processInputData`](analysis/gradient.md#colorgradientmodalityprocessinputdata) | 可独立检查按像素提取并重排三个颜色字段 | 待安排 |  |
| 24 | [`ColorGradientModality::erode`](analysis/mask.md#colorgradientmodalityerode) | 可独立检查按相邻行的多个位置同时判断腐蚀条件 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 25 | [`face_detection::PoseClassRegressionVarianceStatsEstimator::computeMeanAndCovarianceOffset`](analysis/face.md#face_detectionposeclassregressionvariancestatsestimatorcomputemeanandcovarianceoffset) | 可独立检查同步累计平移或旋转三分量与六个二阶积 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 26 | [`face_detection::PoseClassRegressionVarianceStatsEstimator::computeMeanAndCovarianceAngles`](analysis/face.md#face_detectionposeclassregressionvariancestatsestimatorcomputemeanandcovarianceangles) | 可独立检查同步累计平移或旋转三分量与六个二阶积 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 27 | [`face_detection::PoseClassRegressionVarianceStatsEstimator::computeAndSetNodeStats`](analysis/face.md#face_detectionposeclassregressionvariancestatsestimatorcomputeandsetnodestats) | 可独立检查同步归约标签并筛出正样本编号 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 28 | [`GlobalHypothesesVerification::getUnexplainedInformationInNeighborhood`](analysis/votes.md#globalhypothesesverificationgetunexplainedinformationinneighborhood) | 可独立检查批量求尚未解释的邻域贡献 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 29 | [`GlobalHypothesesVerification::SAOptimize`](analysis/votes.md#globalhypothesesverificationsaoptimize) | 可独立检查汇总重复占据与初始模型得分 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 30 | [`occlusion_reasoning::ZBuffering::computeDepthMap`](analysis/occlusion.md#occlusion_reasoningzbufferingcomputedepthmap) | 可独立检查并行归约焦距范围并进行窗口深度选择 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 31 | [`ism::ImplicitShapeModelEstimation::trainISM`](analysis/descriptor.md#ismimplicitshapemodelestimationtrainism) | 可独立检查成批求类别上界、点集跨度或类别权重 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 32 | [`ism::ImplicitShapeModelEstimation::calculateSigmas`](analysis/descriptor.md#ismimplicitshapemodelestimationcalculatesigmas) | 可独立检查成批求类别上界、点集跨度或类别权重 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 33 | [`ism::ImplicitShapeModelEstimation::calculateWeights`](analysis/descriptor.md#ismimplicitshapemodelestimationcalculateweights) | 可独立检查成批求类别上界、点集跨度或类别权重 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 34 | [`ism::ImplicitShapeModelEstimation::computeKMeansClustering`](analysis/descriptor.md#ismimplicitshapemodelestimationcomputekmeansclustering) | 可独立检查跨样本计算固定中心的平方距离与逐点最小值 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 35 | [`ism::ImplicitShapeModelEstimation::generateCentersPP`](analysis/descriptor.md#ismimplicitshapemodelestimationgeneratecenterspp) | 可独立检查跨样本计算固定中心的平方距离与逐点最小值 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 36 | [`SurfaceNormalModality::computeAndQuantizeSurfaceNormals`](analysis/gradient.md#surfacenormalmodalitycomputeandquantizesurfacenormals) | 可独立检查跨列求深度差及法向量化结果 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 37 | [`SurfaceNormalModality::computeAndQuantizeSurfaceNormals2`](analysis/gradient.md#surfacenormalmodalitycomputeandquantizesurfacenormals2) | 可独立检查跨列求深度差及法向量化结果 | 待安排 |  |
| 38 | [`MaskMap::getDifferenceMask`](analysis/mask.md#maskmapgetdifferencemask) | 可独立检查对两张掩码并行比较生成差异图 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 39 | [`MaskMap::erode`](analysis/mask.md#maskmaperode) | 可独立检查按相邻行的多个位置同时判断腐蚀条件 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 40 | [`Hough3DGrouping::houghVoting`](analysis/grouping.md#hough3dgroupinghoughvoting) | 可独立检查按对应记录生成场景投票坐标并归约范围 | 待安排 | 此前仅生成投票的方案未获采纳，先分离极值归约和整次投票的成本再启动。 |
| 41 | [`ism::ImplicitShapeModelEstimation::findObjects`](analysis/cluster-search.md#ismimplicitshapemodelestimationfindobjects) | 先核对[`ism::ImplicitShapeModelEstimation::computeDistance`](analysis/descriptor.md#ismimplicitshapemodelestimationcomputedistance)，再量本层增量 | 待安排 |  |
