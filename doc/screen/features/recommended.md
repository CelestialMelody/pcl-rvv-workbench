# 推荐优化

本组共 59 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 推荐理由 |
| --- | --- | --- | --- |
| [`features::computeApproximateNormals`](analysis/moments.md#featurescomputeapproximatenormals) | [`features/include/pcl/features/from_meshes.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/from_meshes.h#L16) | 批量归一与定向网格法向或生成局部协方差 | 面贡献写同一顶点仍须保序，初始化和累加后的归一化、定向则按顶点独立。 |
| [`features::computeApproximateCovariances`](analysis/moments.md#featurescomputeapproximatecovariances) | [`features/include/pcl/features/from_meshes.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/from_meshes.h#L62) | 批量归一与定向网格法向或生成局部协方差 | 三角面累加之后的逐点处理独立，协方差也按点写入。 |
| [`ShapeContext3DEstimation::computePoint`](analysis/histogram.md#shapecontext3destimationcomputepoint) | [`features/include/pcl/features/impl/3dsc.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/3dsc.hpp#L132) | 成批求邻距最小和最大值及描述子分量 | 搜索、投票或变换给定输入后，数值数组上的独立计算仍可分块，终值按普通次序核对。 |
| [`BOARDLocalReferenceFrameEstimation::normalDisambiguation`](analysis/moments.md#boardlocalreferenceframeestimationnormaldisambiguation) | [`features/include/pcl/features/impl/board.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/board.hpp#L157) | 成批聚集参考法向或邻点偏差并归约 | 点表确定后可复用一批分量形成各项贡献，间接读与保序归约计入整次成本。 |
| [`BoundaryEstimation::isBoundaryPoint(查询点)`](analysis/boundary.md#boundaryestimationisboundarypoint查询点) | [`features/include/pcl/features/impl/boundary.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/boundary.hpp#L86) | 批检有效邻点并归约相邻角差 | computeFeature 提供邻居表，剔除无效与零差后保留 atan2 和排序，连续角度的相邻减法可分块求最大。 |
| [`BRISK2DEstimation::compute`](analysis/brisk.md#brisk2destimationcompute) | [`features/include/pcl/features/impl/brisk_2d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/brisk_2d.hpp#L438) | 批量提取强度并按采样对生成描述位 | 积分图前的强度提取和采样后的点对比较各有固定输入，描述位写入保持原次序。 |
| [`CPPFEstimation::computeFeature`](analysis/pairs.md#cppfestimationcomputefeature) | [`features/include/pcl/features/impl/cppf.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/cppf.hpp#L60) | 跨目标点计算参考系变换与方向角输入 | 固定参考点后可复用变换，跳过自身，逐对检查有效标志、角度和结果位置。 |
| [`CRHEstimation::computeFeature`](analysis/viewpoint.md#crhestimationcomputefeature) | [`features/include/pcl/features/impl/crh.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/crh.hpp#L50) | 按索引合并点与法向，批量求幅值并归一化 | 变换前需组装 grid，变换后每个法向的平面幅值独立，空间直方图还要逐箱除以总权。 |
| [`CVFHEstimation::filterNormalsWithHighCurvature`](analysis/moments.md#cvfhestimationfilternormalswithhighcurvature) | [`features/include/pcl/features/impl/cvfh.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/cvfh.hpp#L161) | 按曲率掩码把输入下标稳定分成两组 | 曲率字段按既有下标聚集，两个输出共用一次比较。 |
| [`DifferenceOfNormalsEstimation::computeFeature`](analysis/organized.md#differenceofnormalsestimationcomputefeature) | [`features/include/pcl/features/impl/don.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/don.hpp#L84) | 并行取两尺度法向差并求曲率 | 同一下标的两组法向一一配对，能合并判断和开方。 |
| [`ESFEstimation::computeESF`](analysis/esf.md#esfestimationcomputeesf) | [`features/include/pcl/features/impl/esf.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/esf.hpp#L51) | 归约已采样的距离极值并加权拼接及归一化直方图 | 随机采样结束后距离表已固定，可独立归约两组极值，随后批算箱号并缩放输出。 |
| [`ESFEstimation::scale_points_unit_sphere`](analysis/esf.md#esfestimationscale_points_unit_sphere) | [`features/include/pcl/features/impl/esf.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/esf.hpp#L480) | 批量求去中心后到原点的最大距离 | 质心和缩放之间存在独立的全云最大值扫描。 |
| [`FPFHEstimation::computePointSPFHSignature`](analysis/histogram.md#fpfhestimationcomputepointspfhsignature) | [`features/include/pcl/features/impl/fpfh.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/fpfh.hpp#L63) | 按点对批算特征对应的整数箱和截断 | 点对助手完成后，尺度换算、取整和边界裁剪可分块执行，冲突箱仍逐项提交。 |
| [`FPFHEstimation::weightPointSPFHSignature`](analysis/histogram.md#fpfhestimationweightpointspfhsignature) | [`features/include/pcl/features/impl/fpfh.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/fpfh.hpp#L109) | 逐邻居并行加权三段箱值并归一化 | 单个距离倒数作用于同一行的所有箱，末尾三次 transform 也能成批缩放。 |
| [`GFPFHEstimation::computeDistanceHistogram`](analysis/histogram.md#gfpfhestimationcomputedistancehistogram) | [`features/include/pcl/features/impl/gfpfh.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/gfpfh.hpp#L195) | 先并行求距离范围再量化箱号 | 搜索、投票或变换给定输入后，数值数组上的独立计算仍可分块，终值按普通次序核对。 |
| [`GFPFHEstimation::computeMeanHistogram`](analysis/histogram.md#gfpfhestimationcomputemeanhistogram) | [`features/include/pcl/features/impl/gfpfh.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/gfpfh.hpp#L222) | 按直方图维度求均值或交集分数 | 同维分量可同步相加或取小，维度由输入直方图决定。 |
| [`GFPFHEstimation::computeHIKDistance`](analysis/histogram.md#gfpfhestimationcomputehikdistance) | [`features/include/pcl/features/impl/gfpfh.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/gfpfh.hpp#L238) | 按直方图维度求均值或交集分数 | 同维分量可同步相加或取小，维度由输入直方图决定。 |
| [`GFPFHEstimation::getDominantLabel`](analysis/histogram.md#gfpfhestimationgetdominantlabel) | [`features/include/pcl/features/impl/gfpfh.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/gfpfh.hpp#L253) | 投票结束后批量寻找最大计数标签 | 搜索、投票或变换给定输入后，数值数组上的独立计算仍可分块，终值按普通次序核对。 |
| [`GRSDEstimation::computeFeature`](analysis/histogram.md#grsdestimationcomputefeature) | [`features/include/pcl/features/impl/grsd.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/grsd.hpp#L64) | 成批比较两个半径并生成简单类型 | RSD 之后 transform 的分类规则固定，与后续邻接计票分离。 |
| [`IntegralImageNormalEstimation::initAverage3DGradientMethod`](analysis/organized.md#integralimagenormalestimationinitaverage3dgradientmethod) | [`features/include/pcl/features/impl/integral_image_normal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image_normal.hpp#L140) | 同步生成水平与垂直三分量差分 | 相邻中心读四个固定偏移，差分数组每点四槽。 |
| [`IntegralImageNormalEstimation::computeFeature`](analysis/organized.md#integralimagenormalestimationcomputefeature) | [`features/include/pcl/features/impl/integral_image_normal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image_normal.hpp#L728) | 批量检测右邻和下邻深度突变并初始化距离 | 深度跳变判据在传播前可按行独立形成。 |
| [`IntensityGradientEstimation::computePointIntensityGradient`](analysis/moments.md#intensitygradientestimationcomputepointintensitygradient) | [`features/include/pcl/features/impl/intensity_gradient.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/intensity_gradient.hpp#L50) | 批量生成中心偏差、投影与二阶积 | 点表确定后可复用一批分量形成各项贡献，间接读与保序归约计入整次成本。 |
| [`IntensitySpinEstimation::computeIntensitySpinImage`](analysis/histogram.md#intensityspinestimationcomputeintensityspinimage) | [`features/include/pcl/features/impl/intensity_spin.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/intensity_spin.hpp#L47) | 归约邻点强度范围并批量生成距离及强度箱坐标 | 搜索、投票或变换给定输入后，数值数组上的独立计算仍可分块，终值按普通次序核对。 |
| [`LinearLeastSquaresNormalEstimation::computeFeature`](analysis/organized.md#linearleastsquaresnormalestimationcomputefeature) | [`features/include/pcl/features/impl/linear_least_squares_normal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/linear_least_squares_normal.hpp#L152) | 对多个中心同步累加深度窗口方程并归一化 | 窗口相对位置相同，邻点差和系数可跨中心计算。 |
| [`MomentInvariantsEstimation::computePointMomentInvariants(cloud, indices)`](analysis/moments.md#momentinvariantsestimationcomputepointmomentinvariantscloud-indices) | [`features/include/pcl/features/impl/moment_invariants.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_invariants.hpp#L48) | 批量生成中心偏差、投影与二阶积 | 点表确定后可复用一批分量形成各项贡献，间接读与保序归约计入整次成本。 |
| [`MomentInvariantsEstimation::computePointMomentInvariants(cloud)`](analysis/moments.md#momentinvariantsestimationcomputepointmomentinvariantscloud) | [`features/include/pcl/features/impl/moment_invariants.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_invariants.hpp#L82) | 批量生成中心偏差、投影与二阶积 | 点表确定后可复用一批分量形成各项贡献，间接读与保序归约计入整次成本。 |
| [`MomentOfInertiaEstimation::compute`](analysis/inertia-fusion.md#momentofinertiaestimationcompute) | [`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L128) | 逐批投影后直接累积协方差 | 每个方向先生成完整 projected_cloud，仅供紧随的协方差计算使用，随后释放，可减少每轴一次临时云写入及重读。 |
| [`MomentOfInertiaEstimation::computeOBB`](analysis/moments.md#momentofinertiaestimationcomputeobb) | [`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L219) | 按点计算主轴投影、坐标矩或惯量贡献 | 同一次姿态评估中轴和均值固定，归约可共用加载。 |
| [`MomentOfInertiaEstimation::computeMeanValue`](analysis/moments.md#momentofinertiaestimationcomputemeanvalue) | [`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L315) | 按点计算主轴投影、坐标矩或惯量贡献 | 同一次姿态评估中轴和均值固定，归约可共用加载。 |
| [`MomentOfInertiaEstimation::computeCovarianceMatrix(covariance_matrix)`](analysis/moments.md#momentofinertiaestimationcomputecovariancematrixcovariance_matrix) | [`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L355) | 按点计算主轴投影、坐标矩或惯量贡献 | 同一次姿态评估中轴和均值固定，归约可共用加载。 |
| [`MomentOfInertiaEstimation::computeCovarianceMatrix(cloud, covariance_matrix)`](analysis/moments.md#momentofinertiaestimationcomputecovariancematrixcloud-covariance_matrix) | [`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L376) | 按点计算主轴投影、坐标矩或惯量贡献 | 同一次姿态评估中轴和均值固定，归约可共用加载。 |
| [`MomentOfInertiaEstimation::calculateMomentOfInertia`](analysis/moments.md#momentofinertiaestimationcalculatemomentofinertia) | [`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L473) | 按点计算主轴投影、坐标矩或惯量贡献 | 同一次姿态评估中轴和均值固定，归约可共用加载。 |
| [`MomentOfInertiaEstimation::getProjectedCloud`](analysis/moments.md#momentofinertiaestimationgetprojectedcloud) | [`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L496) | 按点计算主轴投影、坐标矩或惯量贡献 | 同一次姿态评估中轴和均值固定，归约可共用加载。 |
| [`MultiscaleFeaturePersistence::calculateMeanFeature`](analysis/histogram.md#multiscalefeaturepersistencecalculatemeanfeature) | [`features/include/pcl/features/impl/multiscale_feature_persistence.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/multiscale_feature_persistence.hpp#L134) | 沿特征维度累计均值或按尺度筛选偏差 | 同一尺度内均值或阈值对所有描述子固定。 |
| [`MultiscaleFeaturePersistence::extractUniqueFeatures`](analysis/histogram.md#multiscalefeaturepersistenceextractuniquefeatures) | [`features/include/pcl/features/impl/multiscale_feature_persistence.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/multiscale_feature_persistence.hpp#L160) | 沿特征维度累计均值或按尺度筛选偏差 | 同一尺度内均值或阈值对所有描述子固定。 |
| [`OrganizedEdgeBase::assignLabelIndices`](analysis/organized.md#organizededgebaseassignlabelindices) | [`features/include/pcl/features/impl/organized_edge_detection.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/organized_edge_detection.hpp#L66) | 按各边缘位分批压缩像素编号 | 像素标签与通道均可按行取出，保留多标签同时命中和各类下标次序。 |
| [`OrganizedEdgeFromRGB::extractEdges`](analysis/organized.md#organizededgefromrgbextractedges) | [`features/include/pcl/features/impl/organized_edge_detection.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/organized_edge_detection.hpp#L241) | 并行整理强度或法向输入并合并边缘标签 | 像素标签与通道均可按行取出，保留多标签同时命中和各类下标次序。 |
| [`OrganizedEdgeFromNormals::extractEdges`](analysis/organized.md#organizededgefromnormalsextractedges) | [`features/include/pcl/features/impl/organized_edge_detection.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/organized_edge_detection.hpp#L289) | 并行整理强度或法向输入并合并边缘标签 | 像素标签与通道均可按行取出，保留多标签同时命中和各类下标次序。 |
| [`OURCVFHEstimation::filterNormalsWithHighCurvature`](analysis/moments.md#ourcvfhestimationfilternormalswithhighcurvature) | [`features/include/pcl/features/impl/our_cvfh.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/our_cvfh.hpp#L170) | 按曲率掩码把输入下标稳定分成两组 | 曲率字段按既有下标聚集，两个输出共用一次比较。 |
| [`PFHEstimation::computePointPFHSignature`](analysis/histogram.md#pfhestimationcomputepointpfhsignature) | [`features/include/pcl/features/impl/pfh.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/pfh.hpp#L60) | 按点对批算特征对应的整数箱和截断 | 关闭缓存时点对序列可直接按块量化，保持原序更新重复箱，开缓存时保留查找与淘汰。 |
| [`PFHRGBEstimation::computePointPFHRGBSignature`](analysis/histogram.md#pfhrgbestimationcomputepointpfhrgbsignature) | [`features/include/pcl/features/impl/pfhrgb.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/pfhrgb.hpp#L63) | 按点对批算特征对应的整数箱和截断 | 点对助手完成后，尺度换算、取整和边界裁剪可分块执行，冲突箱仍逐项提交。 |
| [`PPFEstimation::computeFeature`](analysis/pairs.md#ppfestimationcomputefeature) | [`features/include/pcl/features/impl/ppf.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/ppf.hpp#L61) | 跨目标点计算参考系变换与方向角输入 | 固定参考点后可复用变换，跳过自身，逐对检查有效标志、角度和结果位置。 |
| [`PPFRGBEstimation::computeFeature`](analysis/pairs.md#ppfrgbestimationcomputefeature) | [`features/include/pcl/features/impl/ppfrgb.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/ppfrgb.hpp#L58) | 跨目标点计算参考系变换与方向角输入 | 固定参考点后可复用变换，跳过自身，逐对检查有效标志、角度和结果位置。 |
| [`PrincipalCurvaturesEstimation::computePointPrincipalCurvatures`](analysis/moments.md#principalcurvaturesestimationcomputepointprincipalcurvatures) | [`features/include/pcl/features/impl/principal_curvatures.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/principal_curvatures.hpp#L66) | 批量生成中心偏差、投影与二阶积 | 点表确定后可复用一批分量形成各项贡献，间接读与保序归约计入整次成本。 |
| [`ROPSEstimation::computeFeature`](analysis/histogram.md#ropsestimationcomputefeature) | [`features/include/pcl/features/impl/rops_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rops_estimation.hpp#L132) | 批量求描述子绝对值和并归一化 | 搜索、投票或变换给定输入后，数值数组上的独立计算仍可分块，终值按普通次序核对。 |
| [`ROPSEstimation::transformCloud`](analysis/moments.md#ropsestimationtransformcloud) | [`features/include/pcl/features/impl/rops_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rops_estimation.hpp#L383) | 批量变换局部点并在旋转后同步求界 | 固定局部系数可广播，成批写入相邻局部点。 |
| [`ROPSEstimation::rotateCloud`](analysis/moments.md#ropsestimationrotatecloud) | [`features/include/pcl/features/impl/rops_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rops_estimation.hpp#L407) | 批量变换局部点并在旋转后同步求界 | 固定局部系数可广播，成批写入相邻局部点。 |
| [`ROPSEstimation::getDistributionMatrix`](analysis/projection-bins.md#ropsestimationgetdistributionmatrix) | [`features/include/pcl/features/impl/rops_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rops_estimation.hpp#L456) | 成批计算两个轴的箱号及上端点修正 | 每张投影图的两维和箱宽已固定，同行列冲突只限制加一写回，清零和最终整矩阵缩放保留 Eigen。 |
| [`ROPSEstimation::computeCentralMoments`](analysis/moments.md#ropsestimationcomputecentralmoments) | [`features/include/pcl/features/impl/rops_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rops_estimation.hpp#L491) | 批量计算二维箱均值和中心矩 | 搜索、投票或变换给定输入后，数值数组上的独立计算仍可分块，终值按普通次序核对。 |
| [`SHOTEstimationBase::createBinDistanceShape`](analysis/histogram.md#shotestimationbasecreatebindistanceshape) | [`features/include/pcl/features/impl/shot.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/shot.hpp#L175) | 以局部轴点乘邻居法向并换算箱位置 | 一个局部方向供全部邻居共用，有限检查和截断可合并。 |
| [`SHOTEstimationBase::normalizeHistogram`](analysis/histogram.md#shotestimationbasenormalizehistogram) | [`features/include/pcl/features/impl/shot.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/shot.hpp#L219) | 成批求描述子平方和并在第二遍缩放 | 连续描述子由同一范数归一，两个扫描都可跨箱执行。 |
| [`SHOTLocalReferenceFrameEstimation::getLocalRF`](analysis/moments.md#shotlocalreferenceframeestimationgetlocalrf) | [`features/include/pcl/features/impl/shot_lrf.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/shot_lrf.hpp#L49) | 成批聚集参考法向或邻点偏差并归约 | 点表确定后可复用一批分量形成各项贡献，间接读与保序归约计入整次成本。 |
| [`StatisticalMultiscaleInterestRegionExtraction::computeF`](analysis/feature-statistics.md#statisticalmultiscaleinterestregionextractioncomputef) | [`features/include/pcl/features/impl/statistical_multiscale_interest_region_extraction.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/statistical_multiscale_interest_region_extraction.hpp#L138) | 按测地距离矩阵行计算核贡献并累计点密度 | 搜索、投票或变换给定输入后，数值数组上的独立计算仍可分块，终值按普通次序核对。 |
| [`VFHEstimation::computePointSPFHSignature`](analysis/histogram.md#vfhestimationcomputepointspfhsignature) | [`features/include/pcl/features/impl/vfh.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/vfh.hpp#L91) | 按点对批算特征对应的整数箱和截断 | 点对助手完成后，尺度换算、取整和边界裁剪可分块执行，冲突箱仍逐项提交。 |
| [`VFHEstimation::computeFeature`](analysis/viewpoint.md#vfhestimationcomputefeature) | [`features/include/pcl/features/impl/vfh.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/vfh.hpp#L163) | 归约法向并批量生成视点箱号 | 未指定法向时按稠密标志聚集求均值，SPFH 之后仍有整表法向点积，可并行缩放、取整及限界。 |
| [`flipNormalTowardsNormalsMean`](analysis/moments.md#flipnormaltowardsnormalsmean) | [`features/include/pcl/features/normal_3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/normal_3d.h#L203) | 批量累加参考法向 | 点表确定后可复用一批分量形成各项贡献，间接读与保序归约计入整次成本。 |
| [`Narf::getBlurredSurfacePatch`](analysis/organized.md#narfgetblurredsurfacepatch) | [`features/src/narf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L269) | 分批读取积分图矩形角点并缩放表面片 | 搜索、投票或变换给定输入后，数值数组上的独立计算仍可分块，终值按普通次序核对。 |
| [`computePairFeatures`](analysis/pairs.md#computepairfeatures) | [`features/src/pfh.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/pfh.cpp#L44) | 并行构造点对局部坐标及夹角输入 | 描述子调用者固定一端并连续遍历另一端，能复用坐标和法向，逐对验收成功位及各分量。 |
| [`computeRGBPairFeatures`](analysis/pairs.md#computergbpairfeatures) | [`features/src/pfh.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/pfh.cpp#L106) | 相对固定点成批计算几何项和通道比 | 描述子调用者固定一端并连续遍历另一端，能复用坐标和法向，逐对验收成功位及各分量。 |

## 定义归属

### `features::computeApproximateNormals`

`features/include/pcl/features/from_meshes.h`

- 代表函数　[`template <typename PointT, typename PointNT> inline void pcl::features::computeApproximateNormals(const pcl::PointCloud<PointT>& cloud, const std::vector<pcl::Vertices>& polygons, pcl::PointCloud<PointNT>& normals)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/from_meshes.h#L16)

### `features::computeApproximateCovariances`

`features/include/pcl/features/from_meshes.h`

- 代表函数　[`template <typename PointT, typename PointNT> inline void pcl::features::computeApproximateCovariances(const pcl::PointCloud<PointT>& cloud, const pcl::PointCloud<PointNT>& normals, std::vector<Eigen::Matrix3d, Eigen::aligned_allocator<Eigen::Matrix3d> >& covariances, double epsilon = 0.001)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/from_meshes.h#L62)

### `ShapeContext3DEstimation::computePoint`

`features/include/pcl/features/impl/3dsc.hpp`

- 代表函数　[`template <typename PointInT, typename PointNT, typename PointOutT> bool pcl::ShapeContext3DEstimation<PointInT, PointNT, PointOutT>::computePoint ( std::size_t index, const pcl::PointCloud<PointNT> &normals, float rf[9], std::vector<float> &desc)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/3dsc.hpp#L132)

### `BOARDLocalReferenceFrameEstimation::normalDisambiguation`

`features/include/pcl/features/impl/board.hpp`

- 代表函数　[`template<typename PointInT, typename PointNT, typename PointOutT> void pcl::BOARDLocalReferenceFrameEstimation<PointInT, PointNT, PointOutT>::normalDisambiguation ( pcl::PointCloud<PointNT> const &normal_cloud, pcl::Indices const &normal_indices, Eigen::Vector3f &normal)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/board.hpp#L157)

### `BoundaryEstimation::isBoundaryPoint(查询点)`

`features/include/pcl/features/impl/boundary.hpp`

- 按查询号取点后转发　[`template <typename PointInT, typename PointNT, typename PointOutT> bool pcl::BoundaryEstimation<PointInT, PointNT, PointOutT>::isBoundaryPoint ( const pcl::PointCloud<PointInT> &cloud, int q_idx, const pcl::Indices &indices, const Eigen::Vector4f &u, const Eigen::Vector4f &v, const float angle_threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/boundary.hpp#L75)
- 代表函数　[`template <typename PointInT, typename PointNT, typename PointOutT> bool pcl::BoundaryEstimation<PointInT, PointNT, PointOutT>::isBoundaryPoint ( const pcl::PointCloud<PointInT> &cloud, const PointInT &q_point, const pcl::Indices &indices, const Eigen::Vector4f &u, const Eigen::Vector4f &v, const float angle_threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/boundary.hpp#L86)

### `BRISK2DEstimation::compute`

`features/include/pcl/features/impl/brisk_2d.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT, typename KeypointT, typename IntensityT> void pcl::BRISK2DEstimation<PointInT, PointOutT, KeypointT, IntensityT>::compute ( PointCloudOutT &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/brisk_2d.hpp#L438)

### `CPPFEstimation::computeFeature`

`features/include/pcl/features/impl/cppf.hpp`

- 代表函数　[`template <typename PointInT, typename PointNT, typename PointOutT> void pcl::CPPFEstimation<PointInT, PointNT, PointOutT>::computeFeature (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/cppf.hpp#L60)

### `CRHEstimation::computeFeature`

`features/include/pcl/features/impl/crh.hpp`

- 代表函数　[`template<typename PointInT, typename PointNT, typename PointOutT> void pcl::CRHEstimation<PointInT, PointNT, PointOutT>::computeFeature (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/crh.hpp#L50)

### `CVFHEstimation::filterNormalsWithHighCurvature`

`features/include/pcl/features/impl/cvfh.hpp`

- 代表函数　[`template<typename PointInT, typename PointNT, typename PointOutT> void pcl::CVFHEstimation<PointInT, PointNT, PointOutT>::filterNormalsWithHighCurvature ( const pcl::PointCloud<PointNT> & cloud, pcl::Indices &indices_to_use, pcl::Indices &indices_out, pcl::Indices &indices_in, float threshold)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/cvfh.hpp#L161)

### `DifferenceOfNormalsEstimation::computeFeature`

`features/include/pcl/features/impl/don.hpp`

- 代表函数　[`template <typename PointInT, typename PointNT, typename PointOutT> void pcl::DifferenceOfNormalsEstimation<PointInT, PointNT, PointOutT>::computeFeature (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/don.hpp#L84)

### `ESFEstimation::computeESF`

`features/include/pcl/features/impl/esf.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT> void pcl::ESFEstimation<PointInT, PointOutT>::computeESF ( PointCloudIn &pc, std::vector<float> &hist)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/esf.hpp#L51)

### `ESFEstimation::scale_points_unit_sphere`

`features/include/pcl/features/impl/esf.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT> void pcl::ESFEstimation<PointInT, PointOutT>::scale_points_unit_sphere ( const pcl::PointCloud<PointInT> &pc, float scalefactor, Eigen::Vector4f& centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/esf.hpp#L480)

### `FPFHEstimation::computePointSPFHSignature`

`features/include/pcl/features/impl/fpfh.hpp`

- 代表函数　[`template <typename PointInT, typename PointNT, typename PointOutT> void pcl::FPFHEstimation<PointInT, PointNT, PointOutT>::computePointSPFHSignature ( const pcl::PointCloud<PointInT> &cloud, const pcl::PointCloud<PointNT> &normals, pcl::index_t p_idx, int row, const pcl::Indices &indices, Eigen::MatrixXf &hist_f1, Eigen::MatrixXf &hist_f2, Eigen::MatrixXf &hist_f3)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/fpfh.hpp#L63)

### `FPFHEstimation::weightPointSPFHSignature`

`features/include/pcl/features/impl/fpfh.hpp`

- 代表函数　[`template <typename PointInT, typename PointNT, typename PointOutT> void pcl::FPFHEstimation<PointInT, PointNT, PointOutT>::weightPointSPFHSignature ( const Eigen::MatrixXf &hist_f1, const Eigen::MatrixXf &hist_f2, const Eigen::MatrixXf &hist_f3, const pcl::Indices &indices, const std::vector<float> &dists, Eigen::VectorXf &fpfh_histogram)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/fpfh.hpp#L109)

### `GFPFHEstimation::computeDistanceHistogram`

`features/include/pcl/features/impl/gfpfh.hpp`

- 代表函数　[`template <typename PointInT, typename PointNT, typename PointOutT> void pcl::GFPFHEstimation<PointInT, PointNT, PointOutT>::computeDistanceHistogram (const std::vector<float>& distances, std::vector<float>& histogram)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/gfpfh.hpp#L195)

### `GFPFHEstimation::computeMeanHistogram`

`features/include/pcl/features/impl/gfpfh.hpp`

- 代表函数　[`template <typename PointInT, typename PointNT, typename PointOutT> void pcl::GFPFHEstimation<PointInT, PointNT, PointOutT>::computeMeanHistogram (const std::vector< std::vector<int> >& histograms, std::vector<float>& mean_histogram)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/gfpfh.hpp#L222)

### `GFPFHEstimation::computeHIKDistance`

`features/include/pcl/features/impl/gfpfh.hpp`

- 遍历直方图调用距离计算　[`template <typename PointInT, typename PointNT, typename PointOutT> void pcl::GFPFHEstimation<PointInT, PointNT, PointOutT>::computeDistancesToMean (const std::vector< std::vector<int> >& transition_histograms, std::vector<float>& distances)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/gfpfh.hpp#L178)
- 代表函数　[`template <typename PointInT, typename PointNT, typename PointOutT> float pcl::GFPFHEstimation<PointInT, PointNT, PointOutT>::computeHIKDistance (const std::vector<int>& histogram, const std::vector<float>& mean_histogram)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/gfpfh.hpp#L238)

### `GFPFHEstimation::getDominantLabel`

`features/include/pcl/features/impl/gfpfh.hpp`

- 代表函数　[`template <typename PointInT, typename PointNT, typename PointOutT> std::uint32_t pcl::GFPFHEstimation<PointInT, PointNT, PointOutT>::getDominantLabel (const pcl::Indices& indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/gfpfh.hpp#L253)

### `GRSDEstimation::computeFeature`

`features/include/pcl/features/impl/grsd.hpp`

- 代表函数　[`template <typename PointInT, typename PointNT, typename PointOutT> void pcl::GRSDEstimation<PointInT, PointNT, PointOutT>::computeFeature (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/grsd.hpp#L64)

### `IntegralImageNormalEstimation::initAverage3DGradientMethod`

`features/include/pcl/features/impl/integral_image_normal.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT> void pcl::IntegralImageNormalEstimation<PointInT, PointOutT>::initAverage3DGradientMethod ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image_normal.hpp#L140)

### `IntegralImageNormalEstimation::computeFeature`

`features/include/pcl/features/impl/integral_image_normal.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT> void pcl::IntegralImageNormalEstimation<PointInT, PointOutT>::computeFeature (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image_normal.hpp#L728)

### `IntensityGradientEstimation::computePointIntensityGradient`

`features/include/pcl/features/impl/intensity_gradient.hpp`

- 代表函数　[`template <typename PointInT, typename PointNT, typename PointOutT, typename IntensitySelectorT> void pcl::IntensityGradientEstimation <PointInT, PointNT, PointOutT, IntensitySelectorT>::computePointIntensityGradient ( const pcl::PointCloud <PointInT> &cloud, const pcl::Indices &indices, const Eigen::Vector3f &point, float mean_intensity, const Eigen::Vector3f &normal, Eigen::Vector3f &gradient)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/intensity_gradient.hpp#L50)

### `IntensitySpinEstimation::computeIntensitySpinImage`

`features/include/pcl/features/impl/intensity_spin.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT> void pcl::IntensitySpinEstimation<PointInT, PointOutT>::computeIntensitySpinImage ( const PointCloudIn &cloud, float radius, float sigma, int k, const pcl::Indices &indices, const std::vector<float> &squared_distances, Eigen::MatrixXf &intensity_spin_image)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/intensity_spin.hpp#L47)

### `LinearLeastSquaresNormalEstimation::computeFeature`

`features/include/pcl/features/impl/linear_least_squares_normal.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT> void pcl::LinearLeastSquaresNormalEstimation<PointInT, PointOutT>::computeFeature (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/linear_least_squares_normal.hpp#L152)

### `MomentInvariantsEstimation::computePointMomentInvariants(cloud, indices)`

`features/include/pcl/features/impl/moment_invariants.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT> void pcl::MomentInvariantsEstimation<PointInT, PointOutT>::computePointMomentInvariants ( const pcl::PointCloud<PointInT> &cloud, const pcl::Indices &indices, float &j1, float &j2, float &j3)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_invariants.hpp#L48)

### `MomentInvariantsEstimation::computePointMomentInvariants(cloud)`

`features/include/pcl/features/impl/moment_invariants.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT> void pcl::MomentInvariantsEstimation<PointInT, PointOutT>::computePointMomentInvariants ( const pcl::PointCloud<PointInT> &cloud, float &j1, float &j2, float &j3)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_invariants.hpp#L82)

### `MomentOfInertiaEstimation::compute`

`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`

- 代表函数　[`template <typename PointT> void pcl::MomentOfInertiaEstimation<PointT>::compute ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L128)

### `MomentOfInertiaEstimation::computeOBB`

`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`

- 代表函数　[`template <typename PointT> void pcl::MomentOfInertiaEstimation<PointT>::computeOBB ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L219)

### `MomentOfInertiaEstimation::computeMeanValue`

`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`

- 代表函数　[`template <typename PointT> void pcl::MomentOfInertiaEstimation<PointT>::computeMeanValue ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L315)

### `MomentOfInertiaEstimation::computeCovarianceMatrix(covariance_matrix)`

`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`

- 代表函数　[`template <typename PointT> void pcl::MomentOfInertiaEstimation<PointT>::computeCovarianceMatrix (Eigen::Matrix <float, 3, 3>& covariance_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L355)

### `MomentOfInertiaEstimation::computeCovarianceMatrix(cloud, covariance_matrix)`

`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`

- 代表函数　[`template <typename PointT> void pcl::MomentOfInertiaEstimation<PointT>::computeCovarianceMatrix (PointCloudConstPtr cloud, Eigen::Matrix <float, 3, 3>& covariance_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L376)

### `MomentOfInertiaEstimation::calculateMomentOfInertia`

`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`

- 代表函数　[`template <typename PointT> float pcl::MomentOfInertiaEstimation<PointT>::calculateMomentOfInertia (const Eigen::Vector3f& current_axis, const Eigen::Vector3f& mean_value) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L473)

### `MomentOfInertiaEstimation::getProjectedCloud`

`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`

- 代表函数　[`template <typename PointT> void pcl::MomentOfInertiaEstimation<PointT>::getProjectedCloud (const Eigen::Vector3f& normal_vector, const Eigen::Vector3f& point, typename pcl::PointCloud <PointT>::Ptr projected_cloud) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L496)

### `MultiscaleFeaturePersistence::calculateMeanFeature`

`features/include/pcl/features/impl/multiscale_feature_persistence.hpp`

- 代表函数　[`template <typename PointSource, typename PointFeature> void pcl::MultiscaleFeaturePersistence<PointSource, PointFeature>::calculateMeanFeature ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/multiscale_feature_persistence.hpp#L134)

### `MultiscaleFeaturePersistence::extractUniqueFeatures`

`features/include/pcl/features/impl/multiscale_feature_persistence.hpp`

- 代表函数　[`template <typename PointSource, typename PointFeature> void pcl::MultiscaleFeaturePersistence<PointSource, PointFeature>::extractUniqueFeatures ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/multiscale_feature_persistence.hpp#L160)

### `OrganizedEdgeBase::assignLabelIndices`

`features/include/pcl/features/impl/organized_edge_detection.hpp`

- 代表函数　[`template<typename PointT, typename PointLT> void pcl::OrganizedEdgeBase<PointT, PointLT>::assignLabelIndices (pcl::PointCloud<PointLT>& labels, std::vector<pcl::PointIndices>& label_indices) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/organized_edge_detection.hpp#L66)

### `OrganizedEdgeFromRGB::extractEdges`

`features/include/pcl/features/impl/organized_edge_detection.hpp`

- 代表函数　[`template<typename PointT, typename PointLT> void pcl::OrganizedEdgeFromRGB<PointT, PointLT>::extractEdges (pcl::PointCloud<PointLT>& labels) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/organized_edge_detection.hpp#L241)

### `OrganizedEdgeFromNormals::extractEdges`

`features/include/pcl/features/impl/organized_edge_detection.hpp`

- 代表函数　[`template<typename PointT, typename PointNT, typename PointLT> void pcl::OrganizedEdgeFromNormals<PointT, PointNT, PointLT>::extractEdges (pcl::PointCloud<PointLT>& labels) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/organized_edge_detection.hpp#L289)

### `OURCVFHEstimation::filterNormalsWithHighCurvature`

`features/include/pcl/features/impl/our_cvfh.hpp`

- 代表函数　[`template<typename PointInT, typename PointNT, typename PointOutT> void pcl::OURCVFHEstimation<PointInT, PointNT, PointOutT>::filterNormalsWithHighCurvature (const pcl::PointCloud<PointNT> & cloud, pcl::Indices &indices_to_use, pcl::Indices &indices_out, pcl::Indices &indices_in, float threshold)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/our_cvfh.hpp#L170)

### `PFHEstimation::computePointPFHSignature`

`features/include/pcl/features/impl/pfh.hpp`

- 代表函数　[`template <typename PointInT, typename PointNT, typename PointOutT> void pcl::PFHEstimation<PointInT, PointNT, PointOutT>::computePointPFHSignature ( const pcl::PointCloud<PointInT> &cloud, const pcl::PointCloud<PointNT> &normals, const pcl::Indices &indices, int nr_split, Eigen::VectorXf &pfh_histogram)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/pfh.hpp#L60)

### `PFHRGBEstimation::computePointPFHRGBSignature`

`features/include/pcl/features/impl/pfhrgb.hpp`

- 代表函数　[`template <typename PointInT, typename PointNT, typename PointOutT> void pcl::PFHRGBEstimation<PointInT, PointNT, PointOutT>::computePointPFHRGBSignature ( const pcl::PointCloud<PointInT> &cloud, const pcl::PointCloud<PointNT> &normals, const pcl::Indices &indices, int nr_split, Eigen::VectorXf &pfhrgb_histogram)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/pfhrgb.hpp#L63)

### `PPFEstimation::computeFeature`

`features/include/pcl/features/impl/ppf.hpp`

- 代表函数　[`template <typename PointInT, typename PointNT, typename PointOutT> void pcl::PPFEstimation<PointInT, PointNT, PointOutT>::computeFeature (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/ppf.hpp#L61)

### `PPFRGBEstimation::computeFeature`

`features/include/pcl/features/impl/ppfrgb.hpp`

- 代表函数　[`template <typename PointInT, typename PointNT, typename PointOutT> void pcl::PPFRGBEstimation<PointInT, PointNT, PointOutT>::computeFeature (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/ppfrgb.hpp#L58)

### `PrincipalCurvaturesEstimation::computePointPrincipalCurvatures`

`features/include/pcl/features/impl/principal_curvatures.hpp`

- 代表函数　[`template <typename PointInT, typename PointNT, typename PointOutT> void pcl::PrincipalCurvaturesEstimation<PointInT, PointNT, PointOutT>::computePointPrincipalCurvatures ( const pcl::PointCloud<PointNT> &normals, int p_idx, const pcl::Indices &indices, float &pcx, float &pcy, float &pcz, float &pc1, float &pc2)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/principal_curvatures.hpp#L66)

### `ROPSEstimation::computeFeature`

`features/include/pcl/features/impl/rops_estimation.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT> void pcl::ROPSEstimation <PointInT, PointOutT>::computeFeature (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rops_estimation.hpp#L132)

### `ROPSEstimation::transformCloud`

`features/include/pcl/features/impl/rops_estimation.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT> void pcl::ROPSEstimation <PointInT, PointOutT>::transformCloud (const PointInT& point, const Eigen::Matrix3f& matrix, const pcl::Indices& local_points, PointCloudIn& transformed_cloud) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rops_estimation.hpp#L383)

### `ROPSEstimation::rotateCloud`

`features/include/pcl/features/impl/rops_estimation.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT> void pcl::ROPSEstimation <PointInT, PointOutT>::rotateCloud (const PointInT& axis, const float angle, const PointCloudIn& cloud, PointCloudIn& rotated_cloud, Eigen::Vector3f& min, Eigen::Vector3f& max) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rops_estimation.hpp#L407)

### `ROPSEstimation::getDistributionMatrix`

`features/include/pcl/features/impl/rops_estimation.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT> void pcl::ROPSEstimation <PointInT, PointOutT>::getDistributionMatrix (const unsigned int projection, const Eigen::Vector3f& min, const Eigen::Vector3f& max, const PointCloudIn& cloud, Eigen::MatrixXf& matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rops_estimation.hpp#L456)

### `ROPSEstimation::computeCentralMoments`

`features/include/pcl/features/impl/rops_estimation.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT> void pcl::ROPSEstimation <PointInT, PointOutT>::computeCentralMoments (const Eigen::MatrixXf& matrix, std::vector <float>& moments) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rops_estimation.hpp#L491)

### `SHOTEstimationBase::createBinDistanceShape`

`features/include/pcl/features/impl/shot.hpp`

- 代表函数　[`template <typename PointInT, typename PointNT, typename PointOutT, typename PointRFT> void pcl::SHOTEstimationBase<PointInT, PointNT, PointOutT, PointRFT>::createBinDistanceShape ( int index, const pcl::Indices &indices, std::vector<double> &bin_distance_shape)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/shot.hpp#L175)

### `SHOTEstimationBase::normalizeHistogram`

`features/include/pcl/features/impl/shot.hpp`

- 代表函数　[`template <typename PointInT, typename PointNT, typename PointOutT, typename PointRFT> void pcl::SHOTEstimationBase<PointInT, PointNT, PointOutT, PointRFT>::normalizeHistogram ( Eigen::VectorXf &shot, int desc_length)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/shot.hpp#L219)

### `SHOTLocalReferenceFrameEstimation::getLocalRF`

`features/include/pcl/features/impl/shot_lrf.hpp`

- 代表函数　[`template<typename PointInT, typename PointOutT> float pcl::SHOTLocalReferenceFrameEstimation<PointInT, PointOutT>::getLocalRF (const int& current_point_idx, Eigen::Matrix3f &rf)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/shot_lrf.hpp#L49)

### `StatisticalMultiscaleInterestRegionExtraction::computeF`

`features/include/pcl/features/impl/statistical_multiscale_interest_region_extraction.hpp`

- 代表函数　[`template <typename PointT> void pcl::StatisticalMultiscaleInterestRegionExtraction<PointT>::computeF ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/statistical_multiscale_interest_region_extraction.hpp#L138)

### `VFHEstimation::computePointSPFHSignature`

`features/include/pcl/features/impl/vfh.hpp`

- 代表函数　[`template<typename PointInT, typename PointNT, typename PointOutT> void pcl::VFHEstimation<PointInT, PointNT, PointOutT>::computePointSPFHSignature (const Eigen::Vector4f &centroid_p, const Eigen::Vector4f &centroid_n, const pcl::PointCloud<PointInT> &cloud, const pcl::PointCloud<PointNT> &normals, const pcl::Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/vfh.hpp#L91)

### `VFHEstimation::computeFeature`

`features/include/pcl/features/impl/vfh.hpp`

- 代表函数　[`template <typename PointInT, typename PointNT, typename PointOutT> void pcl::VFHEstimation<PointInT, PointNT, PointOutT>::computeFeature (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/vfh.hpp#L163)

### `flipNormalTowardsNormalsMean`

`features/include/pcl/features/normal_3d.h`

- 代表函数　[`template<typename PointNT> inline bool pcl::flipNormalTowardsNormalsMean ( pcl::PointCloud<PointNT> const &normal_cloud, pcl::Indices const &normal_indices, Eigen::Vector3f &normal)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/normal_3d.h#L203)

### `Narf::getBlurredSurfacePatch`

`features/src/narf.cpp`

- 代表函数　[`float* pcl::Narf::getBlurredSurfacePatch (int new_pixel_size, int blur_radius) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L269)

### `computePairFeatures`

`features/include/pcl/features/impl/fpfh.hpp`

- 取点后转交共享公式，包装层保留自身返回约定　[`template <typename PointInT, typename PointNT, typename PointOutT> bool pcl::FPFHEstimation<PointInT, PointNT, PointOutT>::computePairFeatures ( const pcl::PointCloud<PointInT> &cloud, const pcl::PointCloud<PointNT> &normals, int p_idx, int q_idx, float &f1, float &f2, float &f3, float &f4)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/fpfh.hpp#L51)

`features/include/pcl/features/impl/pfh.hpp`

- 取点后转交共享公式，包装层保留自身返回约定　[`template <typename PointInT, typename PointNT, typename PointOutT> bool pcl::PFHEstimation<PointInT, PointNT, PointOutT>::computePairFeatures ( const pcl::PointCloud<PointInT> &cloud, const pcl::PointCloud<PointNT> &normals, int p_idx, int q_idx, float &f1, float &f2, float &f3, float &f4)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/pfh.hpp#L48)

`features/src/pfh.cpp`

- 代表函数　[`bool pcl::computePairFeatures (const Eigen::Vector4f &p1, const Eigen::Vector4f &n1, const Eigen::Vector4f &p2, const Eigen::Vector4f &n2, float &f1, float &f2, float &f3, float &f4)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/pfh.cpp#L44)

### `computeRGBPairFeatures`

`features/include/pcl/features/impl/pfhrgb.hpp`

- 取点后转交共享公式，包装层保留自身返回约定　[`template <typename PointInT, typename PointNT, typename PointOutT> bool pcl::PFHRGBEstimation<PointInT, PointNT, PointOutT>::computeRGBPairFeatures ( const pcl::PointCloud<PointInT> &cloud, const pcl::PointCloud<PointNT> &normals, int p_idx, int q_idx, float &f1, float &f2, float &f3, float &f4, float &f5, float &f6, float &f7)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/pfhrgb.hpp#L46)

`features/src/pfh.cpp`

- 代表函数　[`bool pcl::computeRGBPairFeatures (const Eigen::Vector4f &p1, const Eigen::Vector4f &n1, const Eigen::Vector4i &colors1, const Eigen::Vector4f &p2, const Eigen::Vector4f &n2, const Eigen::Vector4i &colors2, float &f1, float &f2, float &f3, float &f4, float &f5, float &f6, float &f7)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/pfh.cpp#L106)
