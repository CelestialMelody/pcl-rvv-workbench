# RVV 优化待办

[模块总览](report.md) · [推荐清单](recommended.md)

先核实共用计算，再按验证难度安排独立入口，同一行覆盖分析节的全部推荐角度。

| 顺序 | 代表函数 | 排序依据与依赖 | 状态 | 完成说明 |
| --- | --- | --- | --- | --- |
| 1 | [`computePairFeatures`](analysis/pairs.md#computepairfeatures) | 多个路径共用，先建立逐项对照 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 2 | [`computeRGBPairFeatures`](analysis/pairs.md#computergbpairfeatures) | 多个路径共用，先建立逐项对照 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 3 | [`FPFHEstimation::weightPointSPFHSignature`](analysis/histogram.md#fpfhestimationweightpointspfhsignature) | 多个路径共用，先建立逐项对照 | 已完成 | 已接入按实际段长、箱块寄存器内累加与 double 分段归一的统一 RVV。完成非默认箱数、默认箱数和累加精度验证，接入四项原生回归。总箱数 3 或 4 的成本分流单列暂缓。[报告](../../topic/features/fpfh/report.md) |
| 4 | [`VFHEstimation::computePointSPFHSignature`](analysis/histogram.md#vfhestimationcomputepointspfhsignature) | 多个路径共用，先建立逐项对照 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 5 | [`features::computeApproximateCovariances`](analysis/moments.md#featurescomputeapproximatecovariances) | 可独立检查批量归一与定向网格法向或生成局部协方差 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 6 | [`CVFHEstimation::filterNormalsWithHighCurvature`](analysis/moments.md#cvfhestimationfilternormalswithhighcurvature) | 可独立检查按曲率掩码把输入下标稳定分成两组 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 7 | [`FPFHEstimation::computePointSPFHSignature`](analysis/histogram.md#fpfhestimationcomputepointspfhsignature) | 先核对[`computePairFeatures`](analysis/pairs.md#computepairfeatures)，再量本层增量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 8 | [`GFPFHEstimation::computeMeanHistogram`](analysis/histogram.md#gfpfhestimationcomputemeanhistogram) | 可独立检查按直方图维度求均值或交集分数 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 9 | [`GFPFHEstimation::computeHIKDistance`](analysis/histogram.md#gfpfhestimationcomputehikdistance) | 可独立检查按直方图维度求均值或交集分数 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 10 | [`IntegralImageNormalEstimation::computeFeature`](analysis/organized.md#integralimagenormalestimationcomputefeature) | 可独立检查批量检测右邻和下邻深度突变并初始化距离 | 待安排 |  |
| 11 | [`IntensityGradientEstimation::computePointIntensityGradient`](analysis/moments.md#intensitygradientestimationcomputepointintensitygradient) | 可独立检查批量生成中心偏差、投影与二阶积 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 12 | [`MomentInvariantsEstimation::computePointMomentInvariants(cloud, indices)`](analysis/moments.md#momentinvariantsestimationcomputepointmomentinvariantscloud-indices) | 可独立检查批量生成中心偏差、投影与二阶积 | 待安排 |  |
| 13 | [`MomentInvariantsEstimation::computePointMomentInvariants(cloud)`](analysis/moments.md#momentinvariantsestimationcomputepointmomentinvariantscloud) | 可独立检查批量生成中心偏差、投影与二阶积 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 14 | [`MomentOfInertiaEstimation::computeOBB`](analysis/moments.md#momentofinertiaestimationcomputeobb) | 可独立检查按点计算主轴投影、坐标矩或惯量贡献 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 15 | [`MomentOfInertiaEstimation::computeMeanValue`](analysis/moments.md#momentofinertiaestimationcomputemeanvalue) | 可独立检查按点计算主轴投影、坐标矩或惯量贡献 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 16 | [`MomentOfInertiaEstimation::computeCovarianceMatrix(covariance_matrix)`](analysis/moments.md#momentofinertiaestimationcomputecovariancematrixcovariance_matrix) | 可独立检查按点计算主轴投影、坐标矩或惯量贡献 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 17 | [`MomentOfInertiaEstimation::computeCovarianceMatrix(cloud, covariance_matrix)`](analysis/moments.md#momentofinertiaestimationcomputecovariancematrixcloud-covariance_matrix) | 多个路径共用，先建立逐项对照 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 18 | [`MomentOfInertiaEstimation::calculateMomentOfInertia`](analysis/moments.md#momentofinertiaestimationcalculatemomentofinertia) | 可独立检查按点计算主轴投影、坐标矩或惯量贡献 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 19 | [`MomentOfInertiaEstimation::getProjectedCloud`](analysis/moments.md#momentofinertiaestimationgetprojectedcloud) | 多个路径共用，先建立逐项对照 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 20 | [`MultiscaleFeaturePersistence::calculateMeanFeature`](analysis/histogram.md#multiscalefeaturepersistencecalculatemeanfeature) | 可独立检查沿特征维度累计均值或按尺度筛选偏差 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 21 | [`MultiscaleFeaturePersistence::extractUniqueFeatures`](analysis/histogram.md#multiscalefeaturepersistenceextractuniquefeatures) | 可独立检查沿特征维度累计均值或按尺度筛选偏差 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 22 | [`OURCVFHEstimation::filterNormalsWithHighCurvature`](analysis/moments.md#ourcvfhestimationfilternormalswithhighcurvature) | 可独立检查按曲率掩码把输入下标稳定分成两组 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 23 | [`PrincipalCurvaturesEstimation::computePointPrincipalCurvatures`](analysis/moments.md#principalcurvaturesestimationcomputepointprincipalcurvatures) | 可独立检查批量生成中心偏差、投影与二阶积 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 24 | [`ROPSEstimation::transformCloud`](analysis/moments.md#ropsestimationtransformcloud) | 可独立检查批量变换局部点并在旋转后同步求界 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 25 | [`ROPSEstimation::rotateCloud`](analysis/moments.md#ropsestimationrotatecloud) | 可独立检查批量变换局部点并在旋转后同步求界 | 待安排 |  |
| 26 | [`SHOTEstimationBase::normalizeHistogram`](analysis/histogram.md#shotestimationbasenormalizehistogram) | 可独立检查成批求描述子平方和并在第二遍缩放 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 27 | [`flipNormalTowardsNormalsMean`](analysis/moments.md#flipnormaltowardsnormalsmean) | 可独立检查批量累加参考法向 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 28 | [`features::computeApproximateNormals`](analysis/moments.md#featurescomputeapproximatenormals) | 可独立检查批量归一与定向网格法向或生成局部协方差 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 29 | [`ShapeContext3DEstimation::computePoint`](analysis/histogram.md#shapecontext3destimationcomputepoint) | 可独立检查成批求邻距最小和最大值及描述子分量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 30 | [`BOARDLocalReferenceFrameEstimation::normalDisambiguation`](analysis/moments.md#boardlocalreferenceframeestimationnormaldisambiguation) | 可独立检查成批聚集参考法向或邻点偏差并归约 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 31 | [`BRISK2DEstimation::compute`](analysis/brisk.md#brisk2destimationcompute) | 可独立检查批量提取强度并按采样对生成描述位 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 32 | [`CPPFEstimation::computeFeature`](analysis/pairs.md#cppfestimationcomputefeature) | 可独立检查跨目标点计算参考系变换与方向角输入 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 33 | [`DifferenceOfNormalsEstimation::computeFeature`](analysis/organized.md#differenceofnormalsestimationcomputefeature) | 可独立检查并行取两尺度法向差并求曲率 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 34 | [`ESFEstimation::computeESF`](analysis/esf.md#esfestimationcomputeesf) | 可独立检查归约已采样的距离极值并加权拼接及归一化直方图 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 35 | [`ESFEstimation::scale_points_unit_sphere`](analysis/esf.md#esfestimationscale_points_unit_sphere) | 可独立检查批量求去中心后到原点的最大距离 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 36 | [`GFPFHEstimation::computeDistanceHistogram`](analysis/histogram.md#gfpfhestimationcomputedistancehistogram) | 可独立检查先并行求距离范围再量化箱号 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 37 | [`GFPFHEstimation::getDominantLabel`](analysis/histogram.md#gfpfhestimationgetdominantlabel) | 可独立检查投票结束后批量寻找最大计数标签 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 38 | [`GRSDEstimation::computeFeature`](analysis/histogram.md#grsdestimationcomputefeature) | 可独立检查成批比较两个半径并生成简单类型 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 39 | [`IntegralImageNormalEstimation::initAverage3DGradientMethod`](analysis/organized.md#integralimagenormalestimationinitaverage3dgradientmethod) | 可独立检查同步生成水平与垂直三分量差分 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 40 | [`IntensitySpinEstimation::computeIntensitySpinImage`](analysis/histogram.md#intensityspinestimationcomputeintensityspinimage) | 可独立检查归约邻点强度范围并批量生成距离及强度箱坐标 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 41 | [`LinearLeastSquaresNormalEstimation::computeFeature`](analysis/organized.md#linearleastsquaresnormalestimationcomputefeature) | 可独立检查对多个中心同步累加深度窗口方程并归一化 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 42 | [`OrganizedEdgeBase::assignLabelIndices`](analysis/organized.md#organizededgebaseassignlabelindices) | 可独立检查按各边缘位分批压缩像素编号 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 43 | [`OrganizedEdgeFromRGB::extractEdges`](analysis/organized.md#organizededgefromrgbextractedges) | 可独立检查并行整理强度或法向输入并合并边缘标签 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 44 | [`OrganizedEdgeFromNormals::extractEdges`](analysis/organized.md#organizededgefromnormalsextractedges) | 可独立检查并行整理强度或法向输入并合并边缘标签 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 45 | [`PFHEstimation::computePointPFHSignature`](analysis/histogram.md#pfhestimationcomputepointpfhsignature) | 先核对[`computePairFeatures`](analysis/pairs.md#computepairfeatures)，再量本层增量 | 待安排 |  |
| 46 | [`PFHRGBEstimation::computePointPFHRGBSignature`](analysis/histogram.md#pfhrgbestimationcomputepointpfhrgbsignature) | 先核对[`computeRGBPairFeatures`](analysis/pairs.md#computergbpairfeatures)，再量本层增量 | 待安排 |  |
| 47 | [`PPFEstimation::computeFeature`](analysis/pairs.md#ppfestimationcomputefeature) | 先核对[`computePairFeatures`](analysis/pairs.md#computepairfeatures)，再量本层增量 | 待安排 |  |
| 48 | [`PPFRGBEstimation::computeFeature`](analysis/pairs.md#ppfrgbestimationcomputefeature) | 先核对[`computeRGBPairFeatures`](analysis/pairs.md#computergbpairfeatures)，再量本层增量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 49 | [`ROPSEstimation::computeFeature`](analysis/histogram.md#ropsestimationcomputefeature) | 可独立检查批量求描述子绝对值和并归一化 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 50 | [`ROPSEstimation::computeCentralMoments`](analysis/moments.md#ropsestimationcomputecentralmoments) | 可独立检查批量计算二维箱均值和中心矩 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 51 | [`SHOTEstimationBase::createBinDistanceShape`](analysis/histogram.md#shotestimationbasecreatebindistanceshape) | 可独立检查以局部轴点乘邻居法向并换算箱位置 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 52 | [`SHOTLocalReferenceFrameEstimation::getLocalRF`](analysis/moments.md#shotlocalreferenceframeestimationgetlocalrf) | 可独立检查成批聚集参考法向或邻点偏差并归约 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 53 | [`StatisticalMultiscaleInterestRegionExtraction::computeF`](analysis/feature-statistics.md#statisticalmultiscaleinterestregionextractioncomputef) | 可独立检查按测地距离矩阵行计算核贡献并累计点密度 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 54 | [`Narf::getBlurredSurfacePatch`](analysis/organized.md#narfgetblurredsurfacepatch) | 可独立检查分批读取积分图矩形角点并缩放表面片 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 55 | [`BoundaryEstimation::isBoundaryPoint(查询点)`](analysis/boundary.md#boundaryestimationisboundarypoint查询点) | 可独立检查批检有效邻点并归约相邻角差 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 56 | [`VFHEstimation::computeFeature`](analysis/viewpoint.md#vfhestimationcomputefeature) | 先核对[`VFHEstimation::computePointSPFHSignature`](analysis/histogram.md#vfhestimationcomputepointspfhsignature)，再量本层增量 | 待安排 |  |
| 57 | [`CRHEstimation::computeFeature`](analysis/viewpoint.md#crhestimationcomputefeature) | 先核对[`transformPointCloudWithNormals(cloud, Matrix4)`](../common/analysis/coordinates.md#transformpointcloudwithnormalscloud-matrix4)，再量本层增量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 58 | [`MomentOfInertiaEstimation::compute`](analysis/inertia-fusion.md#momentofinertiaestimationcompute) | 先核对[`MomentOfInertiaEstimation::getProjectedCloud`](analysis/moments.md#momentofinertiaestimationgetprojectedcloud)、[`MomentOfInertiaEstimation::computeCovarianceMatrix(cloud, covariance_matrix)`](analysis/moments.md#momentofinertiaestimationcomputecovariancematrixcloud-covariance_matrix)，再量本层增量 | 待安排 |  |
| 59 | [`ROPSEstimation::getDistributionMatrix`](analysis/projection-bins.md#ropsestimationgetdistributionmatrix) | 可独立检查成批计算两个轴的箱号及上端点修正 | 待安排 |  |
