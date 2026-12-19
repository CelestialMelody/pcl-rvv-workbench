# RVV 优化待办

[模块总览](report.md) · [推荐清单](recommended.md)

先核实共用计算，再按验证难度安排独立入口，同一行覆盖分析节的全部推荐角度。

| 顺序 | 代表函数 | 排序依据与依赖 | 状态 | 完成说明 |
| --- | --- | --- | --- | --- |
| 1 | [`getAngle3D(Vector4f)`](analysis/angles.md#getangle3dvector4f) | 多个路径共用，先建立逐项对照 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。[单位方向锐角](../../topic/common/rvv-math/acos/report.md)只供受限输入参考。 |
| 2 | [`getAngle3D(Vector3f)`](analysis/angles.md#getangle3dvector3f) | 多个路径共用，先建立逐项对照 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。[单位方向锐角](../../topic/common/rvv-math/acos/report.md)只供受限输入参考。 |
| 3 | [`computeMedian`](analysis/order.md#computemedian) | 多个路径共用，先建立逐项对照 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 4 | [`compute3DCentroid(cloud)`](analysis/statistics.md#compute3dcentroidcloud) | 输入与输出可单独构造，先验证并行累加三个坐标及有效点数 | 待安排 |  |
| 5 | [`compute3DCentroid(cloud, indices)`](analysis/statistics.md#compute3dcentroidcloud-indices) | 输入与输出可单独构造，先验证并行累加三个坐标及有效点数 | 待安排 |  |
| 6 | [`computeCovarianceMatrix(cloud, centroid)`](analysis/statistics.md#computecovariancematrixcloud-centroid) | 输入与输出可单独构造，先验证以给定质心为基准成批形成六个二阶积 | 待安排 |  |
| 7 | [`computeCovarianceMatrix(cloud, indices, centroid)`](analysis/statistics.md#computecovariancematrixcloud-indices-centroid) | 多个路径共用，先建立逐项对照 | 待安排 |  |
| 8 | [`computeMeanAndCovarianceMatrix(cloud)`](analysis/statistics.md#computemeanandcovariancematrixcloud) | 输入与输出可单独构造，先验证同批累计平移后的一阶和二阶矩 | 待安排 |  |
| 9 | [`computeMeanAndCovarianceMatrix(cloud, indices)`](analysis/statistics.md#computemeanandcovariancematrixcloud-indices) | 输入与输出可单独构造，先验证同批累计平移后的一阶和二阶矩 | 待安排 |  |
| 10 | [`transformPointCloud(cloud, Matrix4)`](analysis/coordinates.md#transformpointcloudcloud-matrix4) | 输入与输出可单独构造，先验证跨点广播三行仿射系数计算 XYZ | 部分完成 | 已验证对齐 data 数组、至少 16 点的稠密整云和 float 矩阵，含原地与字段复制，非稠密和双精度仍回退。[报告](../../topic/common/transforms/transform-point-cloud/report.md) · [字段](../../topic/common/rvv-point-kernel/report.md) |
| 11 | [`transformPointCloudWithNormals(cloud, Matrix4)`](analysis/coordinates.md#transformpointcloudwithnormalscloud-matrix4) | 多个路径共用，先建立逐项对照 | 待安排 |  |
| 12 | [`detail::copyPointCloudMemcpy`](analysis/layout.md#detailcopypointcloudmemcpy) | 输入与输出可单独构造，先验证分批抽取和重排固定类型的公共字段 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 13 | [`detail::FieldCaster::operator ()`](analysis/layout.md#detailfieldcasteroperator-) | 多个路径共用，先建立逐项对照 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 14 | [`fromPCLPointCloud2`](analysis/layout.md#frompclpointcloud2) | 先核对[`detail::FieldCaster::operator ()`](analysis/layout.md#detailfieldcasteroperator-)，再量本层增量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 15 | [`PCLPointCloud2::concatenate`](analysis/layout.md#pclpointcloud2concatenate) | 多个路径共用，先建立逐项对照 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 16 | [`getMaxSegment(const PointCloud<PointT> &cloud, PointT &pmin, PointT &pmax)`](analysis/bounds.md#getmaxsegmentconst-pointcloudpointt-cloud-pointt-pmin-pointt-pmax) | 可独立检查固定一端并行求另一端的距离和极值 | 待安排 |  |
| 17 | [`getMaxSegment(const PointCloud<PointT> &cloud, const Indices &indices, PointT &pmin, PointT &pmax)`](analysis/bounds.md#getmaxsegmentconst-pointcloudpointt-cloud-const-indices-indices-pointt-pmin-pointt-pmax) | 可独立检查固定一端并行求另一端的距离和极值 | 待安排 |  |
| 18 | [`computeCovarianceMatrix(cloud)`](analysis/statistics.md#computecovariancematrixcloud) | 可独立检查同步归约六个原点二阶矩 | 待安排 |  |
| 19 | [`computeCovarianceMatrix(cloud, indices)`](analysis/statistics.md#computecovariancematrixcloud-indices) | 可独立检查同步归约六个原点二阶矩 | 待安排 |  |
| 20 | [`computeCentroidAndOBB(cloud)`](analysis/statistics.md#computecentroidandobbcloud) | 可独立检查将点投影到三个主轴并归约局部边界 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 21 | [`computeCentroidAndOBB(cloud, indices)`](analysis/statistics.md#computecentroidandobbcloud-indices) | 可独立检查将点投影到三个主轴并归约局部边界 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 22 | [`demeanPointCloud(cloud, PointCloud)`](analysis/coordinates.md#demeanpointcloudcloud-pointcloud) | 可独立检查对多点广播质心并减去三个坐标 | 待安排 |  |
| 23 | [`demeanPointCloud(cloud, indices, PointCloud)`](analysis/coordinates.md#demeanpointcloudcloud-indices-pointcloud) | 可独立检查对多点广播质心并减去三个坐标 | 待安排 |  |
| 24 | [`demeanPointCloud(cloud, Matrix)`](analysis/coordinates.md#demeanpointcloudcloud-matrix) | 可独立检查对多点广播质心并减去三个坐标 | 待安排 |  |
| 25 | [`demeanPointCloud(cloud, indices, Matrix)`](analysis/coordinates.md#demeanpointcloudcloud-indices-matrix) | 可独立检查对多点广播质心并减去三个坐标 | 待安排 |  |
| 26 | [`getMeanStd`](analysis/norms.md#getmeanstd) | 可独立检查同批累加值与平方和 | 待安排 |  |
| 27 | [`getPointsInBox`](analysis/bounds.md#getpointsinbox) | 可独立检查三轴区间并行比较并压缩原下标 | 待安排 |  |
| 28 | [`getMaxDistance(cloud)`](analysis/bounds.md#getmaxdistancecloud) | 可独立检查成批求到枢轴的距离并保留最远点 | 待安排 |  |
| 29 | [`getMaxDistance(cloud, indices)`](analysis/bounds.md#getmaxdistancecloud-indices) | 可独立检查成批求到枢轴的距离并保留最远点 | 待安排 |  |
| 30 | [`getMinMax3D(cloud)`](analysis/bounds.md#getminmax3dcloud) | 可独立检查一次读点更新四分量最小值和最大值 | 待安排 |  |
| 31 | [`getMinMax3D(cloud, indices)`](analysis/bounds.md#getminmax3dcloud-indices) | 可独立检查一次读点更新四分量最小值和最大值 | 待安排 |  |
| 32 | [`getMinMax(histogram, len)`](analysis/bounds.md#getminmaxhistogram-len) | 可独立检查成批读直方图分量并求两端极值 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 33 | [`calculatePolygonArea`](analysis/bounds.md#calculatepolygonarea) | 可独立检查并行累加多边形相邻边的叉积 | 待安排 |  |
| 34 | [`copyPointCloud(PointT, indices, PointT)`](analysis/layout.md#copypointcloudpointt-indices-pointt) | 可独立检查按下标聚集定长点并连续写出 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 35 | [`copyPointCloud(PointInT, indices, PointOutT)`](analysis/layout.md#copypointcloudpointint-indices-pointoutt) | 可独立检查分批抽取和重排固定类型的公共字段 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 36 | [`copyPointCloud(PointT, vector<PointIndices>, PointT)`](analysis/layout.md#copypointcloudpointt-vectorpointindices-pointt) | 可独立检查按下标聚集定长点并连续写出 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 37 | [`copyPointCloud(PointInT, vector<PointIndices>, PointOutT)`](analysis/layout.md#copypointcloudpointint-vectorpointindices-pointoutt) | 可独立检查分批抽取和重排固定类型的公共字段 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 38 | [`concatenateFields(PointCloud)`](analysis/layout.md#concatenatefieldspointcloud) | 可独立检查分批抽取和重排固定类型的公共字段 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 39 | [`L1_Norm`](analysis/norms.md#l1_norm) | 可独立检查逐维计算差值或加权差再归约 | 待安排 |  |
| 40 | [`L2_Norm_SQR`](analysis/norms.md#l2_norm_sqr) | 可独立检查逐维计算差值或加权差再归约 | 待安排 |  |
| 41 | [`Linf_Norm`](analysis/norms.md#linf_norm) | 可独立检查逐维计算差值或加权差再归约 | 待安排 |  |
| 42 | [`JM_Norm`](analysis/norms.md#jm_norm) | 可独立检查成批开方并归约分量贡献 | 待安排 |  |
| 43 | [`B_Norm`](analysis/norms.md#b_norm) | 可独立检查成批开方并归约分量贡献 | 待安排 |  |
| 44 | [`Sublinear_Norm`](analysis/norms.md#sublinear_norm) | 可独立检查逐维计算差值或加权差再归约 | 待安排 |  |
| 45 | [`CS_Norm`](analysis/norms.md#cs_norm) | 可独立检查用非零和掩码并行求平方差比值 | 待安排 |  |
| 46 | [`PF_Norm`](analysis/norms.md#pf_norm) | 可独立检查逐维计算差值或加权差再归约 | 待安排 |  |
| 47 | [`K_Norm`](analysis/norms.md#k_norm) | 可独立检查逐维计算差值或加权差再归约 | 待安排 |  |
| 48 | [`HIK_Norm`](analysis/norms.md#hik_norm) | 可独立检查对两段直方图取逐维较小值并求和 | 待安排 |  |
| 49 | [`PCA::project`](analysis/coordinates.md#pcaproject) | 可独立检查用固定特征向量矩阵成批投影或重建 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 50 | [`PCA::reconstruct`](analysis/coordinates.md#pcareconstruct) | 可独立检查用固定特征向量矩阵成批投影或重建 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 51 | [`transformPointCloud(cloud, indices, Matrix4)`](analysis/coordinates.md#transformpointcloudcloud-indices-matrix4) | 可独立检查跨点广播三行仿射系数计算 XYZ | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 52 | [`transformPointCloud(PointXY, Affine2f)`](analysis/coordinates.md#transformpointcloudpointxy-affine2f) | 可独立检查按二维坐标对成批做仿射变换 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 53 | [`transformPointCloudWithNormals(cloud, indices, Matrix4)`](analysis/coordinates.md#transformpointcloudwithnormalscloud-indices-matrix4) | 可独立检查同批变换坐标与法向量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 54 | [`toPCLPointCloud2(const PointCloud<PointT>& cloud, PCLPointCloud2& msg, bool padding)`](analysis/layout.md#topclpointcloud2const-pointcloudpointt-cloud-pclpointcloud2-msg-bool-padding) | 可独立检查写消息时分批去除点内填充 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 55 | [`toPCLPointCloud2(const CloudT& cloud, PCLImage& msg)`](analysis/layout.md#topclpointcloud2const-cloudt-cloud-pclimage-msg) | 可独立检查批量抽出打包颜色中的三个字节 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 56 | [`toPCLPointCloud2(const PCLPointCloud2& cloud, PCLImage& msg)`](analysis/layout.md#topclpointcloud2const-pclpointcloud2-cloud-pclimage-msg) | 可独立检查批量抽出打包颜色中的三个字节 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 57 | [`PointRepresentation::isValid`](analysis/representation.md#pointrepresentationisvalid) | 可独立检查分块检查表示向量的有限性 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 58 | [`PointRepresentation::vectorize(const PointT &p, OutputType &out)`](analysis/representation.md#pointrepresentationvectorizeconst-pointt-p-outputtype-out) | 可独立检查成批应用各维重标定系数 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 59 | [`PointRepresentation::vectorize(const PointT &p, float* out)`](analysis/representation.md#pointrepresentationvectorizeconst-pointt-p-float-out) | 可独立检查成批应用各维重标定系数 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 60 | [`PointRepresentation::vectorize(const PointT &p, std::vector<float> &out)`](analysis/representation.md#pointrepresentationvectorizeconst-pointt-p-stdvectorfloat-out) | 可独立检查成批应用各维重标定系数 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 61 | [`PointCloudRGBtoI(const PointCloud<RGB>& in, PointCloud<Intensity>& out)`](analysis/color.md#pointcloudrgbtoiconst-pointcloudrgb-in-pointcloudintensity-out) | 可独立检查批量拆出 RGB 并计算亮度 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 62 | [`PointCloudRGBtoI(const PointCloud<RGB>& in, PointCloud<Intensity8u>& out)`](analysis/color.md#pointcloudrgbtoiconst-pointcloudrgb-in-pointcloudintensity8u-out) | 可独立检查批量拆出 RGB 并计算亮度 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 63 | [`PointCloudRGBtoI(const PointCloud<RGB>& in, PointCloud<Intensity32u>& out)`](analysis/color.md#pointcloudrgbtoiconst-pointcloudrgb-in-pointcloudintensity32u-out) | 可独立检查批量拆出 RGB 并计算亮度 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 64 | [`PointCloudXYZRGBtoXYZHSV`](analysis/color.md#pointcloudxyzrgbtoxyzhsv) | 可独立检查按通道极值和色相区间成批换色 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 65 | [`PointCloudXYZHSVtoXYZRGB`](analysis/color.md#pointcloudxyzhsvtoxyzrgb) | 可独立检查按通道极值和色相区间成批换色 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 66 | [`PointCloudXYZRGBAtoXYZHSV`](analysis/color.md#pointcloudxyzrgbatoxyzhsv) | 可独立检查按通道极值和色相区间成批换色 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 67 | [`PointCloudXYZRGBtoXYZI`](analysis/color.md#pointcloudxyzrgbtoxyzi) | 可独立检查批量拆出 RGB 并计算亮度 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 68 | [`PointCloudDepthAndRGBtoXYZRGBA`](analysis/color.md#pointclouddepthandrgbtoxyzrgba) | 可独立检查按像素行反投影并拼入颜色 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 69 | [`getMinMax(PCLPointCloud2, field_name)`](analysis/bounds.md#getminmaxpclpointcloud2-field_name) | 可独立检查成批读直方图分量并求两端极值 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 70 | [`getMeanStdDev`](analysis/norms.md#getmeanstddev) | 可独立检查同批累加值与平方和 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 71 | [`FeatureHistogram::getMeanValue`](analysis/norms.md#featurehistogramgetmeanvalue) | 可独立检查并行平滑相邻三箱并定位峰值 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 72 | [`FeatureHistogram::getVariance`](analysis/norms.md#featurehistogramgetvariance) | 可独立检查并行累加每箱加权偏差 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 73 | [`GaussianKernel::convolveRows(PointCloud<float>)`](analysis/convolution.md#gaussiankernelconvolverowspointcloudfloat) | 可独立检查对多个中心同步累计一维核乘积 | 待安排 |  |
| 74 | [`GaussianKernel::convolveCols(PointCloud<float>)`](analysis/convolution.md#gaussiankernelconvolvecolspointcloudfloat) | 可独立检查对多个中心同步累计一维核乘积 | 待安排 |  |
| 75 | [`getPointCloudAsEigen`](analysis/layout.md#getpointcloudaseigen) | 可独立检查按固定偏移在消息与目标布局间批量搬移字段 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 76 | [`getEigenAsPointCloud`](analysis/layout.md#geteigenaspointcloud) | 可独立检查按固定偏移在消息与目标布局间批量搬移字段 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 77 | [`copyPointCloud(PCLPointCloud2, Indices)`](analysis/layout.md#copypointcloudpclpointcloud2-indices) | 可独立检查按下标聚集定长点并连续写出 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 78 | [`copyPointCloud(PCLPointCloud2, aligned_allocator)`](analysis/layout.md#copypointcloudpclpointcloud2-aligned_allocator) | 可独立检查按下标聚集定长点并连续写出 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 79 | [`RangeImage::getRangesArray`](analysis/range.md#rangeimagegetrangesarray) | 可独立检查跨点读取距离字段并抽取、判别或归约 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 80 | [`RangeImage::setUnseenToMaxRange`](analysis/range.md#rangeimagesetunseentomaxrange) | 可独立检查跨点读取距离字段并抽取、判别或归约 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 81 | [`RangeImage::getMinMaxRanges`](analysis/range.md#rangeimagegetminmaxranges) | 可独立检查跨点读取距离字段并抽取、判别或归约 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 82 | [`RangeImage::getBlurredImageUsingIntegralImage`](analysis/range.md#rangeimagegetblurredimageusingintegralimage) | 可独立检查对相邻输出成批计算窗口范围均值 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 83 | [`RangeImagePlanar::setDisparityImage`](analysis/depth.md#rangeimageplanarsetdisparityimage) | 可独立检查跨列还原深度、坐标与量程 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 84 | [`RangeImagePlanar::setDepthImage(const float*)`](analysis/depth.md#rangeimageplanarsetdepthimageconst-float) | 可独立检查跨列还原深度、坐标与量程 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 85 | [`RangeImagePlanar::setDepthImage(const unsigned short*)`](analysis/depth.md#rangeimageplanarsetdepthimageconst-unsigned-short) | 可独立检查跨列还原深度、坐标与量程 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 86 | [`PolygonMesh::concatenate`](analysis/order.md#polygonmeshconcatenate) | 先核对[`PCLPointCloud2::concatenate`](analysis/layout.md#pclpointcloud2concatenate)，再量本层增量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 87 | [`computeNDCentroid(cloud)`](analysis/statistics.md#computendcentroidcloud) | 可独立检查跨点累计已知字段列表的各维值 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 88 | [`computeNDCentroid(cloud, indices)`](analysis/statistics.md#computendcentroidcloud-indices) | 可独立检查跨点累计已知字段列表的各维值 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 89 | [`computeCentroid(const PointCloud<PointInT>& cloud, PointOutT& centroid)`](analysis/statistics.md#computecentroidconst-pointcloudpointint-cloud-pointoutt-centroid) | 可独立检查成批累加兼容的坐标和颜色分量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 90 | [`computeCentroid(const PointCloud<PointInT>& cloud, const Indices& indices, PointOutT& centroid)`](analysis/statistics.md#computecentroidconst-pointcloudpointint-cloud-const-indices-indices-pointoutt-centroid) | 可独立检查成批累加兼容的坐标和颜色分量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 91 | [`PolynomialCalculationsT::bivariatePolynomialApproximation`](analysis/polynomial.md#polynomialcalculationstbivariatepolynomialapproximation) | 可独立检查批量生成同阶样本的基函数积并累加法方程 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 92 | [`estimateProjectionMatrix`](analysis/coordinates.md#estimateprojectionmatrix) | 可独立检查按点构造投影方程的四组矩阵项 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 93 | [`PointCloud::PointCloud（Indices）`](analysis/layout.md#pointcloudpointcloudindices) | 可独立检查成批聚集非连续点记录并保持输入次序 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 94 | [`DefaultPointRepresentation::copyToFloatArray`](analysis/representation.md#defaultpointrepresentationcopytofloatarray) | 可独立检查将 BRISK 字节描述子分批扩宽为 float | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 95 | [`PointXYZRGBtoXYZLAB`](analysis/color.md#pointxyzrgbtoxyzlab) | 可独立检查跨多点拆色并查双精度表换算 LAB | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 96 | [`RangeImage::getSurfaceInformation`](analysis/range.md#rangeimagegetsurfaceinformation) | 可独立检查按窗口行计算有效邻点的距离并紧凑写表 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 97 | [`RangeImage::getSquaredDistanceOfNthNeighbor`](analysis/range.md#rangeimagegetsquareddistanceofnthneighbor) | 可独立检查按窗口行计算有效邻点的距离并紧凑写表 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 98 | [`RangeImage::getAverageViewPoint`](analysis/range.md#rangeimagegetaverageviewpoint) | 可独立检查同步验证视点的三个分量并归约 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 99 | [`traits::plus`](analysis/arrays.md#traitsplus) | 可独立检查沿特征数组维度做算术更新 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 100 | [`traits::plusscalar`](analysis/arrays.md#traitsplusscalar) | 可独立检查沿特征数组维度做算术更新 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 101 | [`traits::minus`](analysis/arrays.md#traitsminus) | 可独立检查沿特征数组维度做算术更新 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 102 | [`traits::minusscalar`](analysis/arrays.md#traitsminusscalar) | 可独立检查沿特征数组维度做算术更新 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 103 | [`traits::mulscalar`](analysis/arrays.md#traitsmulscalar) | 可独立检查沿特征数组维度做算术更新 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 104 | [`traits::divscalar`](analysis/arrays.md#traitsdivscalar) | 可独立检查沿特征数组维度做算术更新 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 105 | [`traits::divscalar2`](analysis/arrays.md#traitsdivscalar2) | 可独立检查沿特征数组维度做算术更新 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 106 | [`BearingAngleImage::generateBAImage`](analysis/range.md#bearingangleimagegeneratebaimage) | 可独立检查跨列计算对角点对的三组模方与灰度打包 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 107 | [`getRejectedQueryIndices`](analysis/layout.md#getrejectedqueryindices) | 可独立检查按步长抽取筛选前后对应表的查询下标 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 108 | [`concatenateFields(PCLPointCloud2)`](analysis/layout.md#concatenatefieldspclpointcloud2) | 可独立检查按固定偏移在消息与目标布局间批量搬移字段 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 109 | [`RangeImage::getHalfImage`](analysis/range.md#rangeimagegethalfimage) | 可独立检查跨目标像素并行选择源块代表点 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 110 | [`RangeImage::getSubImage`](analysis/range.md#rangeimagegetsubimage) | 可独立检查跨目标像素并行选择源块代表点 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 111 | [`RangeImage::extractFarRanges`](analysis/range.md#rangeimageextractfarranges) | 可独立检查用字段掩码提取远点并按序紧凑写入 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 112 | [`RangeImage::getBlurredImage`](analysis/range.md#rangeimagegetblurredimage) | 可独立检查对相邻输出成批计算窗口范围均值 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 113 | [`PCLBase::setIndices(矩形)`](analysis/roi.md#pclbasesetindices矩形) | 可独立检查逐行生成连续列号并加行偏移 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
