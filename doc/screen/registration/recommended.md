# 推荐优化

本组共 34 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 推荐理由 |
| --- | --- | --- | --- |
| [`registration::DefaultConvergenceCriteria::calculateMSE`](analysis/correspondence.md#registrationdefaultconvergencecriteriacalculatemse) | [`registration/include/pcl/registration/default_convergence_criteria.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/default_convergence_criteria.h#L261) | 批量读取距离并归约均值或二阶矩 | 对应表步长固定，计算可跳过不相关字段。 |
| [`registration::CorrespondenceEstimationOrganizedProjection::determineCorrespondences`](analysis/matching.md#registrationcorrespondenceestimationorganizedprojectiondeterminecorrespondences) | [`registration/include/pcl/registration/impl/correspondence_estimation_organized_projection.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/correspondence_estimation_organized_projection.hpp#L76) | 批量投影源点、检查图像范围并生成对应 | 组织图可直接按投影下标读取，无需逐点遍历搜索树。 |
| [`registration::CorrespondenceRejectorPoly::getRemainingCorrespondences`](analysis/correspondence.md#registrationcorrespondencerejectorpolygetremainingcorrespondences) | [`registration/include/pcl/registration/impl/correspondence_rejection_poly.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/correspondence_rejection_poly.hpp#L47) | 对采样计数求接受率并按分割阈值筛选 | 随机阶段结束后两组计数连续，阈值确定后可再次压缩。 |
| [`registration::CorrespondenceRejectorPoly::findThresholdOtsu`](analysis/correspondence.md#registrationcorrespondencerejectorpolyfindthresholdotsu) | [`registration/include/pcl/registration/impl/correspondence_rejection_poly.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/correspondence_rejection_poly.hpp#L176) | 同批计算各箱频数和与加权均值 | 输入箱数来自对应数的一半，第一遍两路归约独立。 |
| [`registration::getCorDistMeanStd`](analysis/correspondence.md#registrationgetcordistmeanstd) | [`registration/include/pcl/registration/impl/correspondence_types.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/correspondence_types.hpp#L50) | 批量读取距离并归约均值或二阶矩 | 对应表步长固定，计算可跳过不相关字段。 |
| [`registration::getQueryIndices`](analysis/correspondence.md#registrationgetqueryindices) | [`registration/include/pcl/registration/impl/correspondence_types.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/correspondence_types.hpp#L70) | 分段抽取查询或匹配下标 | 从固定步长记录到连续整数数组，可减少逐条寻址。 |
| [`registration::getMatchIndices`](analysis/correspondence.md#registrationgetmatchindices) | [`registration/include/pcl/registration/impl/correspondence_types.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/correspondence_types.hpp#L78) | 分段抽取查询或匹配下标 | 从固定步长记录到连续整数数组，可减少逐条寻址。 |
| [`GeneralizedIterativeClosestPoint::computeCovariances`](analysis/gicp.md#generalizediterativeclosestpointcomputecovariances) | [`registration/include/pcl/registration/impl/gicp.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/gicp.hpp#L72) | 将已查得的邻居批量累加成均值和六个协方差分量 | 点表确定后可复用一批分量形成各项贡献，间接读与保序归约计入整次成本。 |
| [`GeneralizedIterativeClosestPoint::OptimizationFunctorWithIndices::operator()`](analysis/gicp.md#generalizediterativeclosestpointoptimizationfunctorwithindicesoperator) | [`registration/include/pcl/registration/impl/gicp.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/gicp.hpp#L475) | 批量变换对应点并累计加权残差或导数 | 点对应项独立，矩阵向量积可在各自需要的目标项中复用。 |
| [`GeneralizedIterativeClosestPoint::OptimizationFunctorWithIndices::df`](analysis/gicp.md#generalizediterativeclosestpointoptimizationfunctorwithindicesdf) | [`registration/include/pcl/registration/impl/gicp.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/gicp.hpp#L506) | 批量变换对应点并累计加权残差或导数 | 点对应项独立，矩阵向量积可在各自需要的目标项中复用。 |
| [`GeneralizedIterativeClosestPoint::OptimizationFunctorWithIndices::fdf`](analysis/gicp.md#generalizediterativeclosestpointoptimizationfunctorwithindicesfdf) | [`registration/include/pcl/registration/impl/gicp.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/gicp.hpp#L549) | 批量变换对应点并累计加权残差或导数 | 点对应项独立，矩阵向量积可在各自需要的目标项中复用。 |
| [`GeneralizedIterativeClosestPoint::OptimizationFunctorWithIndices::dfddf`](analysis/gicp.md#generalizediterativeclosestpointoptimizationfunctorwithindicesdfddf) | [`registration/include/pcl/registration/impl/gicp.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/gicp.hpp#L593) | 批量变换对应点并累计加权残差或导数 | 点对应项独立，矩阵向量积可在各自需要的目标项中复用。 |
| [`registration::FPCSInitialAlignment::bruteForceCorrespondences`](analysis/matching.md#registrationfpcsinitialalignmentbruteforcecorrespondences) | [`registration/include/pcl/registration/impl/ia_fpcs.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/ia_fpcs.hpp#L585) | 固定一个端点后批量检查点对距离和法向 | 内循环中候选间没有写依赖，可合并阈值测试。 |
| [`IterativeClosestPoint::transformCloud`](analysis/matching.md#iterativeclosestpointtransformcloud) | [`registration/include/pcl/registration/impl/icp.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/icp.hpp#L50) | 批量变换按字段偏移读取的坐标和可选法向 | 同一矩阵用于整云，多次小 memcpy 可由跨步访问替代。 |
| [`registration::LUM::computeEdge`](analysis/gicp.md#registrationlumcomputeedge) | [`registration/include/pcl/registration/impl/lum.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/lum.hpp#L307) | 批量形成图边的配对差与矩阵贡献 | 单条边内的对应固定，求解前后的投影误差都可按点处理。 |
| [`ndt2d::NormalDist::estimateParams`](analysis/ndt.md#ndt2dnormaldistestimateparams) | [`registration/include/pcl/registration/impl/ndt_2d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/ndt_2d.hpp#L118) | 对单元内二维点同时累计和与外积 | 点下标列表在清空前固定，矩阵项共用 XY。 |
| [`PyramidFeatureHistogram::comparePyramidFeatureHistograms`](analysis/correspondence.md#pyramidfeaturehistogramcomparepyramidfeaturehistograms) | [`registration/include/pcl/registration/impl/pyramid_feature_matching.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/pyramid_feature_matching.hpp#L52) | 每层并行求对应箱最小值之和 | 箱内访问连续，层间差值只在归约后使用。 |
| [`Registration::getFitnessScore`](analysis/correspondence.md#registrationgetfitnessscore) | [`registration/include/pcl/registration/impl/registration.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/registration.hpp#L136) | 从两个距离缓冲直接归约差值 | 两个 VectorXf 接收 Map 时拥有各自存储，可直接从较短公共区间加载并归约差值。 |
| [`registration::TransformationEstimation2D::estimateRigidTransformation(迭代器)`](analysis/planar.md#registrationtransformationestimation2destimaterigidtransformation迭代器) | [`registration/include/pcl/registration/impl/transformation_estimation_2D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_2D.hpp#L123) | 按对应点生成平面相关项，省去两份去中心矩阵 | 两端质心求出并复位后，角度只用相关矩阵左上四项，可按点对保序累加，省掉完整矩阵写回。 |
| [`registration::TransformationEstimationDualQuaternion::estimateRigidTransformation`](analysis/estimation.md#registrationtransformationestimationdualquaternionestimaterigidtransformation) | [`registration/include/pcl/registration/impl/transformation_estimation_dual_quaternion.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_dual_quaternion.hpp#L131) | 按点对生成坐标交叉积并累计双四元数矩阵 | C1 与 C2 共用同一批坐标，多个积可同时形成。 |
| [`registration::TransformationEstimationLM::estimateRigidTransformation`](analysis/estimation.md#registrationtransformationestimationlmestimaterigidtransformation) | [`registration/include/pcl/registration/impl/transformation_estimation_lm.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_lm.hpp#L218) | 从对应记录批量抽取权重或两端下标 | 求解前已有完整对应或内点列表，可分块抽取需要的字段，分别核对布局转换和求解输出。 |
| [`registration::TransformationEstimationPointToPlaneLLS::estimateRigidTransformation`](analysis/estimation.md#registrationtransformationestimationpointtoplanellsestimaterigidtransformation) | [`registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls.hpp#L166) | 批量构造点到平面的六项方程并累计正规矩阵 | 每个对应同时贡献多个乘积，能在读入一批数据后复用各分量。 |
| [`registration::TransformationEstimationPointToPlaneLLSWeighted::estimateRigidTransformation(cloud_src, cloud_tgt, correspondences)`](analysis/estimation.md#registrationtransformationestimationpointtoplanellsweightedestimaterigidtransformationcloud_src-cloud_tgt-correspondences) | [`registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls_weighted.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls_weighted.hpp#L143) | 从对应记录批量抽取权重或两端下标 | 求解前已有完整对应或内点列表，可分块抽取需要的字段，分别核对布局转换和求解输出。 |
| [`registration::TransformationEstimationPointToPlaneLLSWeighted::estimateRigidTransformation(source_it, target_it, weights_it)`](analysis/estimation.md#registrationtransformationestimationpointtoplanellsweightedestimaterigidtransformationsource_it-target_it-weights_it) | [`registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls_weighted.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls_weighted.hpp#L193) | 批量构造点到平面的六项方程并累计正规矩阵 | 每个对应同时贡献多个乘积，能在读入一批数据后复用各分量。 |
| [`registration::TransformationEstimationPointToPlaneWeighted::estimateRigidTransformation`](analysis/estimation.md#registrationtransformationestimationpointtoplaneweightedestimaterigidtransformation) | [`registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_weighted.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_weighted.hpp#L248) | 从对应记录批量抽取权重或两端下标 | 求解前已有完整对应或内点列表，可分块抽取需要的字段，分别核对布局转换和求解输出。 |
| [`registration::TransformationEstimationPointToPointRobust::estimateRigidTransformation`](analysis/estimation.md#registrationtransformationestimationpointtopointrobustestimaterigidtransformation) | [`registration/include/pcl/registration/impl/transformation_estimation_point_to_point_robust.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_point_robust.hpp#L103) | 并行生成平方距离并合并尺度极值与权重统计 | 自适应尺度在整表共享，可省单独重读距离求最大值。 |
| [`registration::TransformationEstimationPointToPointRobust::computeWeighted3DCentroid`](analysis/estimation.md#registrationtransformationestimationpointtopointrobustcomputeweighted3dcentroid) | [`registration/include/pcl/registration/impl/transformation_estimation_point_to_point_robust.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_point_robust.hpp#L226) | 同时归约加权坐标和有效权重 | 权重列与源或目标点按位置配对。 |
| [`registration::TransformationEstimationSVDScale::getTransformationFromCorrelation`](analysis/scale.md#registrationtransformationestimationsvdscalegettransformationfromcorrelation) | [`registration/include/pcl/registration/impl/transformation_estimation_svd_scale.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_svd_scale.hpp#L48) | 按列融合旋转结果及尺度分子分母的归约 | 只为点积生成的动态旋转矩阵可分块消费，减少中间写回。 |
| [`registration::TransformationEstimationSymmetricPointToPlaneLLS::estimateRigidTransformation`](analysis/estimation.md#registrationtransformationestimationsymmetricpointtoplanellsestimaterigidtransformation) | [`registration/include/pcl/registration/impl/transformation_estimation_symmetric_point_to_plane_lls.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_symmetric_point_to_plane_lls.hpp#L150) | 对齐两侧法向并累计对称方程 | 每对法向独立决定符号并产生六维贡献。 |
| [`registration::CorrespondenceRejectorDistance::getRemainingCorrespondences`](analysis/correspondence.md#registrationcorrespondencerejectordistancegetremainingcorrespondences) | [`registration/src/correspondence_rejection_distance.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/src/correspondence_rejection_distance.cpp#L43) | 同批比较距离并稳定压缩对应记录 | 未绑定数据容器时直接读取记录即可判断。 |
| [`registration::CorrespondenceRejectorMedianDistance::getRemainingCorrespondences`](analysis/correspondence.md#registrationcorrespondencerejectormediandistancegetremainingcorrespondences) | [`registration/src/correspondence_rejection_median_distance.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/src/correspondence_rejection_median_distance.cpp#L43) | 批量整理评分并在阈值确定后压缩记录 | 求阈值之外有两次规则扫描，后一次输入距离已固定。 |
| [`registration::CorrespondenceRejectorOneToOne::getRemainingCorrespondences`](analysis/correspondence.md#registrationcorrespondencerejectoronetoonegetremainingcorrespondences) | [`registration/src/correspondence_rejection_one_to_one.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/src/correspondence_rejection_one_to_one.cpp#L44) | 排序后并行识别不同匹配号的首条有效记录 | 同一匹配号成组，比较相邻项并携带块末状态即可。 |
| [`registration::CorrespondenceRejectorVarTrimmed::getRemainingCorrespondences`](analysis/correspondence.md#registrationcorrespondencerejectorvartrimmedgetremainingcorrespondences) | [`registration/src/correspondence_rejection_var_trimmed.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/src/correspondence_rejection_var_trimmed.cpp#L43) | 批量整理评分并在阈值确定后压缩记录 | 无数据容器时可直接抽取距离，选位后按已改写的距离表比较并收集原对应。 |
| [`registration::CorrespondenceRejectorVarTrimmed::optimizeInlierRatio`](analysis/correspondence.md#registrationcorrespondencerejectorvartrimmedoptimizeinlierratio) | [`registration/src/correspondence_rejection_var_trimmed.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/src/correspondence_rejection_var_trimmed.cpp#L81) | 融合比例、幂次缩放及目标最小值定位 | 排序后多个具名动态数组承接中间值，分块求目标可减少写回和重读，保留最先达到最小值的位置。 |

## 定义归属

### `registration::DefaultConvergenceCriteria::calculateMSE`

`registration/include/pcl/registration/default_convergence_criteria.h`

- 代表函数　[`inline double pcl::registration::DefaultConvergenceCriteria::calculateMSE(const pcl::Correspondences& correspondences) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/default_convergence_criteria.h#L261)

### `registration::CorrespondenceEstimationOrganizedProjection::determineCorrespondences`

`registration/include/pcl/registration/impl/correspondence_estimation_organized_projection.hpp`

- 代表函数　[`template <typename PointSource, typename PointTarget, typename Scalar> void pcl::registration::CorrespondenceEstimationOrganizedProjection<PointSource, PointTarget, Scalar>::determineCorrespondences(pcl::Correspondences& correspondences, const double max_distance)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/correspondence_estimation_organized_projection.hpp#L76)

### `registration::CorrespondenceRejectorPoly::getRemainingCorrespondences`

`registration/include/pcl/registration/impl/correspondence_rejection_poly.hpp`

- 代表函数　[`template <typename SourceT, typename TargetT> void pcl::registration::CorrespondenceRejectorPoly<SourceT, TargetT>::getRemainingCorrespondences( const pcl::Correspondences& original_correspondences, pcl::Correspondences& remaining_correspondences)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/correspondence_rejection_poly.hpp#L47)

### `registration::CorrespondenceRejectorPoly::findThresholdOtsu`

`registration/include/pcl/registration/impl/correspondence_rejection_poly.hpp`

- 代表函数　[`template <typename SourceT, typename TargetT> int pcl::registration::CorrespondenceRejectorPoly<SourceT, TargetT>::findThresholdOtsu( const std::vector<int>& histogram)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/correspondence_rejection_poly.hpp#L176)

### `registration::getCorDistMeanStd`

`registration/include/pcl/registration/impl/correspondence_types.hpp`

- 代表函数　[`inline void pcl::registration::getCorDistMeanStd(const pcl::Correspondences& correspondences, double& mean, double& stddev)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/correspondence_types.hpp#L50)

### `registration::getQueryIndices`

`registration/include/pcl/registration/impl/correspondence_types.hpp`

- 代表函数　[`inline void pcl::registration::getQueryIndices(const pcl::Correspondences& correspondences, pcl::Indices& indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/correspondence_types.hpp#L70)

### `registration::getMatchIndices`

`registration/include/pcl/registration/impl/correspondence_types.hpp`

- 代表函数　[`inline void pcl::registration::getMatchIndices(const pcl::Correspondences& correspondences, pcl::Indices& indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/correspondence_types.hpp#L78)

### `GeneralizedIterativeClosestPoint::computeCovariances`

`registration/include/pcl/registration/impl/gicp.hpp`

- 代表函数　[`template <typename PointSource, typename PointTarget, typename Scalar> template <typename PointT> void pcl::GeneralizedIterativeClosestPoint<PointSource, PointTarget, Scalar>::computeCovariances( typename pcl::PointCloud<PointT>::ConstPtr cloud, const typename pcl::search::Search<PointT>::Ptr kdtree, MatricesVector& cloud_covariances)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/gicp.hpp#L72)

### `GeneralizedIterativeClosestPoint::OptimizationFunctorWithIndices::operator()`

`registration/include/pcl/registration/impl/gicp.hpp`

- 代表函数　[`template <typename PointSource, typename PointTarget, typename Scalar> inline double pcl::GeneralizedIterativeClosestPoint<PointSource, PointTarget, Scalar>::OptimizationFunctorWithIndices::operator()(const Vector6d& x)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/gicp.hpp#L475)

### `GeneralizedIterativeClosestPoint::OptimizationFunctorWithIndices::df`

`registration/include/pcl/registration/impl/gicp.hpp`

- 代表函数　[`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::GeneralizedIterativeClosestPoint<PointSource, PointTarget, Scalar>::OptimizationFunctorWithIndices::df(const Vector6d& x, Vector6d& g)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/gicp.hpp#L506)

### `GeneralizedIterativeClosestPoint::OptimizationFunctorWithIndices::fdf`

`registration/include/pcl/registration/impl/gicp.hpp`

- 代表函数　[`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::GeneralizedIterativeClosestPoint<PointSource, PointTarget, Scalar>::OptimizationFunctorWithIndices::fdf(const Vector6d& x, double& f, Vector6d& g)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/gicp.hpp#L549)

### `GeneralizedIterativeClosestPoint::OptimizationFunctorWithIndices::dfddf`

`registration/include/pcl/registration/impl/gicp.hpp`

- 代表函数　[`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::GeneralizedIterativeClosestPoint<PointSource, PointTarget, Scalar>::OptimizationFunctorWithIndices::dfddf(const Vector6d& x, Vector6d& gradient, Matrix6d& hessian)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/gicp.hpp#L593)

### `registration::FPCSInitialAlignment::bruteForceCorrespondences`

`registration/include/pcl/registration/impl/ia_fpcs.hpp`

- 代表函数　[`template <typename PointSource, typename PointTarget, typename NormalT, typename Scalar> int pcl::registration::FPCSInitialAlignment<PointSource, PointTarget, NormalT, Scalar>::bruteForceCorrespondences(int idx1, int idx2, pcl::Correspondences& pairs)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/ia_fpcs.hpp#L585)

### `IterativeClosestPoint::transformCloud`

`registration/include/pcl/registration/impl/icp.hpp`

- 代表函数　[`template <typename PointSource, typename PointTarget, typename Scalar> void pcl::IterativeClosestPoint<PointSource, PointTarget, Scalar>::transformCloud( const PointCloudSource& input, PointCloudSource& output, const Matrix4& transform)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/icp.hpp#L50)

### `registration::LUM::computeEdge`

`registration/include/pcl/registration/impl/lum.hpp`

- 代表函数　[`template <typename PointT> void pcl::registration::LUM<PointT>::computeEdge(const Edge& e)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/lum.hpp#L307)

### `ndt2d::NormalDist::estimateParams`

`registration/include/pcl/registration/impl/ndt_2d.hpp`

- 代表函数　[`void pcl::ndt2d::NormalDist::estimateParams(const PointCloud& cloud, double min_covar_eigvalue_mult = 0.001)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/ndt_2d.hpp#L118)

### `PyramidFeatureHistogram::comparePyramidFeatureHistograms`

`registration/include/pcl/registration/impl/pyramid_feature_matching.hpp`

- 代表函数　[`template <typename PointFeature> float pcl::PyramidFeatureHistogram<PointFeature>::comparePyramidFeatureHistograms( const PyramidFeatureHistogramPtr& pyramid_a, const PyramidFeatureHistogramPtr& pyramid_b)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/pyramid_feature_matching.hpp#L52)

### `Registration::getFitnessScore`

`registration/include/pcl/registration/impl/registration.hpp`

- 代表函数　[`template <typename PointSource, typename PointTarget, typename Scalar> inline double pcl::Registration<PointSource, PointTarget, Scalar>::getFitnessScore( const std::vector<float>& distances_a, const std::vector<float>& distances_b)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/registration.hpp#L136)

### `registration::TransformationEstimation2D::estimateRigidTransformation(迭代器)`

`registration/include/pcl/registration/impl/transformation_estimation_2D.hpp`

- 构造点对迭代器后转发　[`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimation2D<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::PointCloud<PointTarget>& cloud_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_2D.hpp#L46)
- 构造点对迭代器后转发　[`template <typename PointSource, typename PointTarget, typename Scalar> void pcl::registration::TransformationEstimation2D<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::Indices& indices_src, const pcl::PointCloud<PointTarget>& cloud_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_2D.hpp#L67)
- 构造点对迭代器后转发　[`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimation2D<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::Indices& indices_src, const pcl::PointCloud<PointTarget>& cloud_tgt, const pcl::Indices& indices_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_2D.hpp#L88)
- 构造点对迭代器后转发　[`template <typename PointSource, typename PointTarget, typename Scalar> void pcl::registration::TransformationEstimation2D<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::PointCloud<PointTarget>& cloud_tgt, const pcl::Correspondences& correspondences, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_2D.hpp#L110)
- 代表函数　[`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimation2D<PointSource, PointTarget, Scalar>::estimateRigidTransformation(ConstCloudIterator<PointSource>& source_it, ConstCloudIterator<PointTarget>& target_it, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_2D.hpp#L123)

### `registration::TransformationEstimationDualQuaternion::estimateRigidTransformation`

`registration/include/pcl/registration/impl/transformation_estimation_dual_quaternion.hpp`

- 参数适配或转发，共用同一结果　[`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationDualQuaternion<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::PointCloud<PointTarget>& cloud_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_dual_quaternion.hpp#L52)
- 参数适配或转发，共用同一结果　[`template <typename PointSource, typename PointTarget, typename Scalar> void pcl::registration::TransformationEstimationDualQuaternion<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::Indices& indices_src, const pcl::PointCloud<PointTarget>& cloud_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_dual_quaternion.hpp#L74)
- 参数适配或转发，共用同一结果　[`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationDualQuaternion<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::Indices& indices_src, const pcl::PointCloud<PointTarget>& cloud_tgt, const pcl::Indices& indices_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_dual_quaternion.hpp#L95)
- 参数适配或转发，共用同一结果　[`template <typename PointSource, typename PointTarget, typename Scalar> void pcl::registration::TransformationEstimationDualQuaternion<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::PointCloud<PointTarget>& cloud_tgt, const pcl::Correspondences& correspondences, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_dual_quaternion.hpp#L118)
- 代表函数　[`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationDualQuaternion<PointSource, PointTarget, Scalar>::estimateRigidTransformation(ConstCloudIterator<PointSource>& source_it, ConstCloudIterator<PointTarget>& target_it, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_dual_quaternion.hpp#L131)

### `registration::TransformationEstimationLM::estimateRigidTransformation`

`registration/include/pcl/registration/impl/transformation_estimation_lm.hpp`

- 代表函数　[`template <typename PointSource, typename PointTarget, typename MatScalar> inline void pcl::registration::TransformationEstimationLM<PointSource, PointTarget, MatScalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::PointCloud<PointTarget>& cloud_tgt, const pcl::Correspondences& correspondences, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_lm.hpp#L218)

### `registration::TransformationEstimationPointToPlaneLLS::estimateRigidTransformation`

`registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls.hpp`

- 参数适配或转发，共用同一结果　[`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationPointToPlaneLLS<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::PointCloud<PointTarget>& cloud_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls.hpp#L51)
- 参数适配或转发，共用同一结果　[`template <typename PointSource, typename PointTarget, typename Scalar> void pcl::registration::TransformationEstimationPointToPlaneLLS<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::Indices& indices_src, const pcl::PointCloud<PointTarget>& cloud_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls.hpp#L73)
- 参数适配或转发，共用同一结果　[`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationPointToPlaneLLS<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::Indices& indices_src, const pcl::PointCloud<PointTarget>& cloud_tgt, const pcl::Indices& indices_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls.hpp#L96)
- 参数适配或转发，共用同一结果　[`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationPointToPlaneLLS<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::PointCloud<PointTarget>& cloud_tgt, const pcl::Correspondences& correspondences, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls.hpp#L120)
- 代表函数　[`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationPointToPlaneLLS<PointSource, PointTarget, Scalar>::estimateRigidTransformation(ConstCloudIterator<PointSource>& source_it, ConstCloudIterator<PointTarget>& target_it, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls.hpp#L166)

### `registration::TransformationEstimationPointToPlaneLLSWeighted::estimateRigidTransformation(cloud_src, cloud_tgt, correspondences)`

`registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls_weighted.hpp`

- 代表函数　[`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationPointToPlaneLLSWeighted<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::PointCloud<PointTarget>& cloud_tgt, const pcl::Correspondences& correspondences, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls_weighted.hpp#L143)

### `registration::TransformationEstimationPointToPlaneLLSWeighted::estimateRigidTransformation(source_it, target_it, weights_it)`

`registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls_weighted.hpp`

- 参数适配或转发，共用同一结果　[`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationPointToPlaneLLSWeighted<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::PointCloud<PointTarget>& cloud_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls_weighted.hpp#L50)
- 参数适配或转发，共用同一结果　[`template <typename PointSource, typename PointTarget, typename Scalar> void pcl::registration::TransformationEstimationPointToPlaneLLSWeighted<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::Indices& indices_src, const pcl::PointCloud<PointTarget>& cloud_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls_weighted.hpp#L80)
- 参数适配或转发，共用同一结果　[`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationPointToPlaneLLSWeighted<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::Indices& indices_src, const pcl::PointCloud<PointTarget>& cloud_tgt, const pcl::Indices& indices_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls_weighted.hpp#L111)
- 代表函数　[`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationPointToPlaneLLSWeighted<PointSource, PointTarget, Scalar>::estimateRigidTransformation( ConstCloudIterator<PointSource>& source_it, ConstCloudIterator<PointTarget>& target_it, typename std::vector<Scalar>::const_iterator& weights_it, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls_weighted.hpp#L193)

### `registration::TransformationEstimationPointToPlaneWeighted::estimateRigidTransformation`

`registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_weighted.hpp`

- 代表函数　[`template <typename PointSource, typename PointTarget, typename MatScalar> inline void pcl::registration::TransformationEstimationPointToPlaneWeighted<PointSource, PointTarget, MatScalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::PointCloud<PointTarget>& cloud_tgt, const pcl::Correspondences& correspondences, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_weighted.hpp#L248)

### `registration::TransformationEstimationPointToPointRobust::estimateRigidTransformation`

`registration/include/pcl/registration/impl/transformation_estimation_point_to_point_robust.hpp`

- 参数适配或转发，共用同一结果　[`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationPointToPointRobust<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::PointCloud<PointTarget>& cloud_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_point_robust.hpp#L23)
- 参数适配或转发，共用同一结果　[`template <typename PointSource, typename PointTarget, typename Scalar> void pcl::registration::TransformationEstimationPointToPointRobust<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::Indices& indices_src, const pcl::PointCloud<PointTarget>& cloud_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_point_robust.hpp#L45)
- 参数适配或转发，共用同一结果　[`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationPointToPointRobust<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::Indices& indices_src, const pcl::PointCloud<PointTarget>& cloud_tgt, const pcl::Indices& indices_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_point_robust.hpp#L67)
- 参数适配或转发，共用同一结果　[`template <typename PointSource, typename PointTarget, typename Scalar> void pcl::registration::TransformationEstimationPointToPointRobust<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::PointCloud<PointTarget>& cloud_tgt, const pcl::Correspondences& correspondences, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_point_robust.hpp#L90)
- 代表函数　[`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationPointToPointRobust<PointSource, PointTarget, Scalar>::estimateRigidTransformation(ConstCloudIterator<PointSource>& source_it, ConstCloudIterator<PointTarget>& target_it, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_point_robust.hpp#L103)

### `registration::TransformationEstimationPointToPointRobust::computeWeighted3DCentroid`

`registration/include/pcl/registration/impl/transformation_estimation_point_to_point_robust.hpp`

- 代表函数　[`template <typename PointSource, typename PointTarget, typename Scalar> template <typename PointT> inline unsigned int pcl::registration::TransformationEstimationPointToPointRobust<PointSource, PointTarget, Scalar>::computeWeighted3DCentroid(ConstCloudIterator<PointT>& cloud_iterator, const Eigen::Matrix<Scalar, Eigen::Dynamic, 1>& weights, Eigen::Matrix<Scalar, 4, 1>& centroid) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_point_robust.hpp#L226)

### `registration::TransformationEstimationSVDScale::getTransformationFromCorrelation`

`registration/include/pcl/registration/impl/transformation_estimation_svd_scale.hpp`

- 代表函数　[`template <typename PointSource, typename PointTarget, typename Scalar> void pcl::registration::TransformationEstimationSVDScale<PointSource, PointTarget, Scalar>::getTransformationFromCorrelation( const Eigen::Matrix<Scalar, Eigen::Dynamic, Eigen::Dynamic>& cloud_src_demean, const Eigen::Matrix<Scalar, 4, 1>& centroid_src, const Eigen::Matrix<Scalar, Eigen::Dynamic, Eigen::Dynamic>& cloud_tgt_demean, const Eigen::Matrix<Scalar, 4, 1>& centroid_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_svd_scale.hpp#L48)

### `registration::TransformationEstimationSymmetricPointToPlaneLLS::estimateRigidTransformation`

`registration/include/pcl/registration/impl/transformation_estimation_symmetric_point_to_plane_lls.hpp`

- 参数适配或转发，共用同一结果　[`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationSymmetricPointToPlaneLLS<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::PointCloud<PointTarget>& cloud_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_symmetric_point_to_plane_lls.hpp#L47)
- 参数适配或转发，共用同一结果　[`template <typename PointSource, typename PointTarget, typename Scalar> void pcl::registration::TransformationEstimationSymmetricPointToPlaneLLS<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::Indices& indices_src, const pcl::PointCloud<PointTarget>& cloud_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_symmetric_point_to_plane_lls.hpp#L69)
- 参数适配或转发，共用同一结果　[`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationSymmetricPointToPlaneLLS<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::Indices& indices_src, const pcl::PointCloud<PointTarget>& cloud_tgt, const pcl::Indices& indices_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_symmetric_point_to_plane_lls.hpp#L92)
- 参数适配或转发，共用同一结果　[`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationSymmetricPointToPlaneLLS<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::PointCloud<PointTarget>& cloud_tgt, const pcl::Correspondences& correspondences, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_symmetric_point_to_plane_lls.hpp#L116)
- 代表函数　[`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationSymmetricPointToPlaneLLS<PointSource, PointTarget, Scalar>::estimateRigidTransformation(ConstCloudIterator<PointSource>& source_it, ConstCloudIterator<PointTarget>& target_it, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_symmetric_point_to_plane_lls.hpp#L150)

### `registration::CorrespondenceRejectorDistance::getRemainingCorrespondences`

`registration/src/correspondence_rejection_distance.cpp`

- 代表函数　[`void pcl::registration::CorrespondenceRejectorDistance::getRemainingCorrespondences( const pcl::Correspondences& original_correspondences, pcl::Correspondences& remaining_correspondences)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/src/correspondence_rejection_distance.cpp#L43)

### `registration::CorrespondenceRejectorMedianDistance::getRemainingCorrespondences`

`registration/src/correspondence_rejection_median_distance.cpp`

- 代表函数　[`void pcl::registration::CorrespondenceRejectorMedianDistance::getRemainingCorrespondences( const pcl::Correspondences& original_correspondences, pcl::Correspondences& remaining_correspondences)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/src/correspondence_rejection_median_distance.cpp#L43)

### `registration::CorrespondenceRejectorOneToOne::getRemainingCorrespondences`

`registration/src/correspondence_rejection_one_to_one.cpp`

- 代表函数　[`void pcl::registration::CorrespondenceRejectorOneToOne::getRemainingCorrespondences( const pcl::Correspondences& original_correspondences, pcl::Correspondences& remaining_correspondences)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/src/correspondence_rejection_one_to_one.cpp#L44)

### `registration::CorrespondenceRejectorVarTrimmed::getRemainingCorrespondences`

`registration/src/correspondence_rejection_var_trimmed.cpp`

- 代表函数　[`void pcl::registration::CorrespondenceRejectorVarTrimmed::getRemainingCorrespondences( const pcl::Correspondences& original_correspondences, pcl::Correspondences& remaining_correspondences)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/src/correspondence_rejection_var_trimmed.cpp#L43)

### `registration::CorrespondenceRejectorVarTrimmed::optimizeInlierRatio`

`registration/src/correspondence_rejection_var_trimmed.cpp`

- 代表函数　[`float pcl::registration::CorrespondenceRejectorVarTrimmed::optimizeInlierRatio( std::vector<double>& dists) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/src/correspondence_rejection_var_trimmed.cpp#L81)
