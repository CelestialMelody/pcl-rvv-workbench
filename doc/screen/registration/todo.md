# RVV 优化待办

[模块总览](report.md) · [推荐清单](recommended.md)

先核实共用计算，再按验证难度安排独立入口，同一行覆盖分析节的全部推荐角度。

| 顺序 | 代表函数 | 排序依据与依赖 | 状态 | 完成说明 |
| --- | --- | --- | --- | --- |
| 1 | [`registration::TransformationEstimationPointToPlaneLLS::estimateRigidTransformation`](analysis/estimation.md#registrationtransformationestimationpointtoplanellsestimaterigidtransformation) | 输入与输出可单独构造，先验证批量构造点到平面的六项方程并累计正规矩阵 | 部分完成 | 已验证等长整云 float 入口，索引和对应表配对、调试损失重扫仍待核对，加权版独立。[报告](../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/report.md) · [字段](../../topic/common/rvv-point-kernel/report.md) |
| 2 | [`registration::TransformationEstimationPointToPlaneLLSWeighted::estimateRigidTransformation(source_it, target_it, weights_it)`](analysis/estimation.md#registrationtransformationestimationpointtoplanellsweightedestimaterigidtransformationsource_it-target_it-weights_it) | 多个路径共用，先建立逐项对照 | 待安排 |  |
| 3 | [`registration::CorrespondenceRejectorVarTrimmed::optimizeInlierRatio`](analysis/correspondence.md#registrationcorrespondencerejectorvartrimmedoptimizeinlierratio) | 多个路径共用，先建立逐项对照 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 4 | [`registration::DefaultConvergenceCriteria::calculateMSE`](analysis/correspondence.md#registrationdefaultconvergencecriteriacalculatemse) | 可独立检查批量读取距离并归约均值或二阶矩 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 5 | [`registration::CorrespondenceEstimationOrganizedProjection::determineCorrespondences`](analysis/matching.md#registrationcorrespondenceestimationorganizedprojectiondeterminecorrespondences) | 可独立检查批量投影源点、检查图像范围并生成对应 | 待安排 |  |
| 6 | [`registration::getCorDistMeanStd`](analysis/correspondence.md#registrationgetcordistmeanstd) | 可独立检查批量读取距离并归约均值或二阶矩 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 7 | [`registration::getQueryIndices`](analysis/correspondence.md#registrationgetqueryindices) | 可独立检查分段抽取查询或匹配下标 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 8 | [`registration::getMatchIndices`](analysis/correspondence.md#registrationgetmatchindices) | 可独立检查分段抽取查询或匹配下标 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 9 | [`GeneralizedIterativeClosestPoint::OptimizationFunctorWithIndices::operator()`](analysis/gicp.md#generalizediterativeclosestpointoptimizationfunctorwithindicesoperator) | 可独立检查批量变换对应点并累计加权残差或导数 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 10 | [`GeneralizedIterativeClosestPoint::OptimizationFunctorWithIndices::df`](analysis/gicp.md#generalizediterativeclosestpointoptimizationfunctorwithindicesdf) | 可独立检查批量变换对应点并累计加权残差或导数 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 11 | [`GeneralizedIterativeClosestPoint::OptimizationFunctorWithIndices::fdf`](analysis/gicp.md#generalizediterativeclosestpointoptimizationfunctorwithindicesfdf) | 可独立检查批量变换对应点并累计加权残差或导数 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 12 | [`GeneralizedIterativeClosestPoint::OptimizationFunctorWithIndices::dfddf`](analysis/gicp.md#generalizediterativeclosestpointoptimizationfunctorwithindicesdfddf) | 可独立检查批量变换对应点并累计加权残差或导数 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 13 | [`registration::FPCSInitialAlignment::bruteForceCorrespondences`](analysis/matching.md#registrationfpcsinitialalignmentbruteforcecorrespondences) | 可独立检查固定一个端点后批量检查点对距离和法向 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 14 | [`IterativeClosestPoint::transformCloud`](analysis/matching.md#iterativeclosestpointtransformcloud) | 可独立检查批量变换按字段偏移读取的坐标和可选法向 | 待安排 |  |
| 15 | [`PyramidFeatureHistogram::comparePyramidFeatureHistograms`](analysis/correspondence.md#pyramidfeaturehistogramcomparepyramidfeaturehistograms) | 可独立检查每层并行求对应箱最小值之和 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 16 | [`registration::TransformationEstimationDualQuaternion::estimateRigidTransformation`](analysis/estimation.md#registrationtransformationestimationdualquaternionestimaterigidtransformation) | 可独立检查按点对生成坐标交叉积并累计双四元数矩阵 | 待安排 |  |
| 17 | [`registration::TransformationEstimationSymmetricPointToPlaneLLS::estimateRigidTransformation`](analysis/estimation.md#registrationtransformationestimationsymmetricpointtoplanellsestimaterigidtransformation) | 可独立检查对齐两侧法向并累计对称方程 | 待安排 |  |
| 18 | [`registration::CorrespondenceRejectorDistance::getRemainingCorrespondences`](analysis/correspondence.md#registrationcorrespondencerejectordistancegetremainingcorrespondences) | 可独立检查同批比较距离并稳定压缩对应记录 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 19 | [`registration::CorrespondenceRejectorMedianDistance::getRemainingCorrespondences`](analysis/correspondence.md#registrationcorrespondencerejectormediandistancegetremainingcorrespondences) | 可独立检查批量整理评分并在阈值确定后压缩记录 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 20 | [`registration::CorrespondenceRejectorPoly::getRemainingCorrespondences`](analysis/correspondence.md#registrationcorrespondencerejectorpolygetremainingcorrespondences) | 可独立检查对采样计数求接受率并按分割阈值筛选 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 21 | [`registration::CorrespondenceRejectorPoly::findThresholdOtsu`](analysis/correspondence.md#registrationcorrespondencerejectorpolyfindthresholdotsu) | 可独立检查同批计算各箱频数和与加权均值 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 22 | [`GeneralizedIterativeClosestPoint::computeCovariances`](analysis/gicp.md#generalizediterativeclosestpointcomputecovariances) | 可独立检查将已查得的邻居批量累加成均值和六个协方差分量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 23 | [`registration::LUM::computeEdge`](analysis/gicp.md#registrationlumcomputeedge) | 可独立检查批量形成图边的配对差与矩阵贡献 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 24 | [`ndt2d::NormalDist::estimateParams`](analysis/ndt.md#ndt2dnormaldistestimateparams) | 可独立检查对单元内二维点同时累计和与外积 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 25 | [`Registration::getFitnessScore`](analysis/correspondence.md#registrationgetfitnessscore) | 可独立检查从两个距离缓冲直接归约差值 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 26 | [`registration::TransformationEstimationLM::estimateRigidTransformation`](analysis/estimation.md#registrationtransformationestimationlmestimaterigidtransformation) | 可独立检查从对应记录批量抽取权重或两端下标 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 27 | [`registration::TransformationEstimationPointToPlaneLLSWeighted::estimateRigidTransformation(cloud_src, cloud_tgt, correspondences)`](analysis/estimation.md#registrationtransformationestimationpointtoplanellsweightedestimaterigidtransformationcloud_src-cloud_tgt-correspondences) | 先核对[`registration::TransformationEstimationPointToPlaneLLSWeighted::estimateRigidTransformation(source_it, target_it, weights_it)`](analysis/estimation.md#registrationtransformationestimationpointtoplanellsweightedestimaterigidtransformationsource_it-target_it-weights_it)，再量本层增量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 28 | [`registration::TransformationEstimationPointToPlaneWeighted::estimateRigidTransformation`](analysis/estimation.md#registrationtransformationestimationpointtoplaneweightedestimaterigidtransformation) | 可独立检查从对应记录批量抽取权重或两端下标 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 29 | [`registration::TransformationEstimationPointToPointRobust::estimateRigidTransformation`](analysis/estimation.md#registrationtransformationestimationpointtopointrobustestimaterigidtransformation) | 可独立检查并行生成平方距离并合并尺度极值与权重统计 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 30 | [`registration::TransformationEstimationPointToPointRobust::computeWeighted3DCentroid`](analysis/estimation.md#registrationtransformationestimationpointtopointrobustcomputeweighted3dcentroid) | 可独立检查同时归约加权坐标和有效权重 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 31 | [`registration::TransformationEstimationSVDScale::getTransformationFromCorrelation`](analysis/scale.md#registrationtransformationestimationsvdscalegettransformationfromcorrelation) | 可独立检查按列融合旋转结果及尺度分子分母的归约 | 待安排 |  |
| 32 | [`registration::CorrespondenceRejectorOneToOne::getRemainingCorrespondences`](analysis/correspondence.md#registrationcorrespondencerejectoronetoonegetremainingcorrespondences) | 可独立检查排序后并行识别不同匹配号的首条有效记录 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 33 | [`registration::CorrespondenceRejectorVarTrimmed::getRemainingCorrespondences`](analysis/correspondence.md#registrationcorrespondencerejectorvartrimmedgetremainingcorrespondences) | 先核对[`registration::CorrespondenceRejectorVarTrimmed::optimizeInlierRatio`](analysis/correspondence.md#registrationcorrespondencerejectorvartrimmedoptimizeinlierratio)，再量本层增量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 34 | [`registration::TransformationEstimation2D::estimateRigidTransformation(迭代器)`](analysis/planar.md#registrationtransformationestimation2destimaterigidtransformation迭代器) | 可独立检查按对应点生成平面相关项，省去两份去中心矩阵 | 待安排 |  |
