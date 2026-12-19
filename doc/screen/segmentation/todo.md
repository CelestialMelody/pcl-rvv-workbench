# RVV 优化待办

[模块总览](report.md) · [推荐清单](recommended.md)

先核实共用计算，再按验证难度安排独立入口，同一行覆盖分析节的全部推荐角度。

| 顺序 | 代表函数 | 排序依据与依赖 | 状态 | 完成说明 |
| --- | --- | --- | --- | --- |
| 1 | [`OrganizedMultiPlaneSegmentation::segment`](analysis/planes.md#organizedmultiplanesegmentationsegment) | 多个路径共用，先建立逐项对照 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 2 | [`CrfSegmentation::createDataVectorFromVoxelGrid`](analysis/label.md#crfsegmentationcreatedatavectorfromvoxelgrid) | 可独立检查成批形成坐标、颜色及可选法向数组 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 3 | [`isXYPointIn2DXYPolygon`](analysis/planes.md#isxypointin2dxypolygon) | 可独立检查分块比较相邻边交叉判据并归约奇偶 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 4 | [`ExtractPolygonalPrismData::segment`](analysis/planes.md#extractpolygonalprismdatasegment) | 可独立检查批量计算棱柱高度并筛选投影位置 | 待安排 |  |
| 5 | [`GrabCut::computeNLinksOrganized`](analysis/graph.md#grabcutcomputenlinksorganized) | 可独立检查跨像素同步计算邻色差或由边距生成权重 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 6 | [`GrabCut::computeBetaOrganized`](analysis/graph.md#grabcutcomputebetaorganized) | 可独立检查跨像素同步计算邻色差或由边距生成权重 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 7 | [`MinCutSegmentation::calculateUnaryPotential`](analysis/graph.md#mincutsegmentationcalculateunarypotential) | 可独立检查批量求当前点到前景种子的最小平面距离 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 8 | [`projectToPlaneFromViewpoint`](analysis/planes.md#projecttoplanefromviewpoint) | 可独立检查同步计算多条视线与平面的交点 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 9 | [`UnaryClassifier::convertCloud(PointXYZ)`](analysis/label.md#unaryclassifierconvertcloudpointxyz) | 可独立检查批量抽取 XYZ、初始化或按标签压缩 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 10 | [`UnaryClassifier::convertCloud(PointXYZRGBL)`](analysis/label.md#unaryclassifierconvertcloudpointxyzrgbl) | 可独立检查批量抽取 XYZ、初始化或按标签压缩 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 11 | [`ApproximateProgressiveMorphologicalFilter::extract`](analysis/planes.md#approximateprogressivemorphologicalfilterextract) | 可独立检查同一尺度内批量判断高度差并压缩地面下标 | 待安排 |  |
| 12 | [`CrfSegmentation::segmentPoints`](analysis/label.md#crfsegmentationsegmentpoints) | 可独立检查按推断结果聚集标签并写入点记录 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 13 | [`isPointIn2DPolygon`](analysis/planes.md#ispointin2dpolygon) | 可独立检查投影整组轮廓到选定的两个分量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 14 | [`OrganizedMultiPlaneSegmentation::segment(PlanarRegion)`](analysis/planes.md#organizedmultiplanesegmentationsegmentplanarregion) | 先核对[`OrganizedMultiPlaneSegmentation::segment`](analysis/planes.md#organizedmultiplanesegmentationsegment)，再量本层增量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 15 | [`ProgressiveMorphologicalFilter::extract`](analysis/planes.md#progressivemorphologicalfilterextract) | 可独立检查同一尺度内批量判断高度差并压缩地面下标 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 16 | [`RegionGrowing::getColoredCloud`](analysis/labels.md#regiongrowinggetcoloredcloud) | 可独立检查批量抽取坐标并生成初始颜色 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 17 | [`RegionGrowing::getColoredCloudRGBA`](analysis/labels.md#regiongrowinggetcoloredcloudrgba) | 可独立检查批量抽取坐标并生成初始颜色 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 18 | [`UnaryClassifier::getCloudWithLabel`](analysis/label.md#unaryclassifiergetcloudwithlabel) | 可独立检查批量抽取 XYZ、初始化或按标签压缩 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 19 | [`UnaryClassifier::assignLabels`](analysis/label.md#unaryclassifierassignlabels) | 可独立检查按距离阈值成批换算类别编号 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 20 | [`segmentation::grabcut::learnGMMs`](analysis/terminals.md#segmentationgrabcutlearngmms) | 可独立检查批量计算固定高斯分量下的颜色概率并保留最佳编号 | 待安排 |  |
