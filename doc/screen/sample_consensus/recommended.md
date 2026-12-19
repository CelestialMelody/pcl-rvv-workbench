# 推荐优化

本组共 67 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 推荐理由 |
| --- | --- | --- | --- |
| [`LeastMedianSquares::computeModel`](analysis/consensus.md#leastmediansquarescomputemodel) | [`sample_consensus/include/pcl/sample_consensus/impl/lmeds.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/lmeds.hpp#L48) | 对最终距离表并行比较并压缩内点 | 中位数选模后仍有连续距离筛选。 |
| [`MaximumLikelihoodSampleConsensus::computeModel`](analysis/consensus.md#maximumlikelihoodsampleconsensuscomputemodel) | [`sample_consensus/include/pcl/sample_consensus/impl/mlesac.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/mlesac.hpp#L49) | 按块计算似然输入、更新后验和并收集最终内点 | 每轮混合比例固定后，各点概率项相互独立。 |
| [`MaximumLikelihoodSampleConsensus::computeMedianAbsoluteDeviation`](analysis/consensus.md#maximumlikelihoodsampleconsensuscomputemedianabsolutedeviation) | [`sample_consensus/include/pcl/sample_consensus/impl/mlesac.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/mlesac.hpp#L211) | 以中位点为中心成批生成距离平方 | 坐标中位数确定后同一中心供全表复用。 |
| [`MaximumLikelihoodSampleConsensus::getMinMax`](analysis/consensus.md#maximumlikelihoodsampleconsensusgetminmax) | [`sample_consensus/include/pcl/sample_consensus/impl/mlesac.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/mlesac.hpp#L236) | 聚集索引点同步求三轴边界 | 抽样范围在本次扫描中不改变。 |
| [`MaximumLikelihoodSampleConsensus::computeMedian`](analysis/consensus.md#maximumlikelihoodsampleconsensuscomputemedian) | [`sample_consensus/include/pcl/sample_consensus/impl/mlesac.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/mlesac.hpp#L260) | 并行拆出三个坐标数组 | 同一索引只需生成一次地址，三个分量可直接分流到连续输出。 |
| [`MEstimatorSampleConsensus::computeModel`](analysis/consensus.md#mestimatorsampleconsensuscomputemodel) | [`sample_consensus/include/pcl/sample_consensus/impl/msac.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/msac.hpp#L47) | 对距离截断求和、按需计数并压缩最终下标 | 评分数组已连续，改进模型的重扫和收尾都能按块比较。 |
| [`RandomizedMEstimatorSampleConsensus::computeModel`](analysis/consensus.md#randomizedmestimatorsampleconsensuscomputemodel) | [`sample_consensus/include/pcl/sample_consensus/impl/rmsac.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/rmsac.hpp#L47) | 对距离截断求和、按需计数并压缩最终下标 | 评分数组已连续，改进模型的重扫和收尾都能按块比较。 |
| [`SampleConsensusModelCircle2D::getDistancesToModel`](analysis/radial.md#sampleconsensusmodelcircle2dgetdistancestomodel) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp#L141) | 批量开方并形成绝对径向差 | 点与共同中心作差，距离数组可连续写回。 |
| [`SampleConsensusModelCircle2D::selectWithinDistance`](analysis/radial.md#sampleconsensusmodelcircle2dselectwithindistance) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp#L166) | 掩码判断平方距离是否在闭合环带内 | 上下界每次只算一次，大部分比较无需开方。 |
| [`SampleConsensusModelCircle2D::countWithinDistance`](analysis/radial.md#sampleconsensusmodelcircle2dcountwithindistance) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp#L204) | 掩码判断平方距离是否在闭合环带内 | 上下界每次只算一次，大部分比较无需开方。 |
| [`SampleConsensusModelCircle2D::projectPoints`](analysis/projection.md#sampleconsensusmodelcircle2dprojectpoints) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp#L354) | 广播模型参数并行计算多个内点的投影 | 每个内点使用固定模型，能合并坐标加载、乘加和结果写入。 |
| [`SampleConsensusModelCircle3D::getDistancesToModel`](analysis/radial.md#sampleconsensusmodelcircle3dgetdistancestomodel) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp#L138) | 跨点投影到圆平面再求最近圆周点 | 圆心、轴向和半径固定，每个归一化独立。 |
| [`SampleConsensusModelCircle3D::selectWithinDistance`](analysis/radial.md#sampleconsensusmodelcircle3dselectwithindistance) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp#L185) | 跨点投影到圆平面再求最近圆周点 | 圆心、轴向和半径固定，每个归一化独立。 |
| [`SampleConsensusModelCircle3D::countWithinDistance`](analysis/radial.md#sampleconsensusmodelcircle3dcountwithindistance) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp#L237) | 跨点投影到圆平面再求最近圆周点 | 圆心、轴向和半径固定，每个归一化独立。 |
| [`SampleConsensusModelCircle3D::projectPoints`](analysis/projection.md#sampleconsensusmodelcircle3dprojectpoints) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp#L316) | 广播模型参数并行计算多个内点的投影 | 每个内点使用固定模型，能合并坐标加载、乘加和结果写入。 |
| [`SampleConsensusModelCone::getDistancesToModel`](analysis/normal.md#sampleconsensusmodelconegetdistancestomodel) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp#L149) | 同批计算轴距和模型表面方向再加权 | 轴线参数共用，投影与法向夹角前的运算独立。 |
| [`SampleConsensusModelCone::selectWithinDistance`](analysis/normal.md#sampleconsensusmodelconeselectwithindistance) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp#L205) | 同批计算轴距和模型表面方向再加权 | 轴线参数共用，投影与法向夹角前的运算独立。 |
| [`SampleConsensusModelCone::countWithinDistance`](analysis/normal.md#sampleconsensusmodelconecountwithindistance) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp#L273) | 同批计算轴距和模型表面方向再加权 | 轴线参数共用，投影与法向夹角前的运算独立。 |
| [`SampleConsensusModelCone::optimizeModelCoefficients`](analysis/fitting.md#sampleconsensusmodelconeoptimizemodelcoefficients) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp#L331) | 按内点下标成批拆出三个坐标数组 | 求解前已有完整对应或内点列表，可分块抽取需要的字段，分别核对布局转换和求解输出。 |
| [`SampleConsensusModelCone::projectPoints`](analysis/projection.md#sampleconsensusmodelconeprojectpoints) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp#L375) | 广播模型参数并行计算多个内点的投影 | 每个内点使用固定模型，能合并坐标加载、乘加和结果写入。 |
| [`SampleConsensusModelCylinder::getDistancesToModel`](analysis/normal.md#sampleconsensusmodelcylindergetdistancestomodel) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp#L143) | 同批计算轴距和模型表面方向再加权 | 轴线参数共用，投影与法向夹角前的运算独立。 |
| [`SampleConsensusModelCylinder::selectWithinDistance`](analysis/normal.md#sampleconsensusmodelcylinderselectwithindistance) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp#L182) | 同批计算轴距和模型表面方向再加权 | 轴线参数共用，投影与法向夹角前的运算独立。 |
| [`SampleConsensusModelCylinder::countWithinDistance`](analysis/normal.md#sampleconsensusmodelcylindercountwithindistance) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp#L230) | 同批计算轴距和模型表面方向再加权 | 轴线参数共用，投影与法向夹角前的运算独立。 |
| [`SampleConsensusModelCylinder::optimizeModelCoefficients`](analysis/fitting.md#sampleconsensusmodelcylinderoptimizemodelcoefficients) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp#L268) | 按内点下标成批拆出三个坐标数组 | 求解前已有完整对应或内点列表，可分块抽取需要的字段，分别核对布局转换和求解输出。 |
| [`SampleConsensusModelCylinder::projectPoints`](analysis/projection.md#sampleconsensusmodelcylinderprojectpoints) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp#L312) | 广播模型参数并行计算多个内点的投影 | 每个内点使用固定模型，能合并坐标加载、乘加和结果写入。 |
| [`SampleConsensusModelEllipse3D::optimizeModelCoefficients`](analysis/fitting.md#sampleconsensusmodelellipse3doptimizemodelcoefficients) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp#L430) | 按内点下标成批拆出三个坐标数组 | 求解前已有完整对应或内点列表，可分块抽取需要的字段，分别核对布局转换和求解输出。 |
| [`SampleConsensusModelLine::getDistancesToModel`](analysis/plane.md#sampleconsensusmodellinegetdistancestomodel) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp#L106) | 同批计算相对直线上一点的叉积模方 | 方向固定，三分量乘减及平方和可跨点完成。 |
| [`SampleConsensusModelLine::selectWithinDistance`](analysis/plane.md#sampleconsensusmodellineselectwithindistance) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp#L134) | 同批计算相对直线上一点的叉积模方 | 方向固定，三分量乘减及平方和可跨点完成。 |
| [`SampleConsensusModelLine::countWithinDistance`](analysis/plane.md#sampleconsensusmodellinecountwithindistance) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp#L171) | 同批计算相对直线上一点的叉积模方 | 方向固定，三分量乘减及平方和可跨点完成。 |
| [`SampleConsensusModelLine::projectPoints`](analysis/projection.md#sampleconsensusmodellineprojectpoints) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp#L248) | 广播模型参数并行计算多个内点的投影 | 每个内点使用固定模型，能合并坐标加载、乘加和结果写入。 |
| [`SampleConsensusModelNormalPlane::selectWithinDistance`](analysis/normal.md#sampleconsensusmodelnormalplaneselectwithindistance) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_plane.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_plane.hpp#L48) | 同时计算平面距离、法向夹角输入和曲率权重 | 同一平面对应一批点和法向，权重随点独立变化。 |
| [`SampleConsensusModelNormalPlane::countWithinDistance`](analysis/normal.md#sampleconsensusmodelnormalplanecountwithindistance) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_plane.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_plane.hpp#L104) | 同时计算平面距离、法向夹角输入和曲率权重 | 同一平面对应一批点和法向，权重随点独立变化。 |
| [`SampleConsensusModelNormalPlane::getDistancesToModel`](analysis/normal.md#sampleconsensusmodelnormalplanegetdistancestomodel) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_plane.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_plane.hpp#L291) | 同时计算平面距离、法向夹角输入和曲率权重 | 同一平面对应一批点和法向，权重随点独立变化。 |
| [`SampleConsensusModelNormalSphere::selectWithinDistance`](analysis/normal.md#sampleconsensusmodelnormalsphereselectwithindistance) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_sphere.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_sphere.hpp#L48) | 按球心差向量并行求径向偏差与法向权重 | 径向分量可跨点归一，选择与计数还能先筛欧氏项。 |
| [`SampleConsensusModelNormalSphere::countWithinDistance`](analysis/normal.md#sampleconsensusmodelnormalspherecountwithindistance) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_sphere.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_sphere.hpp#L109) | 按球心差向量并行求径向偏差与法向权重 | 径向分量可跨点归一，选择与计数还能先筛欧氏项。 |
| [`SampleConsensusModelNormalSphere::getDistancesToModel`](analysis/normal.md#sampleconsensusmodelnormalspheregetdistancestomodel) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_sphere.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_sphere.hpp#L160) | 按球心差向量并行求径向偏差与法向权重 | 径向分量可跨点归一，选择与计数还能先筛欧氏项。 |
| [`SampleConsensusModelPlane::getDistancesToModel`](analysis/plane.md#sampleconsensusmodelplanegetdistancestomodel) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp#L121) | 广播平面系数并行求齐次点积绝对值 | 每个点只需三个坐标，常数项在整批复用。 |
| [`SampleConsensusModelPlane::selectWithinDistance`](analysis/plane.md#sampleconsensusmodelplaneselectwithindistance) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp#L152) | 广播平面系数并行求齐次点积绝对值 | 每个点只需三个坐标，常数项在整批复用。 |
| [`SampleConsensusModelPlane::countWithinDistance`](analysis/plane.md#sampleconsensusmodelplanecountwithindistance) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp#L190) | 广播平面系数并行求齐次点积绝对值 | 每个点只需三个坐标，常数项在整批复用。 |
| [`SampleConsensusModelPlane::projectPoints`](analysis/projection.md#sampleconsensusmodelplaneprojectpoints) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp#L363) | 广播模型参数并行计算多个内点的投影 | 每个内点使用固定模型，能合并坐标加载、乘加和结果写入。 |
| [`SampleConsensusModelRegistration::getDistancesToModel`](analysis/registration.md#sampleconsensusmodelregistrationgetdistancestomodel) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration.hpp#L100) | 同时变换多个源点并求对应点残差 | 变换系数复用，目标点可按对应下标聚集。 |
| [`SampleConsensusModelRegistration::selectWithinDistance`](analysis/registration.md#sampleconsensusmodelregistrationselectwithindistance) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration.hpp#L146) | 同时变换多个源点并求对应点残差 | 变换系数复用，目标点可按对应下标聚集。 |
| [`SampleConsensusModelRegistration::countWithinDistance`](analysis/registration.md#sampleconsensusmodelregistrationcountwithindistance) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration.hpp#L203) | 同时变换多个源点并求对应点残差 | 变换系数复用，目标点可按对应下标聚集。 |
| [`SampleConsensusModelRegistration::estimateRigidTransformationSVD`](analysis/registration.md#sampleconsensusmodelregistrationestimaterigidtransformationsvd) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration.hpp#L289) | 成批聚集源和目标并转换成双精度列 | 求解前已有完整对应或内点列表，可分块抽取需要的字段，分别核对布局转换和求解输出。 |
| [`SampleConsensusModelRegistration2D::getDistancesToModel`](analysis/registration.md#sampleconsensusmodelregistration2dgetdistancestomodel) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration_2d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration_2d.hpp#L66) | 批量变换、投影并求像素平方差 | 相机参数在整组对应点间共享，二维差值独立。 |
| [`SampleConsensusModelRegistration2D::selectWithinDistance`](analysis/registration.md#sampleconsensusmodelregistration2dselectwithindistance) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration_2d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration_2d.hpp#L120) | 批量变换、投影并求像素平方差 | 相机参数在整组对应点间共享，二维差值独立。 |
| [`SampleConsensusModelRegistration2D::countWithinDistance`](analysis/registration.md#sampleconsensusmodelregistration2dcountwithindistance) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration_2d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration_2d.hpp#L180) | 批量变换、投影并求像素平方差 | 相机参数在整组对应点间共享，二维差值独立。 |
| [`SampleConsensusModelSphere::getDistancesToModel`](analysis/radial.md#sampleconsensusmodelspheregetdistancestomodel) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp#L158) | 批量开方并形成绝对径向差 | 点与共同中心作差，距离数组可连续写回。 |
| [`SampleConsensusModelSphere::selectWithinDistance`](analysis/radial.md#sampleconsensusmodelsphereselectwithindistance) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp#L181) | 掩码判断平方距离是否在闭合环带内 | 上下界每次只算一次，大部分比较无需开方。 |
| [`SampleConsensusModelSphere::countWithinDistance`](analysis/radial.md#sampleconsensusmodelspherecountwithindistance) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp#L217) | 掩码判断平方距离是否在闭合环带内 | 普通计数已避免开方，批量计算三维差和平方和后只需两次闭界比较及命中位计数。 |
| [`SampleConsensusModelSphere::optimizeModelCoefficients`](analysis/fitting.md#sampleconsensusmodelsphereoptimizemodelcoefficients) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp#L336) | 按内点下标成批拆出三个坐标数组 | 求解前已有完整对应或内点列表，可分块抽取需要的字段，分别核对布局转换和求解输出。 |
| [`SampleConsensusModelSphere::projectPoints`](analysis/projection.md#sampleconsensusmodelsphereprojectpoints) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp#L373) | 广播模型参数并行计算多个内点的投影 | 每个内点使用固定模型，能合并坐标加载、乘加和结果写入。 |
| [`SampleConsensusModelStick::getDistancesToModel`](analysis/plane.md#sampleconsensusmodelstickgetdistancestomodel) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp#L106) | 成批计算棒模型轴距并区分距离带 | 同一轴距可供不同区间判断。 |
| [`SampleConsensusModelStick::selectWithinDistance`](analysis/plane.md#sampleconsensusmodelstickselectwithindistance) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp#L146) | 成批计算棒模型轴距并区分距离带 | 同一轴距可供不同区间判断。 |
| [`SampleConsensusModelStick::countWithinDistance`](analysis/plane.md#sampleconsensusmodelstickcountwithindistance) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp#L196) | 成批计算棒模型轴距并区分距离带 | 同一轴距可供不同区间判断。 |
| [`SampleConsensusModelStick::projectPoints`](analysis/projection.md#sampleconsensusmodelstickprojectpoints) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp#L294) | 广播模型参数并行计算多个内点的投影 | 每个内点使用固定模型，能合并坐标加载、乘加和结果写入。 |
| [`SampleConsensusModelTorus::getDistancesToModel`](analysis/curved.md#sampleconsensusmodeltorusgetdistancestomodel) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp#L274) | 批量求环面最近点并形成误差 | 共享环面投影以外，入口还要按点生成残差、判阈值或回写字段，按各自输出验收。 |
| [`SampleConsensusModelTorus::selectWithinDistance`](analysis/curved.md#sampleconsensusmodeltorusselectwithindistance) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp#L301) | 批量求环面最近点并形成误差 | 共享环面投影以外，入口还要按点生成残差、判阈值或回写字段，按各自输出验收。 |
| [`SampleConsensusModelTorus::countWithinDistance`](analysis/curved.md#sampleconsensusmodeltoruscountwithindistance) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp#L336) | 批量求环面最近点并形成误差 | 共享环面投影以外，入口还要按点生成残差、判阈值或回写字段，按各自输出验收。 |
| [`SampleConsensusModelTorus::projectPointToTorus`](analysis/normal.md#sampleconsensusmodeltorusprojectpointtotorus) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp#L412) | 同时求多点沿法向的圆环投影及两次归一化 | 环面求距、选择、计数和投影反复使用相同参数与归一化公式，可按逐点投影向量独立验收。 |
| [`SampleConsensusModelTorus::projectPoints`](analysis/projection.md#sampleconsensusmodeltorusprojectpoints) | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp#L471) | 广播模型参数并行计算多个内点的投影 | 共享环面投影以外，入口还要按点生成残差、判阈值或回写字段，按各自输出验收。 |
| [`SampleConsensusModelCircle2D::OptimizationFunctor::operator()`](analysis/fitting.md#sampleconsensusmodelcircle2doptimizationfunctoroperator) | [`sample_consensus/include/pcl/sample_consensus/sac_model_circle.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_circle.h#L267) | 按优化器样本序批量形成残差向量 | 一次求值共享参数，fvec 可顺序输出。 |
| [`SampleConsensusModelCircle3D::OptimizationFunctor::operator()`](analysis/fitting.md#sampleconsensusmodelcircle3doptimizationfunctoroperator) | [`sample_consensus/include/pcl/sample_consensus/sac_model_circle3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_circle3d.h#L234) | 按优化器样本序批量形成残差向量 | 一次求值共享参数，fvec 可顺序输出。 |
| [`SampleConsensusModelTorus::OptimizationFunctor::operator()`](analysis/fitting.md#sampleconsensusmodeltorusoptimizationfunctoroperator) | [`sample_consensus/include/pcl/sample_consensus/sac_model_torus.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_torus.h#L265) | 按优化器样本序批量形成残差向量 | 一次求值共享参数，fvec 可顺序输出。 |
| [`internal::optimizeModelCoefficientsCone::ConeOptimizationFunctor::operator()`](analysis/fitting.md#internaloptimizemodelcoefficientsconeconeoptimizationfunctoroperator) | [`sample_consensus/src/sac_model_cone.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/src/sac_model_cone.cpp#L58) | 融合坐标差、轴向乘积和范数计算 | 具名 Eigen 动态数组保存中间向量，分块融合可减少写回和重读，须对照普通构建的实际物化。 |
| [`internal::optimizeModelCoefficientsCylinder::CylinderOptimizationFunctor::operator()`](analysis/fitting.md#internaloptimizemodelcoefficientscylindercylinderoptimizationfunctoroperator) | [`sample_consensus/src/sac_model_cylinder.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/src/sac_model_cylinder.cpp#L60) | 融合坐标差、轴向乘积和范数计算 | 具名 Eigen 动态数组保存中间向量，分块融合可减少写回和重读，须对照普通构建的实际物化。 |
| [`internal::optimizeModelCoefficientsCylinder::CylinderOptimizationFunctor::df`](analysis/fitting.md#internaloptimizemodelcoefficientscylindercylinderoptimizationfunctordf) | [`sample_consensus/src/sac_model_cylinder.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/src/sac_model_cylinder.cpp#L77) | 融合坐标差、轴向乘积和范数计算 | 具名 Eigen 动态数组保存中间向量，分块融合可减少写回和重读，须对照普通构建的实际物化。 |

## 定义归属

### `LeastMedianSquares::computeModel`

`sample_consensus/include/pcl/sample_consensus/impl/lmeds.hpp`

- 代表函数　[`template <typename PointT> bool pcl::LeastMedianSquares<PointT>::computeModel (int debug_verbosity_level)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/lmeds.hpp#L48)

### `MaximumLikelihoodSampleConsensus::computeModel`

`sample_consensus/include/pcl/sample_consensus/impl/mlesac.hpp`

- 代表函数　[`template <typename PointT> bool pcl::MaximumLikelihoodSampleConsensus<PointT>::computeModel (int debug_verbosity_level)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/mlesac.hpp#L49)

### `MaximumLikelihoodSampleConsensus::computeMedianAbsoluteDeviation`

`sample_consensus/include/pcl/sample_consensus/impl/mlesac.hpp`

- 代表函数　[`template <typename PointT> double pcl::MaximumLikelihoodSampleConsensus<PointT>::computeMedianAbsoluteDeviation ( const PointCloudConstPtr &cloud, const IndicesPtr &indices, double sigma) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/mlesac.hpp#L211)

### `MaximumLikelihoodSampleConsensus::getMinMax`

`sample_consensus/include/pcl/sample_consensus/impl/mlesac.hpp`

- 代表函数　[`template <typename PointT> void pcl::MaximumLikelihoodSampleConsensus<PointT>::getMinMax ( const PointCloudConstPtr &cloud, const IndicesPtr &indices, Eigen::Vector4f &min_p, Eigen::Vector4f &max_p) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/mlesac.hpp#L236)

### `MaximumLikelihoodSampleConsensus::computeMedian`

`sample_consensus/include/pcl/sample_consensus/impl/mlesac.hpp`

- 代表函数　[`template <typename PointT> void pcl::MaximumLikelihoodSampleConsensus<PointT>::computeMedian ( const PointCloudConstPtr &cloud, const IndicesPtr &indices, Eigen::Vector4f &median) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/mlesac.hpp#L260)

### `MEstimatorSampleConsensus::computeModel`

`sample_consensus/include/pcl/sample_consensus/impl/msac.hpp`

- 代表函数　[`template <typename PointT> bool pcl::MEstimatorSampleConsensus<PointT>::computeModel (int debug_verbosity_level)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/msac.hpp#L47)

### `RandomizedMEstimatorSampleConsensus::computeModel`

`sample_consensus/include/pcl/sample_consensus/impl/rmsac.hpp`

- 代表函数　[`template <typename PointT> bool pcl::RandomizedMEstimatorSampleConsensus<PointT>::computeModel (int debug_verbosity_level)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/rmsac.hpp#L47)

### `SampleConsensusModelCircle2D::getDistancesToModel`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp`

- 代表函数　[`template <typename PointT> void pcl::SampleConsensusModelCircle2D<PointT>::getDistancesToModel (const Eigen::VectorXf &model_coefficients, std::vector<double> &distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp#L141)

### `SampleConsensusModelCircle2D::selectWithinDistance`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp`

- 代表函数　[`template <typename PointT> void pcl::SampleConsensusModelCircle2D<PointT>::selectWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold, Indices &inliers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp#L166)

### `SampleConsensusModelCircle2D::countWithinDistance`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp`

- x86 分组距离助手　[`template <typename PointT> inline __m256 pcl::SampleConsensusModelCircle2D<PointT>::sqr_dist8 (const std::size_t i, const __m256 a_vec, const __m256 b_vec) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp#L120)
- x86 分组距离助手　[`template <typename PointT> inline __m128 pcl::SampleConsensusModelCircle2D<PointT>::sqr_dist4 (const std::size_t i, const __m128 a_vec, const __m128 b_vec) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp#L130)
- 代表函数　[`template <typename PointT> std::size_t pcl::SampleConsensusModelCircle2D<PointT>::countWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp#L204)
- 普通计数及 x86 尾部　[`template <typename PointT> std::size_t pcl::SampleConsensusModelCircle2D<PointT>::countWithinDistanceStandard ( const Eigen::VectorXf &model_coefficients, const double threshold, std::size_t i) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp#L222)
- x86 分组计数参照　[`template <typename PointT> std::size_t pcl::SampleConsensusModelCircle2D<PointT>::countWithinDistanceSSE ( const Eigen::VectorXf &model_coefficients, const double threshold, std::size_t i) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp#L246)
- x86 分组计数参照　[`template <typename PointT> std::size_t pcl::SampleConsensusModelCircle2D<PointT>::countWithinDistanceAVX ( const Eigen::VectorXf &model_coefficients, const double threshold, std::size_t i) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp#L281)

### `SampleConsensusModelCircle2D::projectPoints`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp`

- 代表函数　[`template <typename PointT> void pcl::SampleConsensusModelCircle2D<PointT>::projectPoints ( const Indices &inliers, const Eigen::VectorXf &model_coefficients, PointCloud &projected_points, bool copy_data_fields) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp#L354)

### `SampleConsensusModelCircle3D::getDistancesToModel`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp`

- 代表函数　[`template <typename PointT> void pcl::SampleConsensusModelCircle3D<PointT>::getDistancesToModel (const Eigen::VectorXf &model_coefficients, std::vector<double> &distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp#L138)

### `SampleConsensusModelCircle3D::selectWithinDistance`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp`

- 代表函数　[`template <typename PointT> void pcl::SampleConsensusModelCircle3D<PointT>::selectWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold, Indices &inliers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp#L185)

### `SampleConsensusModelCircle3D::countWithinDistance`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp`

- 代表函数　[`template <typename PointT> std::size_t pcl::SampleConsensusModelCircle3D<PointT>::countWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp#L237)

### `SampleConsensusModelCircle3D::projectPoints`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp`

- 代表函数　[`template <typename PointT> void pcl::SampleConsensusModelCircle3D<PointT>::projectPoints ( const Indices &inliers, const Eigen::VectorXf &model_coefficients, PointCloud &projected_points, bool copy_data_fields) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp#L316)

### `SampleConsensusModelCone::getDistancesToModel`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp`

- 代表函数　[`template <typename PointT, typename PointNT> void pcl::SampleConsensusModelCone<PointT, PointNT>::getDistancesToModel ( const Eigen::VectorXf &model_coefficients, std::vector<double> &distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp#L149)

### `SampleConsensusModelCone::selectWithinDistance`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp`

- 代表函数　[`template <typename PointT, typename PointNT> void pcl::SampleConsensusModelCone<PointT, PointNT>::selectWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold, Indices &inliers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp#L205)

### `SampleConsensusModelCone::countWithinDistance`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp`

- 代表函数　[`template <typename PointT, typename PointNT> std::size_t pcl::SampleConsensusModelCone<PointT, PointNT>::countWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp#L273)

### `SampleConsensusModelCone::optimizeModelCoefficients`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp`

- 代表函数　[`template <typename PointT, typename PointNT> void pcl::SampleConsensusModelCone<PointT, PointNT>::optimizeModelCoefficients ( const Indices &inliers, const Eigen::VectorXf &model_coefficients, Eigen::VectorXf &optimized_coefficients) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp#L331)

### `SampleConsensusModelCone::projectPoints`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp`

- 代表函数　[`template <typename PointT, typename PointNT> void pcl::SampleConsensusModelCone<PointT, PointNT>::projectPoints ( const Indices &inliers, const Eigen::VectorXf &model_coefficients, PointCloud &projected_points, bool copy_data_fields) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp#L375)

### `SampleConsensusModelCylinder::getDistancesToModel`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp`

- 代表函数　[`template <typename PointT, typename PointNT> void pcl::SampleConsensusModelCylinder<PointT, PointNT>::getDistancesToModel ( const Eigen::VectorXf &model_coefficients, std::vector<double> &distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp#L143)

### `SampleConsensusModelCylinder::selectWithinDistance`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp`

- 代表函数　[`template <typename PointT, typename PointNT> void pcl::SampleConsensusModelCylinder<PointT, PointNT>::selectWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold, Indices &inliers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp#L182)

### `SampleConsensusModelCylinder::countWithinDistance`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp`

- 代表函数　[`template <typename PointT, typename PointNT> std::size_t pcl::SampleConsensusModelCylinder<PointT, PointNT>::countWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp#L230)

### `SampleConsensusModelCylinder::optimizeModelCoefficients`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp`

- 代表函数　[`template <typename PointT, typename PointNT> void pcl::SampleConsensusModelCylinder<PointT, PointNT>::optimizeModelCoefficients ( const Indices &inliers, const Eigen::VectorXf &model_coefficients, Eigen::VectorXf &optimized_coefficients) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp#L268)

### `SampleConsensusModelCylinder::projectPoints`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp`

- 代表函数　[`template <typename PointT, typename PointNT> void pcl::SampleConsensusModelCylinder<PointT, PointNT>::projectPoints ( const Indices &inliers, const Eigen::VectorXf &model_coefficients, PointCloud &projected_points, bool copy_data_fields) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp#L312)

### `SampleConsensusModelEllipse3D::optimizeModelCoefficients`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp`

- 代表函数　[`template <typename PointT> void pcl::SampleConsensusModelEllipse3D<PointT>::optimizeModelCoefficients ( const Indices &inliers, const Eigen::VectorXf &model_coefficients, Eigen::VectorXf &optimized_coefficients) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp#L430)

### `SampleConsensusModelLine::getDistancesToModel`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp`

- 代表函数　[`template <typename PointT> void pcl::SampleConsensusModelLine<PointT>::getDistancesToModel ( const Eigen::VectorXf &model_coefficients, std::vector<double> &distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp#L106)

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_parallel_line.hpp`

- 约束检查后转交基础模型　[`template <typename PointT> void pcl::SampleConsensusModelParallelLine<PointT>::getDistancesToModel ( const Eigen::VectorXf &model_coefficients, std::vector<double> &distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_parallel_line.hpp#L77)

### `SampleConsensusModelLine::selectWithinDistance`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp`

- 代表函数　[`template <typename PointT> void pcl::SampleConsensusModelLine<PointT>::selectWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold, Indices &inliers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp#L134)

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_parallel_line.hpp`

- 约束检查后转交基础模型　[`template <typename PointT> void pcl::SampleConsensusModelParallelLine<PointT>::selectWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold, Indices &inliers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_parallel_line.hpp#L48)

### `SampleConsensusModelLine::countWithinDistance`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp`

- 代表函数　[`template <typename PointT> std::size_t pcl::SampleConsensusModelLine<PointT>::countWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp#L171)

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_parallel_line.hpp`

- 约束检查后转交基础模型　[`template <typename PointT> std::size_t pcl::SampleConsensusModelParallelLine<PointT>::countWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_parallel_line.hpp#L63)

### `SampleConsensusModelLine::projectPoints`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp`

- 代表函数　[`template <typename PointT> void pcl::SampleConsensusModelLine<PointT>::projectPoints ( const Indices &inliers, const Eigen::VectorXf &model_coefficients, PointCloud &projected_points, bool copy_data_fields) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp#L248)

### `SampleConsensusModelNormalPlane::selectWithinDistance`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_plane.hpp`

- 代表函数　[`template <typename PointT, typename PointNT> void pcl::SampleConsensusModelNormalPlane<PointT, PointNT>::selectWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold, Indices &inliers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_plane.hpp#L48)

### `SampleConsensusModelNormalPlane::countWithinDistance`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_plane.hpp`

- 代表函数　[`template <typename PointT, typename PointNT> std::size_t pcl::SampleConsensusModelNormalPlane<PointT, PointNT>::countWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_plane.hpp#L104)
- 普通计数及 x86 尾部　[`template <typename PointT, typename PointNT> std::size_t pcl::SampleConsensusModelNormalPlane<PointT, PointNT>::countWithinDistanceStandard ( const Eigen::VectorXf &model_coefficients, const double threshold, std::size_t i) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_plane.hpp#L128)
- x86 分组计数参照　[`template <typename PointT, typename PointNT> std::size_t pcl::SampleConsensusModelNormalPlane<PointT, PointNT>::countWithinDistanceSSE ( const Eigen::VectorXf &model_coefficients, const double threshold, std::size_t i) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_plane.hpp#L166)
- x86 分组计数参照　[`template <typename PointT, typename PointNT> std::size_t pcl::SampleConsensusModelNormalPlane<PointT, PointNT>::countWithinDistanceAVX ( const Eigen::VectorXf &model_coefficients, const double threshold, std::size_t i) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_plane.hpp#L219)

### `SampleConsensusModelNormalPlane::getDistancesToModel`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_plane.hpp`

- 代表函数　[`template <typename PointT, typename PointNT> void pcl::SampleConsensusModelNormalPlane<PointT, PointNT>::getDistancesToModel ( const Eigen::VectorXf &model_coefficients, std::vector<double> &distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_plane.hpp#L291)

### `SampleConsensusModelNormalSphere::selectWithinDistance`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_sphere.hpp`

- 代表函数　[`template <typename PointT, typename PointNT> void pcl::SampleConsensusModelNormalSphere<PointT, PointNT>::selectWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold, Indices &inliers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_sphere.hpp#L48)

### `SampleConsensusModelNormalSphere::countWithinDistance`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_sphere.hpp`

- 代表函数　[`template <typename PointT, typename PointNT> std::size_t pcl::SampleConsensusModelNormalSphere<PointT, PointNT>::countWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_sphere.hpp#L109)

### `SampleConsensusModelNormalSphere::getDistancesToModel`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_sphere.hpp`

- 代表函数　[`template <typename PointT, typename PointNT> void pcl::SampleConsensusModelNormalSphere<PointT, PointNT>::getDistancesToModel ( const Eigen::VectorXf &model_coefficients, std::vector<double> &distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_sphere.hpp#L160)

### `SampleConsensusModelPlane::getDistancesToModel`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_parallel_plane.hpp`

- 约束检查后转交基础模型　[`template <typename PointT> void pcl::SampleConsensusModelParallelPlane<PointT>::getDistancesToModel ( const Eigen::VectorXf &model_coefficients, std::vector<double> &distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_parallel_plane.hpp#L76)

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_perpendicular_plane.hpp`

- 约束检查后转交基础模型　[`template <typename PointT> void pcl::SampleConsensusModelPerpendicularPlane<PointT>::getDistancesToModel ( const Eigen::VectorXf &model_coefficients, std::vector<double> &distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_perpendicular_plane.hpp#L77)

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp`

- 代表函数　[`template <typename PointT> void pcl::SampleConsensusModelPlane<PointT>::getDistancesToModel ( const Eigen::VectorXf &model_coefficients, std::vector<double> &distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp#L121)

### `SampleConsensusModelPlane::selectWithinDistance`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_parallel_plane.hpp`

- 约束检查后转交基础模型　[`template <typename PointT> void pcl::SampleConsensusModelParallelPlane<PointT>::selectWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold, Indices &inliers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_parallel_plane.hpp#L47)

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_perpendicular_plane.hpp`

- 约束检查后转交基础模型　[`template <typename PointT> void pcl::SampleConsensusModelPerpendicularPlane<PointT>::selectWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold, Indices &inliers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_perpendicular_plane.hpp#L48)

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp`

- 代表函数　[`template <typename PointT> void pcl::SampleConsensusModelPlane<PointT>::selectWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold, Indices &inliers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp#L152)

### `SampleConsensusModelPlane::countWithinDistance`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_parallel_plane.hpp`

- 约束检查后转交基础模型　[`template <typename PointT> std::size_t pcl::SampleConsensusModelParallelPlane<PointT>::countWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_parallel_plane.hpp#L62)

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_perpendicular_plane.hpp`

- 约束检查后转交基础模型　[`template <typename PointT> std::size_t pcl::SampleConsensusModelPerpendicularPlane<PointT>::countWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_perpendicular_plane.hpp#L63)

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp`

- 代表函数　[`template <typename PointT> std::size_t pcl::SampleConsensusModelPlane<PointT>::countWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp#L190)
- 普通计数及 x86 尾部　[`template <typename PointT> std::size_t pcl::SampleConsensusModelPlane<PointT>::countWithinDistanceStandard ( const Eigen::VectorXf &model_coefficients, const double threshold, std::size_t i) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp#L210)
- x86 分组计数参照　[`template <typename PointT> std::size_t pcl::SampleConsensusModelPlane<PointT>::countWithinDistanceSSE ( const Eigen::VectorXf &model_coefficients, const double threshold, std::size_t i) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp#L234)
- x86 分组计数参照　[`template <typename PointT> std::size_t pcl::SampleConsensusModelPlane<PointT>::countWithinDistanceAVX ( const Eigen::VectorXf &model_coefficients, const double threshold, std::size_t i) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp#L269)

`sample_consensus/include/pcl/sample_consensus/sac_model_plane.h`

- x86 分组距离助手　[`inline __m256 pcl::SampleConsensusModelPlane::dist8 (const std::size_t i, const __m256 &a_vec, const __m256 &b_vec, const __m256 &c_vec, const __m256 &d_vec, const __m256 &abs_help) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_plane.h#L299)
- x86 分组距离助手　[`inline __m128 pcl::SampleConsensusModelPlane::dist4 (const std::size_t i, const __m128 &a_vec, const __m128 &b_vec, const __m128 &c_vec, const __m128 &d_vec, const __m128 &abs_help) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_plane.h#L312)

### `SampleConsensusModelPlane::projectPoints`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp`

- 代表函数　[`template <typename PointT> void pcl::SampleConsensusModelPlane<PointT>::projectPoints ( const Indices &inliers, const Eigen::VectorXf &model_coefficients, PointCloud &projected_points, bool copy_data_fields) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp#L363)

### `SampleConsensusModelRegistration::getDistancesToModel`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration.hpp`

- 代表函数　[`template <typename PointT> void pcl::SampleConsensusModelRegistration<PointT>::getDistancesToModel (const Eigen::VectorXf &model_coefficients, std::vector<double> &distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration.hpp#L100)

### `SampleConsensusModelRegistration::selectWithinDistance`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration.hpp`

- 代表函数　[`template <typename PointT> void pcl::SampleConsensusModelRegistration<PointT>::selectWithinDistance (const Eigen::VectorXf &model_coefficients, const double threshold, Indices &inliers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration.hpp#L146)

### `SampleConsensusModelRegistration::countWithinDistance`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration.hpp`

- 代表函数　[`template <typename PointT> std::size_t pcl::SampleConsensusModelRegistration<PointT>::countWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration.hpp#L203)

### `SampleConsensusModelRegistration::estimateRigidTransformationSVD`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration.hpp`

- 代表函数　[`template <typename PointT> void pcl::SampleConsensusModelRegistration<PointT>::estimateRigidTransformationSVD ( const pcl::PointCloud<PointT> &cloud_src, const Indices &indices_src, const pcl::PointCloud<PointT> &cloud_tgt, const Indices &indices_tgt, Eigen::VectorXf &transform) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration.hpp#L289)

### `SampleConsensusModelRegistration2D::getDistancesToModel`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration_2d.hpp`

- 代表函数　[`template <typename PointT> void pcl::SampleConsensusModelRegistration2D<PointT>::getDistancesToModel (const Eigen::VectorXf &model_coefficients, std::vector<double> &distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration_2d.hpp#L66)

### `SampleConsensusModelRegistration2D::selectWithinDistance`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration_2d.hpp`

- 代表函数　[`template <typename PointT> void pcl::SampleConsensusModelRegistration2D<PointT>::selectWithinDistance (const Eigen::VectorXf &model_coefficients, const double threshold, Indices &inliers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration_2d.hpp#L120)

### `SampleConsensusModelRegistration2D::countWithinDistance`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration_2d.hpp`

- 代表函数　[`template <typename PointT> std::size_t pcl::SampleConsensusModelRegistration2D<PointT>::countWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration_2d.hpp#L180)

### `SampleConsensusModelSphere::getDistancesToModel`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp`

- 代表函数　[`template <typename PointT> void pcl::SampleConsensusModelSphere<PointT>::getDistancesToModel ( const Eigen::VectorXf &model_coefficients, std::vector<double> &distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp#L158)

### `SampleConsensusModelSphere::selectWithinDistance`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp`

- 代表函数　[`template <typename PointT> void pcl::SampleConsensusModelSphere<PointT>::selectWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold, Indices &inliers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp#L181)

### `SampleConsensusModelSphere::countWithinDistance`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp`

- x86 分组距离助手　[`template <typename PointT> inline __m256 pcl::SampleConsensusModelSphere<PointT>::sqr_dist8 (const std::size_t i, const __m256 a_vec, const __m256 b_vec, const __m256 c_vec) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp#L135)
- x86 分组距离助手　[`template <typename PointT> inline __m128 pcl::SampleConsensusModelSphere<PointT>::sqr_dist4 (const std::size_t i, const __m128 a_vec, const __m128 b_vec, const __m128 c_vec) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp#L146)
- 代表函数　[`template <typename PointT> std::size_t pcl::SampleConsensusModelSphere<PointT>::countWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp#L217)
- 普通计数及 x86 尾部　[`template <typename PointT> std::size_t pcl::SampleConsensusModelSphere<PointT>::countWithinDistanceStandard ( const Eigen::VectorXf &model_coefficients, const double threshold, std::size_t i) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp#L235)
- x86 分组计数参照　[`template <typename PointT> std::size_t pcl::SampleConsensusModelSphere<PointT>::countWithinDistanceSSE ( const Eigen::VectorXf &model_coefficients, const double threshold, std::size_t i) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp#L257)
- x86 分组计数参照　[`template <typename PointT> std::size_t pcl::SampleConsensusModelSphere<PointT>::countWithinDistanceAVX ( const Eigen::VectorXf &model_coefficients, const double threshold, std::size_t i) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp#L293)

### `SampleConsensusModelSphere::optimizeModelCoefficients`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp`

- 代表函数　[`template <typename PointT> void pcl::SampleConsensusModelSphere<PointT>::optimizeModelCoefficients ( const Indices &inliers, const Eigen::VectorXf &model_coefficients, Eigen::VectorXf &optimized_coefficients) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp#L336)

### `SampleConsensusModelSphere::projectPoints`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp`

- 代表函数　[`template <typename PointT> void pcl::SampleConsensusModelSphere<PointT>::projectPoints ( const Indices &inliers, const Eigen::VectorXf &model_coefficients, PointCloud &projected_points, bool copy_data_fields) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp#L373)

### `SampleConsensusModelStick::getDistancesToModel`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp`

- 代表函数　[`template <typename PointT> void pcl::SampleConsensusModelStick<PointT>::getDistancesToModel ( const Eigen::VectorXf &model_coefficients, std::vector<double> &distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp#L106)

### `SampleConsensusModelStick::selectWithinDistance`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp`

- 代表函数　[`template <typename PointT> void pcl::SampleConsensusModelStick<PointT>::selectWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold, Indices &inliers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp#L146)

### `SampleConsensusModelStick::countWithinDistance`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp`

- 代表函数　[`template <typename PointT> std::size_t pcl::SampleConsensusModelStick<PointT>::countWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp#L196)

### `SampleConsensusModelStick::projectPoints`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp`

- 代表函数　[`template <typename PointT> void pcl::SampleConsensusModelStick<PointT>::projectPoints ( const Indices &inliers, const Eigen::VectorXf &model_coefficients, PointCloud &projected_points, bool copy_data_fields) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp#L294)

### `SampleConsensusModelTorus::getDistancesToModel`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp`

- 代表函数　[`template <typename PointT, typename PointNT> void pcl::SampleConsensusModelTorus<PointT, PointNT>::getDistancesToModel( const Eigen::VectorXf& model_coefficients, std::vector<double>& distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp#L274)

### `SampleConsensusModelTorus::selectWithinDistance`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp`

- 代表函数　[`template <typename PointT, typename PointNT> void pcl::SampleConsensusModelTorus<PointT, PointNT>::selectWithinDistance( const Eigen::VectorXf& model_coefficients, const double threshold, Indices& inliers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp#L301)

### `SampleConsensusModelTorus::countWithinDistance`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp`

- 代表函数　[`template <typename PointT, typename PointNT> std::size_t pcl::SampleConsensusModelTorus<PointT, PointNT>::countWithinDistance( const Eigen::VectorXf& model_coefficients, const double threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp#L336)

### `SampleConsensusModelTorus::projectPointToTorus`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp`

- 代表函数　[`template <typename PointT, typename PointNT> void pcl::SampleConsensusModelTorus<PointT, PointNT>::projectPointToTorus( const Eigen::Vector3f& p_in, const Eigen::Vector3f& p_n, const Eigen::VectorXf& model_coefficients, Eigen::Vector3f& pt_out) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp#L412)

### `SampleConsensusModelTorus::projectPoints`

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp`

- 代表函数　[`template <typename PointT, typename PointNT> void pcl::SampleConsensusModelTorus<PointT, PointNT>::projectPoints( const Indices& inliers, const Eigen::VectorXf& model_coefficients, PointCloud& projected_points, bool copy_data_fields) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp#L471)

### `SampleConsensusModelCircle2D::OptimizationFunctor::operator()`

`sample_consensus/include/pcl/sample_consensus/sac_model_circle.h`

- 代表函数　[`int pcl::SampleConsensusModelCircle2D::OptimizationFunctor::operator() (const Eigen::VectorXf &x, Eigen::VectorXf &fvec) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_circle.h#L267)

### `SampleConsensusModelCircle3D::OptimizationFunctor::operator()`

`sample_consensus/include/pcl/sample_consensus/sac_model_circle3d.h`

- 代表函数　[`int pcl::SampleConsensusModelCircle3D::OptimizationFunctor::operator() (const Eigen::VectorXd &x, Eigen::VectorXd &fvec) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_circle3d.h#L234)

### `SampleConsensusModelTorus::OptimizationFunctor::operator()`

`sample_consensus/include/pcl/sample_consensus/sac_model_torus.h`

- 代表函数　[`int pcl::SampleConsensusModelTorus::OptimizationFunctor::operator()(const Eigen::VectorXd& xs, Eigen::VectorXd& fvec) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_torus.h#L265)

### `internal::optimizeModelCoefficientsCone::ConeOptimizationFunctor::operator()`

`sample_consensus/src/sac_model_cone.cpp`

- 代表函数　[`int pcl::internal::optimizeModelCoefficientsCone::ConeOptimizationFunctor::operator() (const Eigen::VectorXf &x, Eigen::VectorXf &fvec) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/src/sac_model_cone.cpp#L58)

### `internal::optimizeModelCoefficientsCylinder::CylinderOptimizationFunctor::operator()`

`sample_consensus/src/sac_model_cylinder.cpp`

- 代表函数　[`int pcl::internal::optimizeModelCoefficientsCylinder::CylinderOptimizationFunctor::operator() (const Eigen::VectorXf &x, Eigen::VectorXf &fvec) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/src/sac_model_cylinder.cpp#L60)

### `internal::optimizeModelCoefficientsCylinder::CylinderOptimizationFunctor::df`

`sample_consensus/src/sac_model_cylinder.cpp`

- 代表函数　[`int pcl::internal::optimizeModelCoefficientsCylinder::CylinderOptimizationFunctor::df(const Eigen::VectorXf &x, Eigen::MatrixXf& jac) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/src/sac_model_cylinder.cpp#L77)
