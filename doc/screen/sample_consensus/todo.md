# RVV 优化待办

[模块总览](report.md) · [推荐清单](recommended.md)

先核实共用计算，再按验证难度安排独立入口，同一行覆盖分析节的全部推荐角度。

| 顺序 | 代表函数 | 排序依据与依赖 | 状态 | 完成说明 |
| --- | --- | --- | --- | --- |
| 1 | [`SampleConsensusModelTorus::projectPointToTorus`](analysis/normal.md#sampleconsensusmodeltorusprojectpointtotorus) | 多个路径共用，先建立逐项对照 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 2 | [`SampleConsensusModelNormalPlane::countWithinDistance`](analysis/normal.md#sampleconsensusmodelnormalplanecountwithindistance) | 先核对[`getAngle3D(Vector4f)`](../common/analysis/angles.md#getangle3dvector4f)，再量本层增量 | 部分完成 | 单位方向的索引计数已接入，临界值仍会多计或漏计，待核普通归一化、阈值窄化和复判。[报告](../../topic/sample_consensus/normal-plane/count-within-distance/report.md#临界点与总计数) · [锐角](../../topic/common/rvv-math/acos/report.md) · [字段](../../topic/common/rvv-point-kernel/report.md) |
| 3 | [`SampleConsensusModelPlane::countWithinDistance`](analysis/plane.md#sampleconsensusmodelplanecountwithindistance) | 输入与输出可单独构造，先验证广播平面系数并行求齐次点积绝对值 | 已完成 | V3 已接入 PCL 并提交，完成严格 double 阈值修正和兼容布局的跨步或索引分段/逐字段读取。18 项原生测试通过，实际预编译库恒等百万项取得 1.816 倍加速，递增非连续索引仍有退化。[报告](../../topic/sample_consensus/plane/count-within-distance/report.md) |
| 4 | [`SampleConsensusModelSphere::countWithinDistance`](analysis/radial.md#sampleconsensusmodelspherecountwithindistance) | 输入与输出可单独构造，先验证掩码判断平方距离是否在闭合环带内 | 已完成 | 索引球壳计数已接入，闭区间、平方次序、间隔字段与偏移越界回退已有对照。[报告](../../topic/sample_consensus/sphere/count-within-distance/report.md) · [字段](../../topic/common/rvv-point-kernel/report.md) |
| 5 | [`LeastMedianSquares::computeModel`](analysis/consensus.md#leastmediansquarescomputemodel) | 先核对[`computeMedian`](../common/analysis/order.md#computemedian)，再量本层增量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 6 | [`MaximumLikelihoodSampleConsensus::computeModel`](analysis/consensus.md#maximumlikelihoodsampleconsensuscomputemodel) | 可独立检查按块计算似然输入、更新后验和并收集最终内点 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 7 | [`MaximumLikelihoodSampleConsensus::computeMedianAbsoluteDeviation`](analysis/consensus.md#maximumlikelihoodsampleconsensuscomputemedianabsolutedeviation) | 可独立检查以中位点为中心成批生成距离平方 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 8 | [`MaximumLikelihoodSampleConsensus::getMinMax`](analysis/consensus.md#maximumlikelihoodsampleconsensusgetminmax) | 可独立检查聚集索引点同步求三轴边界 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 9 | [`MaximumLikelihoodSampleConsensus::computeMedian`](analysis/consensus.md#maximumlikelihoodsampleconsensuscomputemedian) | 可独立检查并行拆出三个坐标数组 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 10 | [`MEstimatorSampleConsensus::computeModel`](analysis/consensus.md#mestimatorsampleconsensuscomputemodel) | 可独立检查对距离截断求和、按需计数并压缩最终下标 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 11 | [`RandomizedMEstimatorSampleConsensus::computeModel`](analysis/consensus.md#randomizedmestimatorsampleconsensuscomputemodel) | 可独立检查对距离截断求和、按需计数并压缩最终下标 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 12 | [`SampleConsensusModelCircle2D::getDistancesToModel`](analysis/radial.md#sampleconsensusmodelcircle2dgetdistancestomodel) | 可独立检查批量开方并形成绝对径向差 | 待安排 |  |
| 13 | [`SampleConsensusModelCircle2D::selectWithinDistance`](analysis/radial.md#sampleconsensusmodelcircle2dselectwithindistance) | 可独立检查掩码判断平方距离是否在闭合环带内 | 待安排 |  |
| 14 | [`SampleConsensusModelCircle2D::countWithinDistance`](analysis/radial.md#sampleconsensusmodelcircle2dcountwithindistance) | 可独立检查掩码判断平方距离是否在闭合环带内 | 待安排 |  |
| 15 | [`SampleConsensusModelCircle2D::projectPoints`](analysis/projection.md#sampleconsensusmodelcircle2dprojectpoints) | 可独立检查广播模型参数并行计算多个内点的投影 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 16 | [`SampleConsensusModelCircle3D::getDistancesToModel`](analysis/radial.md#sampleconsensusmodelcircle3dgetdistancestomodel) | 可独立检查跨点投影到圆平面再求最近圆周点 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 17 | [`SampleConsensusModelCircle3D::selectWithinDistance`](analysis/radial.md#sampleconsensusmodelcircle3dselectwithindistance) | 可独立检查跨点投影到圆平面再求最近圆周点 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 18 | [`SampleConsensusModelCircle3D::countWithinDistance`](analysis/radial.md#sampleconsensusmodelcircle3dcountwithindistance) | 可独立检查跨点投影到圆平面再求最近圆周点 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 19 | [`SampleConsensusModelCircle3D::projectPoints`](analysis/projection.md#sampleconsensusmodelcircle3dprojectpoints) | 可独立检查广播模型参数并行计算多个内点的投影 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 20 | [`SampleConsensusModelCone::getDistancesToModel`](analysis/normal.md#sampleconsensusmodelconegetdistancestomodel) | 先核对[`getAngle3D(Vector4f)`](../common/analysis/angles.md#getangle3dvector4f)，再量本层增量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 21 | [`SampleConsensusModelCone::selectWithinDistance`](analysis/normal.md#sampleconsensusmodelconeselectwithindistance) | 先核对[`getAngle3D(Vector4f)`](../common/analysis/angles.md#getangle3dvector4f)，再量本层增量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 22 | [`SampleConsensusModelCone::countWithinDistance`](analysis/normal.md#sampleconsensusmodelconecountwithindistance) | 先核对[`getAngle3D(Vector4f)`](../common/analysis/angles.md#getangle3dvector4f)，再量本层增量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 23 | [`SampleConsensusModelCone::projectPoints`](analysis/projection.md#sampleconsensusmodelconeprojectpoints) | 可独立检查广播模型参数并行计算多个内点的投影 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 24 | [`SampleConsensusModelCylinder::getDistancesToModel`](analysis/normal.md#sampleconsensusmodelcylindergetdistancestomodel) | 先核对[`getAngle3D(Vector3f)`](../common/analysis/angles.md#getangle3dvector3f)，再量本层增量 | 待安排 |  |
| 25 | [`SampleConsensusModelCylinder::selectWithinDistance`](analysis/normal.md#sampleconsensusmodelcylinderselectwithindistance) | 先核对[`getAngle3D(Vector3f)`](../common/analysis/angles.md#getangle3dvector3f)，再量本层增量 | 待安排 |  |
| 26 | [`SampleConsensusModelCylinder::countWithinDistance`](analysis/normal.md#sampleconsensusmodelcylindercountwithindistance) | 先核对[`getAngle3D(Vector3f)`](../common/analysis/angles.md#getangle3dvector3f)，再量本层增量 | 待安排 |  |
| 27 | [`SampleConsensusModelCylinder::projectPoints`](analysis/projection.md#sampleconsensusmodelcylinderprojectpoints) | 可独立检查广播模型参数并行计算多个内点的投影 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 28 | [`SampleConsensusModelLine::getDistancesToModel`](analysis/plane.md#sampleconsensusmodellinegetdistancestomodel) | 可独立检查同批计算相对直线上一点的叉积模方 | 待安排 |  |
| 29 | [`SampleConsensusModelLine::selectWithinDistance`](analysis/plane.md#sampleconsensusmodellineselectwithindistance) | 可独立检查同批计算相对直线上一点的叉积模方 | 待安排 |  |
| 30 | [`SampleConsensusModelLine::countWithinDistance`](analysis/plane.md#sampleconsensusmodellinecountwithindistance) | 可独立检查同批计算相对直线上一点的叉积模方 | 待安排 |  |
| 31 | [`SampleConsensusModelLine::projectPoints`](analysis/projection.md#sampleconsensusmodellineprojectpoints) | 可独立检查广播模型参数并行计算多个内点的投影 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 32 | [`SampleConsensusModelNormalPlane::selectWithinDistance`](analysis/normal.md#sampleconsensusmodelnormalplaneselectwithindistance) | 先核对[`getAngle3D(Vector4f)`](../common/analysis/angles.md#getangle3dvector4f)，再量本层增量 | 部分完成 | 单位方向的下标与残差已同步压缩，待核非单位输入和临界归属差异。[报告](../../topic/sample_consensus/normal-plane/select-within-distance/report.md) · [临界复判](../../topic/sample_consensus/normal-plane/select-within-distance/deferred/threshold-recheck.md) · [锐角](../../topic/common/rvv-math/acos/report.md) · [字段](../../topic/common/rvv-point-kernel/report.md) |
| 33 | [`SampleConsensusModelNormalPlane::getDistancesToModel`](analysis/normal.md#sampleconsensusmodelnormalplanegetdistancestomodel) | 先核对[`getAngle3D(Vector4f)`](../common/analysis/angles.md#getangle3dvector4f)，再量本层增量 | 待安排 |  |
| 34 | [`SampleConsensusModelNormalSphere::selectWithinDistance`](analysis/normal.md#sampleconsensusmodelnormalsphereselectwithindistance) | 先核对[`getAngle3D(Vector4f)`](../common/analysis/angles.md#getangle3dvector4f)，再量本层增量 | 待安排 |  |
| 35 | [`SampleConsensusModelNormalSphere::countWithinDistance`](analysis/normal.md#sampleconsensusmodelnormalspherecountwithindistance) | 先核对[`getAngle3D(Vector4f)`](../common/analysis/angles.md#getangle3dvector4f)，再量本层增量 | 待安排 |  |
| 36 | [`SampleConsensusModelNormalSphere::getDistancesToModel`](analysis/normal.md#sampleconsensusmodelnormalspheregetdistancestomodel) | 先核对[`getAngle3D(Vector4f)`](../common/analysis/angles.md#getangle3dvector4f)，再量本层增量 | 待安排 |  |
| 37 | [`SampleConsensusModelPlane::getDistancesToModel`](analysis/plane.md#sampleconsensusmodelplanegetdistancestomodel) | 可独立检查广播平面系数并行求齐次点积绝对值 | 待安排 |  |
| 38 | [`SampleConsensusModelPlane::selectWithinDistance`](analysis/plane.md#sampleconsensusmodelplaneselectwithindistance) | 可独立检查广播平面系数并行求齐次点积绝对值 | 待安排 |  |
| 39 | [`SampleConsensusModelPlane::projectPoints`](analysis/projection.md#sampleconsensusmodelplaneprojectpoints) | 可独立检查广播模型参数并行计算多个内点的投影 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 40 | [`SampleConsensusModelRegistration::getDistancesToModel`](analysis/registration.md#sampleconsensusmodelregistrationgetdistancestomodel) | 可独立检查同时变换多个源点并求对应点残差 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 41 | [`SampleConsensusModelRegistration::selectWithinDistance`](analysis/registration.md#sampleconsensusmodelregistrationselectwithindistance) | 可独立检查同时变换多个源点并求对应点残差 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 42 | [`SampleConsensusModelRegistration::countWithinDistance`](analysis/registration.md#sampleconsensusmodelregistrationcountwithindistance) | 可独立检查同时变换多个源点并求对应点残差 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 43 | [`SampleConsensusModelRegistration2D::getDistancesToModel`](analysis/registration.md#sampleconsensusmodelregistration2dgetdistancestomodel) | 可独立检查批量变换、投影并求像素平方差 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 44 | [`SampleConsensusModelRegistration2D::selectWithinDistance`](analysis/registration.md#sampleconsensusmodelregistration2dselectwithindistance) | 可独立检查批量变换、投影并求像素平方差 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 45 | [`SampleConsensusModelRegistration2D::countWithinDistance`](analysis/registration.md#sampleconsensusmodelregistration2dcountwithindistance) | 可独立检查批量变换、投影并求像素平方差 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 46 | [`SampleConsensusModelSphere::getDistancesToModel`](analysis/radial.md#sampleconsensusmodelspheregetdistancestomodel) | 可独立检查批量开方并形成绝对径向差 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 47 | [`SampleConsensusModelSphere::selectWithinDistance`](analysis/radial.md#sampleconsensusmodelsphereselectwithindistance) | 可独立检查掩码判断平方距离是否在闭合环带内 | 待安排 |  |
| 48 | [`SampleConsensusModelSphere::projectPoints`](analysis/projection.md#sampleconsensusmodelsphereprojectpoints) | 可独立检查广播模型参数并行计算多个内点的投影 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 49 | [`SampleConsensusModelStick::getDistancesToModel`](analysis/plane.md#sampleconsensusmodelstickgetdistancestomodel) | 可独立检查成批计算棒模型轴距并区分距离带 | 待安排 |  |
| 50 | [`SampleConsensusModelStick::selectWithinDistance`](analysis/plane.md#sampleconsensusmodelstickselectwithindistance) | 可独立检查成批计算棒模型轴距并区分距离带 | 待安排 |  |
| 51 | [`SampleConsensusModelStick::countWithinDistance`](analysis/plane.md#sampleconsensusmodelstickcountwithindistance) | 可独立检查成批计算棒模型轴距并区分距离带 | 待安排 |  |
| 52 | [`SampleConsensusModelStick::projectPoints`](analysis/projection.md#sampleconsensusmodelstickprojectpoints) | 可独立检查广播模型参数并行计算多个内点的投影 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 53 | [`SampleConsensusModelTorus::getDistancesToModel`](analysis/curved.md#sampleconsensusmodeltorusgetdistancestomodel) | 先核对[`SampleConsensusModelTorus::projectPointToTorus`](analysis/normal.md#sampleconsensusmodeltorusprojectpointtotorus)，再量本层增量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 54 | [`SampleConsensusModelTorus::selectWithinDistance`](analysis/curved.md#sampleconsensusmodeltorusselectwithindistance) | 先核对[`SampleConsensusModelTorus::projectPointToTorus`](analysis/normal.md#sampleconsensusmodeltorusprojectpointtotorus)，再量本层增量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 55 | [`SampleConsensusModelTorus::countWithinDistance`](analysis/curved.md#sampleconsensusmodeltoruscountwithindistance) | 先核对[`SampleConsensusModelTorus::projectPointToTorus`](analysis/normal.md#sampleconsensusmodeltorusprojectpointtotorus)，再量本层增量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 56 | [`SampleConsensusModelTorus::projectPoints`](analysis/projection.md#sampleconsensusmodeltorusprojectpoints) | 先核对[`SampleConsensusModelTorus::projectPointToTorus`](analysis/normal.md#sampleconsensusmodeltorusprojectpointtotorus)，再量本层增量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 57 | [`SampleConsensusModelCone::optimizeModelCoefficients`](analysis/fitting.md#sampleconsensusmodelconeoptimizemodelcoefficients) | 可独立检查按内点下标成批拆出三个坐标数组 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 58 | [`SampleConsensusModelCylinder::optimizeModelCoefficients`](analysis/fitting.md#sampleconsensusmodelcylinderoptimizemodelcoefficients) | 可独立检查按内点下标成批拆出三个坐标数组 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 59 | [`SampleConsensusModelEllipse3D::optimizeModelCoefficients`](analysis/fitting.md#sampleconsensusmodelellipse3doptimizemodelcoefficients) | 可独立检查按内点下标成批拆出三个坐标数组 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 60 | [`SampleConsensusModelRegistration::estimateRigidTransformationSVD`](analysis/registration.md#sampleconsensusmodelregistrationestimaterigidtransformationsvd) | 可独立检查成批聚集源和目标并转换成双精度列 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 61 | [`SampleConsensusModelSphere::optimizeModelCoefficients`](analysis/fitting.md#sampleconsensusmodelsphereoptimizemodelcoefficients) | 可独立检查按内点下标成批拆出三个坐标数组 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 62 | [`SampleConsensusModelCircle2D::OptimizationFunctor::operator()`](analysis/fitting.md#sampleconsensusmodelcircle2doptimizationfunctoroperator) | 可独立检查按优化器样本序批量形成残差向量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 63 | [`SampleConsensusModelCircle3D::OptimizationFunctor::operator()`](analysis/fitting.md#sampleconsensusmodelcircle3doptimizationfunctoroperator) | 可独立检查按优化器样本序批量形成残差向量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 64 | [`SampleConsensusModelTorus::OptimizationFunctor::operator()`](analysis/fitting.md#sampleconsensusmodeltorusoptimizationfunctoroperator) | 可独立检查按优化器样本序批量形成残差向量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 65 | [`internal::optimizeModelCoefficientsCone::ConeOptimizationFunctor::operator()`](analysis/fitting.md#internaloptimizemodelcoefficientsconeconeoptimizationfunctoroperator) | 可独立检查融合坐标差、轴向乘积和范数计算 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 66 | [`internal::optimizeModelCoefficientsCylinder::CylinderOptimizationFunctor::operator()`](analysis/fitting.md#internaloptimizemodelcoefficientscylindercylinderoptimizationfunctoroperator) | 可独立检查融合坐标差、轴向乘积和范数计算 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 67 | [`internal::optimizeModelCoefficientsCylinder::CylinderOptimizationFunctor::df`](analysis/fitting.md#internaloptimizemodelcoefficientscylindercylinderoptimizationfunctordf) | 可独立检查融合坐标差、轴向乘积和范数计算 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
