# 推荐优化

本组共 113 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 推荐理由 |
| --- | --- | --- | --- |
| [`PolygonMesh::concatenate`](analysis/order.md#polygonmeshconcatenate) | [`common/include/pcl/PolygonMesh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/PolygonMesh.h#L29) | 对每个面的顶点编号加点数偏移 | 两层 transform 中外层复制面，内层对该面的连续顶点编号加同一偏移，长面可分块，三角形回退。 |
| [`computeMedian`](analysis/order.md#computemedian) | [`common/include/pcl/common/common.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/common.h#L284) | 归约偶数长度分区后右半段的最小值 | 偶数长度经 nth_element 分区后，右半段仍需独立求最小值，最终只把两个中间量交给回调。 |
| [`getMaxSegment(const PointCloud<PointT> &cloud, PointT &pmin, PointT &pmax)`](analysis/bounds.md#getmaxsegmentconst-pointcloudpointt-cloud-pointt-pmin-pointt-pmax) | [`common/include/pcl/common/distances.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/distances.h#L105) | 固定一端并行求另一端的距离和极值 | 内层点对互不影响，可批量形成距离平方。 |
| [`getMaxSegment(const PointCloud<PointT> &cloud, const Indices &indices, PointT &pmin, PointT &pmax)`](analysis/bounds.md#getmaxsegmentconst-pointcloudpointt-cloud-const-indices-indices-pointt-pmin-pointt-pmax) | [`common/include/pcl/common/distances.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/distances.h#L145) | 固定一端并行求另一端的距离和极值 | 内层点对互不影响，可批量形成距离平方。 |
| [`compute3DCentroid(cloud)`](analysis/statistics.md#compute3dcentroidcloud) | [`common/include/pcl/common/impl/centroid.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L88) | 并行累加三个坐标及有效点数 | 三个有序和共用一次坐标读取和有限掩码。 |
| [`compute3DCentroid(cloud, indices)`](analysis/statistics.md#compute3dcentroidcloud-indices) | [`common/include/pcl/common/impl/centroid.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L136) | 并行累加三个坐标及有效点数 | 三个有序和共用一次坐标读取和有限掩码。 |
| [`computeCovarianceMatrix(cloud, centroid)`](analysis/statistics.md#computecovariancematrixcloud-centroid) | [`common/include/pcl/common/impl/centroid.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L191) | 以给定质心为基准成批形成六个二阶积 | 同一组偏差可供上三角各项复用。 |
| [`computeCovarianceMatrix(cloud, indices, centroid)`](analysis/statistics.md#computecovariancematrixcloud-indices-centroid) | [`common/include/pcl/common/impl/centroid.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L280) | 以给定质心为基准成批形成六个二阶积 | 同一组偏差可供上三角各项复用。 |
| [`computeCovarianceMatrix(cloud)`](analysis/statistics.md#computecovariancematrixcloud) | [`common/include/pcl/common/impl/centroid.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L391) | 同步归约六个原点二阶矩 | 一批坐标可共用乘法输入，无需生成去中心点云。 |
| [`computeCovarianceMatrix(cloud, indices)`](analysis/statistics.md#computecovariancematrixcloud-indices) | [`common/include/pcl/common/impl/centroid.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L445) | 同步归约六个原点二阶矩 | 一批坐标可共用乘法输入，无需生成去中心点云。 |
| [`computeMeanAndCovarianceMatrix(cloud)`](analysis/statistics.md#computemeanandcovariancematrixcloud) | [`common/include/pcl/common/impl/centroid.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L508) | 同批累计平移后的一阶和二阶矩 | 九个分量共用点读取，主扫描内有足够独立乘加。 |
| [`computeMeanAndCovarianceMatrix(cloud, indices)`](analysis/statistics.md#computemeanandcovariancematrixcloud-indices) | [`common/include/pcl/common/impl/centroid.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L580) | 同批累计平移后的一阶和二阶矩 | 九个分量共用点读取，主扫描内有足够独立乘加。 |
| [`computeCentroidAndOBB(cloud)`](analysis/statistics.md#computecentroidandobbcloud) | [`common/include/pcl/common/impl/centroid.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L662) | 将点投影到三个主轴并归约局部边界 | 特征分解后轴固定，第二次扫描可批量求坐标及极值。 |
| [`computeCentroidAndOBB(cloud, indices)`](analysis/statistics.md#computecentroidandobbcloud-indices) | [`common/include/pcl/common/impl/centroid.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L795) | 将点投影到三个主轴并归约局部边界 | 特征分解后轴固定，第二次扫描可批量求坐标及极值。 |
| [`demeanPointCloud(cloud, PointCloud)`](analysis/coordinates.md#demeanpointcloudcloud-pointcloud) | [`common/include/pcl/common/impl/centroid.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L965) | 对多点广播质心并减去三个坐标 | 各输出点或矩阵列独立，可合并定步读写与坐标减法。 |
| [`demeanPointCloud(cloud, indices, PointCloud)`](analysis/coordinates.md#demeanpointcloudcloud-indices-pointcloud) | [`common/include/pcl/common/impl/centroid.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L982) | 对多点广播质心并减去三个坐标 | 各输出点或矩阵列独立，可合并定步读写与坐标减法。 |
| [`demeanPointCloud(cloud, Matrix)`](analysis/coordinates.md#demeanpointcloudcloud-matrix) | [`common/include/pcl/common/impl/centroid.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L1053) | 对多点广播质心并减去三个坐标 | 各输出点或矩阵列独立，可合并定步读写与坐标减法。 |
| [`demeanPointCloud(cloud, indices, Matrix)`](analysis/coordinates.md#demeanpointcloudcloud-indices-matrix) | [`common/include/pcl/common/impl/centroid.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L1076) | 对多点广播质心并减去三个坐标 | 各输出点或矩阵列独立，可合并定步读写与坐标减法。 |
| [`computeNDCentroid(cloud)`](analysis/statistics.md#computendcentroidcloud) | [`common/include/pcl/common/impl/centroid.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L1110) | 跨点累计已知字段列表的各维值 | 静态字段表可识别常用坐标或颜色组合，跨点复用取址和累加，未知点型沿用原累加器。 |
| [`computeNDCentroid(cloud, indices)`](analysis/statistics.md#computendcentroidcloud-indices) | [`common/include/pcl/common/impl/centroid.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L1132) | 跨点累计已知字段列表的各维值 | 静态字段表可识别常用坐标或颜色组合，跨点复用取址和累加，未知点型沿用原累加器。 |
| [`computeCentroid(const PointCloud<PointInT>& cloud, PointOutT& centroid)`](analysis/statistics.md#computecentroidconst-pointcloudpointint-cloud-pointoutt-centroid) | [`common/include/pcl/common/impl/centroid.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L1186) | 成批累加兼容的坐标和颜色分量 | 静态字段表可识别常用坐标或颜色组合，跨点复用取址和累加，未知点型沿用原累加器。 |
| [`computeCentroid(const PointCloud<PointInT>& cloud, const Indices& indices, PointOutT& centroid)`](analysis/statistics.md#computecentroidconst-pointcloudpointint-cloud-const-indices-indices-pointoutt-centroid) | [`common/include/pcl/common/impl/centroid.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L1205) | 成批累加兼容的坐标和颜色分量 | 静态字段表可识别常用坐标或颜色组合，跨点复用取址和累加，未知点型沿用原累加器。 |
| [`getAngle3D(Vector4f)`](analysis/angles.md#getangle3dvector4f) | [`common/include/pcl/common/impl/common.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L46) | 批量计算四维夹角的余弦输入 | 法向平面和法向球逐索引反复提供四分量向量，可批量归一、点乘与钳位。 |
| [`getAngle3D(Vector3f)`](analysis/angles.md#getangle3dvector3f) | [`common/include/pcl/common/impl/common.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L58) | 批量计算三维夹角的余弦输入 | 圆柱模型求距、选点和计数都对法线与径向三维向量求角，两组分量可以按点并行。 |
| [`getMeanStd`](analysis/norms.md#getmeanstd) | [`common/include/pcl/common/impl/common.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L123) | 同批累加值与平方和 | 两路统计共享连续输入，可减少标量乘加。 |
| [`getPointsInBox`](analysis/bounds.md#getpointsinbox) | [`common/include/pcl/common/impl/common.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L153) | 三轴区间并行比较并压缩原下标 | 整云扫描只有命中位置依赖前缀计数。 |
| [`getMaxDistance(cloud)`](analysis/bounds.md#getmaxdistancecloud) | [`common/include/pcl/common/impl/common.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L196) | 成批求到枢轴的距离并保留最远点 | 每个点与相同枢轴作差，候选极值可随位置归约。 |
| [`getMaxDistance(cloud, indices)`](analysis/bounds.md#getmaxdistancecloud-indices) | [`common/include/pcl/common/impl/common.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L243) | 成批求到枢轴的距离并保留最远点 | 每个点与相同枢轴作差，候选极值可随位置归约。 |
| [`getMinMax3D(cloud)`](analysis/bounds.md#getminmax3dcloud) | [`common/include/pcl/common/impl/common.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L304) | 一次读点更新四分量最小值和最大值 | 普通路径按单点做 Eigen 分量比较，可同时处理多点。 |
| [`getMinMax3D(cloud, indices)`](analysis/bounds.md#getminmax3dcloud-indices) | [`common/include/pcl/common/impl/common.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L347) | 一次读点更新四分量最小值和最大值 | 普通路径按单点做 Eigen 分量比较，可同时处理多点。 |
| [`getMinMax(histogram, len)`](analysis/bounds.md#getminmaxhistogram-len) | [`common/include/pcl/common/impl/common.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L399) | 成批读直方图分量并求两端极值 | 一段 float 可在一次加载后同时更新两个端点。 |
| [`calculatePolygonArea`](analysis/bounds.md#calculatepolygonarea) | [`common/include/pcl/common/impl/common.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L413) | 并行累加多边形相邻边的叉积 | 相邻端点只读，可错位加载并有序归约。 |
| [`detail::copyPointCloudMemcpy`](analysis/layout.md#detailcopypointcloudmemcpy) | [`common/include/pcl/common/impl/io.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/io.hpp#L261) | 分批抽取和重排固定类型的公共字段 | 整云入口处理元数据和扩容，异型助手才逐点复制公共字段，同型 std::copy 保留。 |
| [`copyPointCloud(PointT, indices, PointT)`](analysis/layout.md#copypointcloudpointt-indices-pointt) | [`common/include/pcl/common/impl/io.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/io.hpp#L299) | 按下标聚集定长点并连续写出 | 已给定下标次序，固定记录布局允许分块聚集后连续写出，先覆盖连续段，再量乱序代价。 |
| [`copyPointCloud(PointInT, indices, PointOutT)`](analysis/layout.md#copypointcloudpointint-indices-pointoutt) | [`common/include/pcl/common/impl/io.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/io.hpp#L327) | 分批抽取和重排固定类型的公共字段 | 已给定下标次序，固定记录布局允许分块聚集后连续写出，先覆盖连续段，再量乱序代价。 |
| [`copyPointCloud(PointT, vector<PointIndices>, PointT)`](analysis/layout.md#copypointcloudpointt-vectorpointindices-pointt) | [`common/include/pcl/common/impl/io.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/io.hpp#L365) | 按下标聚集定长点并连续写出 | 已给定下标次序，固定记录布局允许分块聚集后连续写出，先覆盖连续段，再量乱序代价。 |
| [`copyPointCloud(PointInT, vector<PointIndices>, PointOutT)`](analysis/layout.md#copypointcloudpointint-vectorpointindices-pointoutt) | [`common/include/pcl/common/impl/io.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/io.hpp#L404) | 分批抽取和重排固定类型的公共字段 | 已给定下标次序，固定记录布局允许分块聚集后连续写出，先覆盖连续段，再量乱序代价。 |
| [`concatenateFields(PointCloud)`](analysis/layout.md#concatenatefieldspointcloud) | [`common/include/pcl/common/impl/io.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/io.hpp#L442) | 分批抽取和重排固定类型的公共字段 | 模板字段表对整批点恒定，可改为分段读写。 |
| [`L1_Norm`](analysis/norms.md#l1_norm) | [`common/include/pcl/common/impl/norms.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L87) | 逐维计算差值或加权差再归约 | 两端同维数组连续，绝对值、平方、开方或极值可跨维计算。 |
| [`L2_Norm_SQR`](analysis/norms.md#l2_norm_sqr) | [`common/include/pcl/common/impl/norms.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L97) | 逐维计算差值或加权差再归约 | 两端同维数组连续，绝对值、平方、开方或极值可跨维计算。 |
| [`Linf_Norm`](analysis/norms.md#linf_norm) | [`common/include/pcl/common/impl/norms.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L117) | 逐维计算差值或加权差再归约 | 两端同维数组连续，绝对值、平方、开方或极值可跨维计算。 |
| [`JM_Norm`](analysis/norms.md#jm_norm) | [`common/include/pcl/common/impl/norms.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L127) | 成批开方并归约分量贡献 | 平方根可沿维度并行，末端标量函数只需保留一次。 |
| [`B_Norm`](analysis/norms.md#b_norm) | [`common/include/pcl/common/impl/norms.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L139) | 成批开方并归约分量贡献 | 平方根可沿维度并行，末端标量函数只需保留一次。 |
| [`Sublinear_Norm`](analysis/norms.md#sublinear_norm) | [`common/include/pcl/common/impl/norms.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L156) | 逐维计算差值或加权差再归约 | 两端同维数组连续，绝对值、平方、开方或极值可跨维计算。 |
| [`CS_Norm`](analysis/norms.md#cs_norm) | [`common/include/pcl/common/impl/norms.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L168) | 用非零和掩码并行求平方差比值 | 同一维的和与差可共用输入，跳过无效除法。 |
| [`PF_Norm`](analysis/norms.md#pf_norm) | [`common/include/pcl/common/impl/norms.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L196) | 逐维计算差值或加权差再归约 | 两端同维数组连续，绝对值、平方、开方或极值可跨维计算。 |
| [`K_Norm`](analysis/norms.md#k_norm) | [`common/include/pcl/common/impl/norms.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L207) | 逐维计算差值或加权差再归约 | 两端同维数组连续，绝对值、平方、开方或极值可跨维计算。 |
| [`HIK_Norm`](analysis/norms.md#hik_norm) | [`common/include/pcl/common/impl/norms.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L232) | 对两段直方图取逐维较小值并求和 | 按维连续读取，最小值选择无需分支。 |
| [`PCA::project`](analysis/coordinates.md#pcaproject) | [`common/include/pcl/common/impl/pca.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/pca.hpp#L178) | 用固定特征向量矩阵成批投影或重建 | PCA 初始化完成后每个稠密点使用同一组基向量。 |
| [`PCA::reconstruct`](analysis/coordinates.md#pcareconstruct) | [`common/include/pcl/common/impl/pca.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/pca.hpp#L220) | 用固定特征向量矩阵成批投影或重建 | PCA 初始化完成后每个稠密点使用同一组基向量。 |
| [`PolynomialCalculationsT::bivariatePolynomialApproximation`](analysis/polynomial.md#polynomialcalculationstbivariatepolynomialapproximation) | [`common/include/pcl/common/impl/polynomial_calculations.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/polynomial_calculations.hpp#L407) | 批量生成同阶样本的基函数积并累加法方程 | 固定阶数下各样本产生相同形状的基函数，可跨样本生成乘积并保序累加，求解留给 Eigen。 |
| [`estimateProjectionMatrix`](analysis/coordinates.md#estimateprojectionmatrix) | [`common/include/pcl/common/impl/projection_matrix.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/projection_matrix.hpp#L82) | 按点构造投影方程的四组矩阵项 | 每个像素坐标与空间坐标能同时贡献多个积。 |
| [`transformPointCloud(cloud, Matrix4)`](analysis/coordinates.md#transformpointcloudcloud-matrix4) | [`common/include/pcl/common/impl/transforms.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/transforms.hpp#L220) | 跨点广播三行仿射系数计算 XYZ | 普通 Transformer 每次仅变换一个点，跨点可复用系数并合并有限性判断。 |
| [`transformPointCloud(cloud, indices, Matrix4)`](analysis/coordinates.md#transformpointcloudcloud-indices-matrix4) | [`common/include/pcl/common/impl/transforms.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/transforms.hpp#L262) | 跨点广播三行仿射系数计算 XYZ | 普通 Transformer 每次仅变换一个点，跨点可复用系数并合并有限性判断。 |
| [`transformPointCloud(PointXY, Affine2f)`](analysis/coordinates.md#transformpointcloudpointxy-affine2f) | [`common/include/pcl/common/impl/transforms.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/transforms.hpp#L309) | 按二维坐标对成批做仿射变换 | PointXY 只需两行系数，能并行替代逐点小矩阵乘法。 |
| [`transformPointCloudWithNormals(cloud, Matrix4)`](analysis/coordinates.md#transformpointcloudwithnormalscloud-matrix4) | [`common/include/pcl/common/impl/transforms.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/transforms.hpp#L348) | 同批变换坐标与法向量 | 两次小矩阵乘法共享旋转系数和位置有效掩码。 |
| [`transformPointCloudWithNormals(cloud, indices, Matrix4)`](analysis/coordinates.md#transformpointcloudwithnormalscloud-indices-matrix4) | [`common/include/pcl/common/impl/transforms.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/transforms.hpp#L394) | 同批变换坐标与法向量 | 两次小矩阵乘法共享旋转系数和位置有效掩码。 |
| [`detail::FieldCaster::operator ()`](analysis/layout.md#detailfieldcasteroperator-) | [`common/include/pcl/conversions.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/conversions.h#L129) | 按行跨点执行标量类型转换 | 精确匹配时直接返回，类型不同才在语句宏内逐行转换，能按源与目标步距合批。 |
| [`fromPCLPointCloud2`](analysis/layout.md#frompclpointcloud2) | [`common/include/pcl/conversions.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/conversions.h#L228) | 按字段映射分批解包并转换数值 | 保留整块和整行 memcpy，仅把多字段映射的小块复制按点批处理，类型转换另交 FieldCaster。 |
| [`toPCLPointCloud2(const PointCloud<PointT>& cloud, PCLPointCloud2& msg, bool padding)`](analysis/layout.md#topclpointcloud2const-pointcloudpointt-cloud-pclpointcloud2-msg-bool-padding) | [`common/include/pcl/conversions.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/conversions.h#L371) | 写消息时分批去除点内填充 | 字段偏移对整批记录固定，布局不同时可合并字段提取和交织写入，连续整块复制照旧。 |
| [`toPCLPointCloud2(const CloudT& cloud, PCLImage& msg)`](analysis/layout.md#topclpointcloud2const-cloudt-cloud-pclimage-msg) | [`common/include/pcl/conversions.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/conversions.h#L441) | 批量抽出打包颜色中的三个字节 | 相邻点的颜色偏移相同，能直接交错写图像。 |
| [`toPCLPointCloud2(const PCLPointCloud2& cloud, PCLImage& msg)`](analysis/layout.md#topclpointcloud2const-pclpointcloud2-cloud-pclimage-msg) | [`common/include/pcl/conversions.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/conversions.h#L475) | 批量抽出打包颜色中的三个字节 | 相邻点的颜色偏移相同，能直接交错写图像。 |
| [`PCLBase::setIndices(矩形)`](analysis/roi.md#pclbasesetindices矩形) | [`common/include/pcl/impl/pcl_base.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/impl/pcl_base.hpp#L98) | 逐行生成连续列号并加行偏移 | 尺寸检查通过后，每行能复用行起点，跨列计算并写入对应下标。 |
| [`PointCloud::PointCloud（Indices）`](analysis/layout.md#pointcloudpointcloudindices) | [`common/include/pcl/point_cloud.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_cloud.h#L186) | 成批聚集非连续点记录并保持输入次序 | 已给定下标次序，固定记录布局允许分块聚集后连续写出，先覆盖连续段，再量乱序代价。 |
| [`PointRepresentation::isValid`](analysis/representation.md#pointrepresentationisvalid) | [`common/include/pcl/point_representation.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_representation.h#L103) | 分块检查表示向量的有限性 | 描述子维数独立于点数，长表示内仍有连续分量可批处理，三维短路径及任意自定义转换保留。 |
| [`PointRepresentation::vectorize(const PointT &p, OutputType &out)`](analysis/representation.md#pointrepresentationvectorizeconst-pointt-p-outputtype-out) | [`common/include/pcl/point_representation.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_representation.h#L143) | 成批应用各维重标定系数 | 描述子维数独立于点数，长表示内仍有连续分量可批处理，三维短路径及任意自定义转换保留。 |
| [`PointRepresentation::vectorize(const PointT &p, float* out)`](analysis/representation.md#pointrepresentationvectorizeconst-pointt-p-float-out) | [`common/include/pcl/point_representation.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_representation.h#L161) | 成批应用各维重标定系数 | 按维配对的 alpha 与输出可以同步加载并乘回。 |
| [`PointRepresentation::vectorize(const PointT &p, std::vector<float> &out)`](analysis/representation.md#pointrepresentationvectorizeconst-pointt-p-stdvectorfloat-out) | [`common/include/pcl/point_representation.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_representation.h#L170) | 成批应用各维重标定系数 | 按维配对的 alpha 与输出可以同步加载并乘回。 |
| [`DefaultPointRepresentation::copyToFloatArray`](analysis/representation.md#defaultpointrepresentationcopytofloatarray) | [`common/include/pcl/point_representation.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_representation.h#L506) | 将 BRISK 字节描述子分批扩宽为 float | BRISK 的字节描述子需逐个转成 float，能成组扩宽，区别于同型复制。 |
| [`PointXYZRGBtoXYZLAB`](analysis/color.md#pointxyzrgbtoxyzlab) | [`common/include/pcl/point_types_conversion.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L145) | 跨多点拆色并查双精度表换算 LAB | GICP6D 在装载时连续提供一批颜色，可复用通道查表和固定矩阵，按单点 LAB 输出逐个验证。 |
| [`PointCloudRGBtoI(const PointCloud<RGB>& in, PointCloud<Intensity>& out)`](analysis/color.md#pointcloudrgbtoiconst-pointcloudrgb-in-pointcloudintensity-out) | [`common/include/pcl/point_types_conversion.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L301) | 批量拆出 RGB 并计算亮度 | 三个通道使用固定的强度公式，可以跨点完成加权与窄化。 |
| [`PointCloudRGBtoI(const PointCloud<RGB>& in, PointCloud<Intensity8u>& out)`](analysis/color.md#pointcloudrgbtoiconst-pointcloudrgb-in-pointcloudintensity8u-out) | [`common/include/pcl/point_types_conversion.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L319) | 批量拆出 RGB 并计算亮度 | 三个通道使用固定的强度公式，可以跨点完成加权与窄化。 |
| [`PointCloudRGBtoI(const PointCloud<RGB>& in, PointCloud<Intensity32u>& out)`](analysis/color.md#pointcloudrgbtoiconst-pointcloudrgb-in-pointcloudintensity32u-out) | [`common/include/pcl/point_types_conversion.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L337) | 批量拆出 RGB 并计算亮度 | 三个通道使用固定的强度公式，可以跨点完成加权与窄化。 |
| [`PointCloudXYZRGBtoXYZHSV`](analysis/color.md#pointcloudxyzrgbtoxyzhsv) | [`common/include/pcl/point_types_conversion.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L355) | 按通道极值和色相区间成批换色 | 同一批像素可用掩码选择通道公式。 |
| [`PointCloudXYZHSVtoXYZRGB`](analysis/color.md#pointcloudxyzhsvtoxyzrgb) | [`common/include/pcl/point_types_conversion.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L373) | 按通道极值和色相区间成批换色 | 同一批像素可用掩码选择通道公式。 |
| [`PointCloudXYZRGBAtoXYZHSV`](analysis/color.md#pointcloudxyzrgbatoxyzhsv) | [`common/include/pcl/point_types_conversion.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L391) | 按通道极值和色相区间成批换色 | 同一批像素可用掩码选择通道公式。 |
| [`PointCloudXYZRGBtoXYZI`](analysis/color.md#pointcloudxyzrgbtoxyzi) | [`common/include/pcl/point_types_conversion.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L409) | 批量拆出 RGB 并计算亮度 | 三个通道使用固定的强度公式，可以跨点完成加权与窄化。 |
| [`PointCloudDepthAndRGBtoXYZRGBA`](analysis/color.md#pointclouddepthandrgbtoxyzrgba) | [`common/include/pcl/point_types_conversion.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L429) | 按像素行反投影并拼入颜色 | 深度和彩色图按对应坐标取值，内参可广播。 |
| [`RangeImage::getSurfaceInformation`](analysis/range.md#rangeimagegetsurfaceinformation) | [`common/include/pcl/range_image/impl/range_image.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/range_image/impl/range_image.hpp#L971) | 按窗口行计算有效邻点的距离并紧凑写表 | 窗口半径可调，逐行有效性判断及几何量独立，后续排序或求解不限制前段。 |
| [`RangeImage::getSquaredDistanceOfNthNeighbor`](analysis/range.md#rangeimagegetsquareddistanceofnthneighbor) | [`common/include/pcl/range_image/impl/range_image.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/range_image/impl/range_image.hpp#L1058) | 按窗口行计算有效邻点的距离并紧凑写表 | 窗口半径可调，逐行有效性判断及几何量独立，后续排序或求解不限制前段。 |
| [`RangeImage::getAverageViewPoint`](analysis/range.md#rangeimagegetaverageviewpoint) | [`common/include/pcl/range_image/impl/range_image.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/range_image/impl/range_image.hpp#L1132) | 同步验证视点的三个分量并归约 | 每个点提供一组视点坐标，三分量共用有效计数。 |
| [`traits::plus`](analysis/arrays.md#traitsplus) | [`common/include/pcl/register_point_struct.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L98) | 沿特征数组维度做算术更新 | 注册的数组字段会进入有 count 次迭代的算术重载，特征维度提供连续批次，单字段调用保留。 |
| [`traits::plusscalar`](analysis/arrays.md#traitsplusscalar) | [`common/include/pcl/register_point_struct.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L115) | 沿特征数组维度做算术更新 | 注册的数组字段会进入有 count 次迭代的算术重载，特征维度提供连续批次，单字段调用保留。 |
| [`traits::minus`](analysis/arrays.md#traitsminus) | [`common/include/pcl/register_point_struct.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L132) | 沿特征数组维度做算术更新 | 注册的数组字段会进入有 count 次迭代的算术重载，特征维度提供连续批次，单字段调用保留。 |
| [`traits::minusscalar`](analysis/arrays.md#traitsminusscalar) | [`common/include/pcl/register_point_struct.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L149) | 沿特征数组维度做算术更新 | 注册的数组字段会进入有 count 次迭代的算术重载，特征维度提供连续批次，单字段调用保留。 |
| [`traits::mulscalar`](analysis/arrays.md#traitsmulscalar) | [`common/include/pcl/register_point_struct.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L166) | 沿特征数组维度做算术更新 | 注册的数组字段会进入有 count 次迭代的算术重载，特征维度提供连续批次，单字段调用保留。 |
| [`traits::divscalar`](analysis/arrays.md#traitsdivscalar) | [`common/include/pcl/register_point_struct.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L183) | 沿特征数组维度做算术更新 | 注册的数组字段会进入有 count 次迭代的算术重载，特征维度提供连续批次，单字段调用保留。 |
| [`traits::divscalar2`](analysis/arrays.md#traitsdivscalar2) | [`common/include/pcl/register_point_struct.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L200) | 沿特征数组维度做算术更新 | 注册的数组字段会进入有 count 次迭代的算术重载，特征维度提供连续批次，单字段调用保留。 |
| [`PCLPointCloud2::concatenate`](analysis/layout.md#pclpointcloud2concatenate) | [`common/src/PCLPointCloud2.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/PCLPointCloud2.cpp#L48) | 对不同填充方式的点记录批量重排有效字段 | 字段偏移对整批记录固定，布局不同时可合并字段提取和交织写入，连续整块复制照旧。 |
| [`BearingAngleImage::generateBAImage`](analysis/range.md#bearingangleimagegeneratebaimage) | [`common/src/bearing_angle_image.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/bearing_angle_image.cpp#L88) | 跨列计算对角点对的三组模方与灰度打包 | 上下两行的错位读取固定，角度前后的代数与写回均能分批执行。 |
| [`getMinMax(PCLPointCloud2, field_name)`](analysis/bounds.md#getminmaxpclpointcloud2-field_name) | [`common/src/common.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/common.cpp#L47) | 成批读直方图分量并求两端极值 | 一段 float 可在一次加载后同时更新两个端点。 |
| [`getMeanStdDev`](analysis/norms.md#getmeanstddev) | [`common/src/common.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/common.cpp#L74) | 同批累加值与平方和 | 两路统计共享连续输入，可减少标量乘加。 |
| [`getRejectedQueryIndices`](analysis/layout.md#getrejectedqueryindices) | [`common/src/correspondence.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/correspondence.cpp#L45) | 按步长抽取筛选前后对应表的查询下标 | 后表为空时只提取前表，否则两组查询号都能按步长抽取，排序开关与集合差保留。 |
| [`FeatureHistogram::getMeanValue`](analysis/norms.md#featurehistogramgetmeanvalue) | [`common/src/feature_histogram.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/feature_histogram.cpp#L108) | 并行平滑相邻三箱并定位峰值 | 中间箱使用固定的三项权重，可同步求首个最大位置。 |
| [`FeatureHistogram::getVariance`](analysis/norms.md#featurehistogramgetvariance) | [`common/src/feature_histogram.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/feature_histogram.cpp#L145) | 并行累加每箱加权偏差 | 箱号可连续生成并与频数配对。 |
| [`GaussianKernel::convolveRows(PointCloud<float>)`](analysis/convolution.md#gaussiankernelconvolverowspointcloudfloat) | [`common/src/gaussian.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/gaussian.cpp#L134) | 对多个中心同步累计一维核乘积 | 每个核位置的系数可跨列广播，避免为每个中心重复控制内层循环。 |
| [`GaussianKernel::convolveCols(PointCloud<float>)`](analysis/convolution.md#gaussiankernelconvolvecolspointcloudfloat) | [`common/src/gaussian.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/gaussian.cpp#L176) | 对多个中心同步累计一维核乘积 | 每个核位置的系数可跨列广播，避免为每个中心重复控制内层循环。 |
| [`concatenateFields(PCLPointCloud2)`](analysis/layout.md#concatenatefieldspclpointcloud2) | [`common/src/io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/io.cpp#L68) | 按固定偏移在消息与目标布局间批量搬移字段 | 字段偏移对整批记录固定，布局不同时可合并字段提取和交织写入，连续整块复制照旧。 |
| [`getPointCloudAsEigen`](analysis/layout.md#getpointcloudaseigen) | [`common/src/io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/io.cpp#L213) | 按固定偏移在消息与目标布局间批量搬移字段 | 字段定位后每条记录执行相同的小块读写。 |
| [`getEigenAsPointCloud`](analysis/layout.md#geteigenaspointcloud) | [`common/src/io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/io.cpp#L255) | 按固定偏移在消息与目标布局间批量搬移字段 | 字段定位后每条记录执行相同的小块读写。 |
| [`copyPointCloud(PCLPointCloud2, Indices)`](analysis/layout.md#copypointcloudpclpointcloud2-indices) | [`common/src/io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/io.cpp#L302) | 按下标聚集定长点并连续写出 | 已给定下标次序，固定记录布局允许分块聚集后连续写出，先覆盖连续段，再量乱序代价。 |
| [`copyPointCloud(PCLPointCloud2, aligned_allocator)`](analysis/layout.md#copypointcloudpclpointcloud2-aligned_allocator) | [`common/src/io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/io.cpp#L325) | 按下标聚集定长点并连续写出 | 已给定下标次序，固定记录布局允许分块聚集后连续写出，先覆盖连续段，再量乱序代价。 |
| [`RangeImage::getRangesArray`](analysis/range.md#rangeimagegetrangesarray) | [`common/src/range_image.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L279) | 跨点读取距离字段并抽取、判别或归约 | 固定步长允许跳过其他点字段，减少逐点取值和条件分支。 |
| [`RangeImage::setUnseenToMaxRange`](analysis/range.md#rangeimagesetunseentomaxrange) | [`common/src/range_image.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L336) | 跨点读取距离字段并抽取、判别或归约 | 固定步长允许跳过其他点字段，减少逐点取值和条件分支。 |
| [`RangeImage::getHalfImage`](analysis/range.md#rangeimagegethalfimage) | [`common/src/range_image.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L345) | 跨目标像素并行选择源块代表点 | 各输出块的采样偏移规则一致。 |
| [`RangeImage::getSubImage`](analysis/range.md#rangeimagegetsubimage) | [`common/src/range_image.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L387) | 跨目标像素并行选择源块代表点 | 各输出块的采样偏移规则一致。 |
| [`RangeImage::getMinMaxRanges`](analysis/range.md#rangeimagegetminmaxranges) | [`common/src/range_image.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L432) | 跨点读取距离字段并抽取、判别或归约 | 固定步长允许跳过其他点字段，减少逐点取值和条件分支。 |
| [`RangeImage::extractFarRanges`](analysis/range.md#rangeimageextractfarranges) | [`common/src/range_image.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L805) | 用字段掩码提取远点并按序紧凑写入 | 字段定位完成后每点执行同样的解包和判别。 |
| [`RangeImage::getBlurredImageUsingIntegralImage`](analysis/range.md#rangeimagegetblurredimageusingintegralimage) | [`common/src/range_image.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L916) | 对相邻输出成批计算窗口范围均值 | 积分图四角或小窗口内的相对偏移固定。 |
| [`RangeImage::getBlurredImage`](analysis/range.md#rangeimagegetblurredimage) | [`common/src/range_image.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L962) | 对相邻输出成批计算窗口范围均值 | 窗口半径可调，逐行有效性判断及几何量独立，后续排序或求解不限制前段。 |
| [`RangeImagePlanar::setDisparityImage`](analysis/depth.md#rangeimageplanarsetdisparityimage) | [`common/src/range_image_planar.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image_planar.cpp#L53) | 跨列还原深度、坐标与量程 | 一行内纵坐标固定，横坐标可递增生成，乘法和开方可并行。 |
| [`RangeImagePlanar::setDepthImage(const float*)`](analysis/depth.md#rangeimageplanarsetdepthimageconst-float) | [`common/src/range_image_planar.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image_planar.cpp#L110) | 跨列还原深度、坐标与量程 | 一行内纵坐标固定，横坐标可递增生成，乘法和开方可并行。 |
| [`RangeImagePlanar::setDepthImage(const unsigned short*)`](analysis/depth.md#rangeimageplanarsetdepthimageconst-unsigned-short) | [`common/src/range_image_planar.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image_planar.cpp#L156) | 跨列还原深度、坐标与量程 | 一行内纵坐标固定，横坐标可递增生成，乘法和开方可并行。 |

## 定义归属

### `PolygonMesh::concatenate`

`common/include/pcl/PolygonMesh.h`

- 代表函数　[`static bool pcl::PolygonMesh::concatenate (pcl::PolygonMesh &mesh1, const pcl::PolygonMesh &mesh2)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/PolygonMesh.h#L29)
- 参数适配或转发，共用同一结果　[`static bool pcl::PolygonMesh::concatenate (const PolygonMesh &mesh1, const PolygonMesh &mesh2, PolygonMesh &mesh_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/PolygonMesh.h#L65)
- 参数适配或转发，共用同一结果　[`inline PolygonMesh& pcl::PolygonMesh::operator += (const PolygonMesh& rhs)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/PolygonMesh.h#L78)
- 参数适配或转发，共用同一结果　[`inline const PolygonMesh pcl::PolygonMesh::operator + (const PolygonMesh& rhs)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/PolygonMesh.h#L89)

`common/include/pcl/common/io.h`

- 参数适配或转发，共用同一结果　[`inline bool pcl::concatenate (const pcl::PolygonMesh &mesh1, const pcl::PolygonMesh &mesh2, pcl::PolygonMesh &mesh_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/io.h#L348)

### `computeMedian`

`common/include/pcl/common/common.h`

- 代表函数　[`template<typename IteratorT, typename Functor> inline auto pcl::computeMedian (IteratorT begin, IteratorT end, Functor f) noexcept -> std::invoke_result_t<Functor, decltype(*begin)> std::result_of_t<Functor(decltype(*begin))>`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/common.h#L284)
- 参数适配或转发，共用同一结果　[`template<typename IteratorT> inline auto pcl::computeMedian (IteratorT begin, IteratorT end) noexcept -> typename std::iterator_traits<IteratorT>::value_type`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/common.h#L308)

### `getMaxSegment(const PointCloud<PointT> &cloud, PointT &pmin, PointT &pmax)`

`common/include/pcl/common/distances.h`

- 代表函数　[`template <typename PointT> double inline pcl::getMaxSegment (const pcl::PointCloud<PointT> &cloud, PointT &pmin, PointT &pmax)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/distances.h#L105)

### `getMaxSegment(const PointCloud<PointT> &cloud, const Indices &indices, PointT &pmin, PointT &pmax)`

`common/include/pcl/common/distances.h`

- 代表函数　[`template <typename PointT> double inline pcl::getMaxSegment (const pcl::PointCloud<PointT> &cloud, const Indices &indices, PointT &pmin, PointT &pmax)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/distances.h#L145)

### `compute3DCentroid(cloud)`

`common/include/pcl/common/centroid.h`

- 参数适配或转发入口　[`template <typename PointT> inline unsigned int pcl::compute3DCentroid (const pcl::PointCloud<PointT> &cloud, Eigen::Vector4f &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L95)
- 参数适配或转发入口　[`template <typename PointT> inline unsigned int pcl::compute3DCentroid (const pcl::PointCloud<PointT> &cloud, Eigen::Vector4d &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L102)

`common/include/pcl/common/impl/centroid.hpp`

- 代表函数　[`template <typename PointT, typename Scalar> inline unsigned int pcl::compute3DCentroid (const pcl::PointCloud<PointT> &cloud, Eigen::Matrix<Scalar, 4, 1> &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L88)

### `compute3DCentroid(cloud, indices)`

`common/include/pcl/common/centroid.h`

- 参数适配或转发入口　[`template <typename PointT> inline unsigned int pcl::compute3DCentroid (const pcl::PointCloud<PointT> &cloud, const Indices &indices, Eigen::Vector4f &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L124)
- 参数适配或转发入口　[`template <typename PointT> inline unsigned int pcl::compute3DCentroid (const pcl::PointCloud<PointT> &cloud, const Indices &indices, Eigen::Vector4d &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L132)
- 参数适配或转发入口　[`template <typename PointT> inline unsigned int pcl::compute3DCentroid (const pcl::PointCloud<PointT> &cloud, const pcl::PointIndices &indices, Eigen::Vector4f &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L155)
- 参数适配或转发入口　[`template <typename PointT> inline unsigned int pcl::compute3DCentroid (const pcl::PointCloud<PointT> &cloud, const pcl::PointIndices &indices, Eigen::Vector4d &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L163)

`common/include/pcl/common/impl/centroid.hpp`

- 代表函数　[`template <typename PointT, typename Scalar> inline unsigned int pcl::compute3DCentroid (const pcl::PointCloud<PointT> &cloud, const Indices &indices, Eigen::Matrix<Scalar, 4, 1> &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L136)
- 参数适配或转发，共用同一结果　[`template <typename PointT, typename Scalar> inline unsigned int pcl::compute3DCentroid (const pcl::PointCloud<PointT> &cloud, const pcl::PointIndices &indices, Eigen::Matrix<Scalar, 4, 1> &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L182)

### `computeCovarianceMatrix(cloud, centroid)`

`common/include/pcl/common/centroid.h`

- 参数适配或转发入口　[`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const Eigen::Vector4f &centroid, Eigen::Matrix3f &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L189)
- 参数适配或转发入口　[`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const Eigen::Vector4d &centroid, Eigen::Matrix3d &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L197)
- 复用协方差并归一化　[`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrixNormalized (const pcl::PointCloud<PointT> &cloud, const Eigen::Vector4f &centroid, Eigen::Matrix3f &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L223)
- 复用协方差并归一化　[`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrixNormalized (const pcl::PointCloud<PointT> &cloud, const Eigen::Vector4d &centroid, Eigen::Matrix3d &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L231)

`common/include/pcl/common/impl/centroid.hpp`

- 代表函数　[`template <typename PointT, typename Scalar> inline unsigned pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const Eigen::Matrix<Scalar, 4, 1> &centroid, Eigen::Matrix<Scalar, 3, 3> &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L191)
- 复用协方差并归一化　[`template <typename PointT, typename Scalar> inline unsigned int pcl::computeCovarianceMatrixNormalized (const pcl::PointCloud<PointT> &cloud, const Eigen::Matrix<Scalar, 4, 1> &centroid, Eigen::Matrix<Scalar, 3, 3> &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L268)

### `computeCovarianceMatrix(cloud, indices, centroid)`

`common/include/pcl/common/centroid.h`

- 参数适配或转发入口　[`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const Indices &indices, const Eigen::Vector4f &centroid, Eigen::Matrix3f &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L258)
- 参数适配或转发入口　[`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const Indices &indices, const Eigen::Vector4d &centroid, Eigen::Matrix3d &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L267)
- 参数适配或转发入口　[`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const pcl::PointIndices &indices, const Eigen::Vector4f &centroid, Eigen::Matrix3f &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L295)
- 参数适配或转发入口　[`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const pcl::PointIndices &indices, const Eigen::Vector4d &centroid, Eigen::Matrix3d &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L304)
- 复用协方差并归一化　[`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrixNormalized (const pcl::PointCloud<PointT> &cloud, const Indices &indices, const Eigen::Vector4f &centroid, Eigen::Matrix3f &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L334)
- 复用协方差并归一化　[`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrixNormalized (const pcl::PointCloud<PointT> &cloud, const Indices &indices, const Eigen::Vector4d &centroid, Eigen::Matrix3d &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L343)
- 复用协方差并归一化　[`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrixNormalized (const pcl::PointCloud<PointT> &cloud, const pcl::PointIndices &indices, const Eigen::Vector4f &centroid, Eigen::Matrix3f &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L372)
- 复用协方差并归一化　[`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrixNormalized (const pcl::PointCloud<PointT> &cloud, const pcl::PointIndices &indices, const Eigen::Vector4d &centroid, Eigen::Matrix3d &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L381)

`common/include/pcl/common/impl/centroid.hpp`

- 代表函数　[`template <typename PointT, typename Scalar> inline unsigned int pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const Indices &indices, const Eigen::Matrix<Scalar, 4, 1> &centroid, Eigen::Matrix<Scalar, 3, 3> &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L280)
- 参数适配或转发，共用同一结果　[`template <typename PointT, typename Scalar> inline unsigned int pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const pcl::PointIndices &indices, const Eigen::Matrix<Scalar, 4, 1> &centroid, Eigen::Matrix<Scalar, 3, 3> &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L357)
- 复用协方差并归一化　[`template <typename PointT, typename Scalar> inline unsigned int pcl::computeCovarianceMatrixNormalized (const pcl::PointCloud<PointT> &cloud, const Indices &indices, const Eigen::Matrix<Scalar, 4, 1> &centroid, Eigen::Matrix<Scalar, 3, 3> &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L367)
- 复用协方差并归一化　[`template <typename PointT, typename Scalar> inline unsigned int pcl::computeCovarianceMatrixNormalized (const pcl::PointCloud<PointT> &cloud, const pcl::PointIndices &indices, const Eigen::Matrix<Scalar, 4, 1> &centroid, Eigen::Matrix<Scalar, 3, 3> &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L381)

### `computeCovarianceMatrix(cloud)`

`common/include/pcl/common/centroid.h`

- 参数适配或转发入口　[`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, Eigen::Matrix3f &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L512)
- 参数适配或转发入口　[`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, Eigen::Matrix3d &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L519)

`common/include/pcl/common/impl/centroid.hpp`

- 代表函数　[`template <typename PointT, typename Scalar> inline unsigned int pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, Eigen::Matrix<Scalar, 3, 3> &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L391)

### `computeCovarianceMatrix(cloud, indices)`

`common/include/pcl/common/centroid.h`

- 参数适配或转发入口　[`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const Indices &indices, Eigen::Matrix3f &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L543)
- 参数适配或转发入口　[`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const Indices &indices, Eigen::Matrix3d &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L551)
- 参数适配或转发入口　[`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const pcl::PointIndices &indices, Eigen::Matrix3f &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L576)
- 参数适配或转发入口　[`template <typename PointT> inline unsigned int pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const pcl::PointIndices &indices, Eigen::Matrix3d &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L584)

`common/include/pcl/common/impl/centroid.hpp`

- 代表函数　[`template <typename PointT, typename Scalar> inline unsigned int pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const Indices &indices, Eigen::Matrix<Scalar, 3, 3> &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L445)
- 参数适配或转发，共用同一结果　[`template <typename PointT, typename Scalar> inline unsigned int pcl::computeCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const pcl::PointIndices &indices, Eigen::Matrix<Scalar, 3, 3> &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L499)

### `computeMeanAndCovarianceMatrix(cloud)`

`common/include/pcl/common/centroid.h`

- 参数适配或转发入口　[`template <typename PointT> inline unsigned int pcl::computeMeanAndCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, Eigen::Matrix3f &covariance_matrix, Eigen::Vector4f &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L407)
- 参数适配或转发入口　[`template <typename PointT> inline unsigned int pcl::computeMeanAndCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, Eigen::Matrix3d &covariance_matrix, Eigen::Vector4d &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L415)

`common/include/pcl/common/impl/centroid.hpp`

- 代表函数　[`template <typename PointT, typename Scalar> inline unsigned int pcl::computeMeanAndCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, Eigen::Matrix<Scalar, 3, 3> &covariance_matrix, Eigen::Matrix<Scalar, 4, 1> &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L508)

### `computeMeanAndCovarianceMatrix(cloud, indices)`

`common/include/pcl/common/centroid.h`

- 参数适配或转发入口　[`template <typename PointT> inline unsigned int pcl::computeMeanAndCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const Indices &indices, Eigen::Matrix3f &covariance_matrix, Eigen::Vector4f &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L442)
- 参数适配或转发入口　[`template <typename PointT> inline unsigned int pcl::computeMeanAndCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const Indices &indices, Eigen::Matrix3d &covariance_matrix, Eigen::Vector4d &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L451)
- 参数适配或转发入口　[`template <typename PointT> inline unsigned int pcl::computeMeanAndCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const pcl::PointIndices &indices, Eigen::Matrix3f &covariance_matrix, Eigen::Vector4f &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L479)
- 参数适配或转发入口　[`template <typename PointT> inline unsigned int pcl::computeMeanAndCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const pcl::PointIndices &indices, Eigen::Matrix3d &covariance_matrix, Eigen::Vector4d &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L488)

`common/include/pcl/common/impl/centroid.hpp`

- 代表函数　[`template <typename PointT, typename Scalar> inline unsigned int pcl::computeMeanAndCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const Indices &indices, Eigen::Matrix<Scalar, 3, 3> &covariance_matrix, Eigen::Matrix<Scalar, 4, 1> &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L580)
- 参数适配或转发，共用同一结果　[`template <typename PointT, typename Scalar> inline unsigned int pcl::computeMeanAndCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, const pcl::PointIndices &indices, Eigen::Matrix<Scalar, 3, 3> &covariance_matrix, Eigen::Matrix<Scalar, 4, 1> &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L653)

### `computeCentroidAndOBB(cloud)`

`common/include/pcl/common/impl/centroid.hpp`

- 代表函数　[`template <typename PointT, typename Scalar> inline unsigned int pcl::computeCentroidAndOBB (const pcl::PointCloud<PointT> &cloud, Eigen::Matrix<Scalar, 3, 1> &centroid, Eigen::Matrix<Scalar, 3, 1> &obb_center, Eigen::Matrix<Scalar, 3, 1> &obb_dimensions, Eigen::Matrix<Scalar, 3, 3> &obb_rotational_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L662)

### `computeCentroidAndOBB(cloud, indices)`

`common/include/pcl/common/impl/centroid.hpp`

- 代表函数　[`template <typename PointT, typename Scalar> inline unsigned int pcl::computeCentroidAndOBB (const pcl::PointCloud<PointT> &cloud, const Indices &indices, Eigen::Matrix<Scalar, 3, 1> &centroid, Eigen::Matrix<Scalar, 3, 1> &obb_center, Eigen::Matrix<Scalar, 3, 1> &obb_dimensions, Eigen::Matrix<Scalar, 3, 3> &obb_rotational_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L795)

### `demeanPointCloud(cloud, PointCloud)`

`common/include/pcl/common/impl/centroid.hpp`

- 代表函数　[`template <typename PointT, typename Scalar> void pcl::demeanPointCloud (const pcl::PointCloud<PointT> &cloud_in, const Eigen::Matrix<Scalar, 4, 1> &centroid, pcl::PointCloud<PointT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L965)

### `demeanPointCloud(cloud, indices, PointCloud)`

`common/include/pcl/common/centroid.h`

- 参数适配或转发入口　[`template <typename PointT> void pcl::demeanPointCloud (const pcl::PointCloud<PointT> &cloud_in, const Indices &indices, const Eigen::Vector4f &centroid, pcl::PointCloud<PointT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L718)
- 参数适配或转发入口　[`template <typename PointT> void pcl::demeanPointCloud (const pcl::PointCloud<PointT> &cloud_in, const Indices &indices, const Eigen::Vector4d &centroid, pcl::PointCloud<PointT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L727)
- 参数适配或转发入口　[`template <typename PointT> void pcl::demeanPointCloud (const pcl::PointCloud<PointT> &cloud_in, const pcl::PointIndices& indices, const Eigen::Vector4f &centroid, pcl::PointCloud<PointT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L749)
- 参数适配或转发入口　[`template <typename PointT> void pcl::demeanPointCloud (const pcl::PointCloud<PointT> &cloud_in, const pcl::PointIndices& indices, const Eigen::Vector4d &centroid, pcl::PointCloud<PointT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L758)

`common/include/pcl/common/impl/centroid.hpp`

- 代表函数　[`template <typename PointT, typename Scalar> void pcl::demeanPointCloud (const pcl::PointCloud<PointT> &cloud_in, const Indices &indices, const Eigen::Matrix<Scalar, 4, 1> &centroid, pcl::PointCloud<PointT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L982)
- 参数适配或转发，共用同一结果　[`template <typename PointT, typename Scalar> void pcl::demeanPointCloud (const pcl::PointCloud<PointT> &cloud_in, const pcl::PointIndices& indices, const Eigen::Matrix<Scalar, 4, 1> &centroid, pcl::PointCloud<PointT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L1012)

### `demeanPointCloud(cloud, Matrix)`

`common/include/pcl/common/centroid.h`

- 参数适配或转发入口　[`template <typename PointT> void pcl::demeanPointCloud (const pcl::PointCloud<PointT> &cloud_in, const Eigen::Vector4f &centroid, Eigen::MatrixXf &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L813)
- 参数适配或转发入口　[`template <typename PointT> void pcl::demeanPointCloud (const pcl::PointCloud<PointT> &cloud_in, const Eigen::Vector4d &centroid, Eigen::MatrixXd &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L821)

`common/include/pcl/common/impl/centroid.hpp`

- 代表函数　[`template <typename PointT, typename Scalar> void pcl::demeanPointCloud (const pcl::PointCloud<PointT> &cloud_in, const Eigen::Matrix<Scalar, 4, 1> &centroid, Eigen::Matrix<Scalar, Eigen::Dynamic, Eigen::Dynamic> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L1053)

### `demeanPointCloud(cloud, indices, Matrix)`

`common/include/pcl/common/centroid.h`

- 参数适配或转发入口　[`template <typename PointT> void pcl::demeanPointCloud (const pcl::PointCloud<PointT> &cloud_in, const Indices &indices, const Eigen::Vector4f &centroid, Eigen::MatrixXf &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L844)
- 参数适配或转发入口　[`template <typename PointT> void pcl::demeanPointCloud (const pcl::PointCloud<PointT> &cloud_in, const Indices &indices, const Eigen::Vector4d &centroid, Eigen::MatrixXd &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L853)
- 参数适配或转发入口　[`template <typename PointT> void pcl::demeanPointCloud (const pcl::PointCloud<PointT> &cloud_in, const pcl::PointIndices& indices, const Eigen::Vector4f &centroid, Eigen::MatrixXf &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L877)
- 参数适配或转发入口　[`template <typename PointT> void pcl::demeanPointCloud (const pcl::PointCloud<PointT> &cloud_in, const pcl::PointIndices& indices, const Eigen::Vector4d &centroid, Eigen::MatrixXd &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L886)

`common/include/pcl/common/impl/centroid.hpp`

- 代表函数　[`template <typename PointT, typename Scalar> void pcl::demeanPointCloud (const pcl::PointCloud<PointT> &cloud_in, const Indices &indices, const Eigen::Matrix<Scalar, 4, 1> &centroid, Eigen::Matrix<Scalar, Eigen::Dynamic, Eigen::Dynamic> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L1076)
- 参数适配或转发，共用同一结果　[`template <typename PointT, typename Scalar> void pcl::demeanPointCloud (const pcl::PointCloud<PointT> &cloud_in, const pcl::PointIndices &indices, const Eigen::Matrix<Scalar, 4, 1> &centroid, Eigen::Matrix<Scalar, Eigen::Dynamic, Eigen::Dynamic> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L1100)

### `computeNDCentroid(cloud)`

`common/include/pcl/common/impl/centroid.hpp`

- 代表函数　[`template <typename PointT, typename Scalar> inline void pcl::computeNDCentroid (const pcl::PointCloud<PointT> &cloud, Eigen::Matrix<Scalar, Eigen::Dynamic, 1> &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L1110)

### `computeNDCentroid(cloud, indices)`

`common/include/pcl/common/impl/centroid.hpp`

- 代表函数　[`template <typename PointT, typename Scalar> inline void pcl::computeNDCentroid (const pcl::PointCloud<PointT> &cloud, const Indices &indices, Eigen::Matrix<Scalar, Eigen::Dynamic, 1> &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L1132)
- 参数适配或转发，共用同一结果　[`template <typename PointT, typename Scalar> inline void pcl::computeNDCentroid (const pcl::PointCloud<PointT> &cloud, const pcl::PointIndices &indices, Eigen::Matrix<Scalar, Eigen::Dynamic, 1> &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L1155)

### `computeCentroid(const PointCloud<PointInT>& cloud, PointOutT& centroid)`

`common/include/pcl/common/impl/centroid.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT> std::size_t pcl::computeCentroid (const pcl::PointCloud<PointInT>& cloud, PointOutT& centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L1186)

### `computeCentroid(const PointCloud<PointInT>& cloud, const Indices& indices, PointOutT& centroid)`

`common/include/pcl/common/impl/centroid.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT> std::size_t pcl::computeCentroid (const pcl::PointCloud<PointInT>& cloud, const Indices& indices, PointOutT& centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L1205)

### `getAngle3D(Vector4f)`

`common/include/pcl/common/impl/common.hpp`

- 代表函数　[`inline double pcl::getAngle3D (const Eigen::Vector4f &v1, const Eigen::Vector4f &v2, const bool in_degree)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L46)
- x86 向量参考　[`inline __m128 pcl::acos_SSE (const __m128 &x)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L71)
- x86 向量参考　[`inline __m128 pcl::getAcuteAngle3DSSE (const __m128 &x1, const __m128 &y1, const __m128 &z1, const __m128 &x2, const __m128 &y2, const __m128 &z2)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L93)
- x86 向量参考　[`inline __m256 pcl::acos_AVX (const __m256 &x)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L104)
- x86 向量参考　[`inline __m256 pcl::getAcuteAngle3DAVX (const __m256 &x1, const __m256 &y1, const __m256 &z1, const __m256 &x2, const __m256 &y2, const __m256 &z2)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L112)

### `getAngle3D(Vector3f)`

`common/include/pcl/common/impl/common.hpp`

- 代表函数　[`inline double pcl::getAngle3D (const Eigen::Vector3f &v1, const Eigen::Vector3f &v2, const bool in_degree)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L58)

### `getMeanStd`

`common/include/pcl/common/impl/common.hpp`

- 代表函数　[`inline void pcl::getMeanStd (const std::vector<float> &values, double &mean, double &stddev)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L123)

### `getPointsInBox`

`common/include/pcl/common/impl/common.hpp`

- 代表函数　[`template <typename PointT> inline void pcl::getPointsInBox (const pcl::PointCloud<PointT> &cloud, Eigen::Vector4f &min_pt, Eigen::Vector4f &max_pt, Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L153)

### `getMaxDistance(cloud)`

`common/include/pcl/common/impl/common.hpp`

- 代表函数　[`template<typename PointT> inline void pcl::getMaxDistance (const pcl::PointCloud<PointT> &cloud, const Eigen::Vector4f &pivot_pt, Eigen::Vector4f &max_pt)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L196)

### `getMaxDistance(cloud, indices)`

`common/include/pcl/common/impl/common.hpp`

- 代表函数　[`template<typename PointT> inline void pcl::getMaxDistance (const pcl::PointCloud<PointT> &cloud, const Indices &indices, const Eigen::Vector4f &pivot_pt, Eigen::Vector4f &max_pt)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L243)

### `getMinMax3D(cloud)`

`common/include/pcl/common/impl/common.hpp`

- 参数适配或转发，共用同一结果　[`template <typename PointT> inline void pcl::getMinMax3D (const pcl::PointCloud<PointT> &cloud, PointT &min_pt, PointT &max_pt)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L294)
- 代表函数　[`template <typename PointT> inline void pcl::getMinMax3D (const pcl::PointCloud<PointT> &cloud, Eigen::Vector4f &min_pt, Eigen::Vector4f &max_pt)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L304)

### `getMinMax3D(cloud, indices)`

`common/include/pcl/common/impl/common.hpp`

- 参数适配或转发，共用同一结果　[`template <typename PointT> inline void pcl::getMinMax3D (const pcl::PointCloud<PointT> &cloud, const pcl::PointIndices &indices, Eigen::Vector4f &min_pt, Eigen::Vector4f &max_pt)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L339)
- 代表函数　[`template <typename PointT> inline void pcl::getMinMax3D (const pcl::PointCloud<PointT> &cloud, const Indices &indices, Eigen::Vector4f &min_pt, Eigen::Vector4f &max_pt)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L347)

### `getMinMax(histogram, len)`

`common/include/pcl/common/impl/common.hpp`

- 代表函数　[`template <typename PointT> inline void pcl::getMinMax (const PointT &histogram, int len, float &min_p, float &max_p)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L399)

### `calculatePolygonArea`

`common/include/pcl/common/impl/common.hpp`

- 代表函数　[`template <typename PointT> inline float pcl::calculatePolygonArea (const pcl::PointCloud<PointT> &polygon)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/common.hpp#L413)

### `detail::copyPointCloudMemcpy`

`common/include/pcl/common/impl/io.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT> void pcl::detail::copyPointCloudMemcpy (const pcl::PointCloud<PointInT> &cloud_in, pcl::PointCloud<PointOutT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/io.hpp#L261)
- 整云分流或同型复制　[`template <typename PointT> void pcl::detail::copyPointCloudMemcpy (const pcl::PointCloud<PointT> &cloud_in, pcl::PointCloud<PointT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/io.hpp#L271)
- 整云分流或同型复制　[`template <typename PointInT, typename PointOutT> void pcl::copyPointCloud (const pcl::PointCloud<PointInT> &cloud_in, pcl::PointCloud<PointOutT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/io.hpp#L281)

### `copyPointCloud(PointT, indices, PointT)`

`common/include/pcl/common/impl/io.hpp`

- 代表函数　[`template <typename PointT, typename IndicesVectorAllocator> void pcl::copyPointCloud (const pcl::PointCloud<PointT> &cloud_in, const IndicesAllocator< IndicesVectorAllocator> &indices, pcl::PointCloud<PointT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/io.hpp#L299)
- 参数适配或转发，共用同一结果　[`template <typename PointT> void pcl::copyPointCloud (const pcl::PointCloud<PointT> &cloud_in, const pcl::PointIndices &indices, pcl::PointCloud<PointT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/io.hpp#L347)

### `copyPointCloud(PointInT, indices, PointOutT)`

`common/include/pcl/common/impl/io.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT, typename IndicesVectorAllocator> void pcl::copyPointCloud (const pcl::PointCloud<PointInT> &cloud_in, const IndicesAllocator< IndicesVectorAllocator> &indices, pcl::PointCloud<PointOutT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/io.hpp#L327)
- 参数适配或转发，共用同一结果　[`template <typename PointInT, typename PointOutT> void pcl::copyPointCloud (const pcl::PointCloud<PointInT> &cloud_in, const pcl::PointIndices &indices, pcl::PointCloud<PointOutT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/io.hpp#L356)

### `copyPointCloud(PointT, vector<PointIndices>, PointT)`

`common/include/pcl/common/impl/io.hpp`

- 代表函数　[`template <typename PointT> void pcl::copyPointCloud (const pcl::PointCloud<PointT> &cloud_in, const std::vector<pcl::PointIndices> &indices, pcl::PointCloud<PointT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/io.hpp#L365)

### `copyPointCloud(PointInT, vector<PointIndices>, PointOutT)`

`common/include/pcl/common/impl/io.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT> void pcl::copyPointCloud (const pcl::PointCloud<PointInT> &cloud_in, const std::vector<pcl::PointIndices> &indices, pcl::PointCloud<PointOutT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/io.hpp#L404)

### `concatenateFields(PointCloud)`

`common/include/pcl/common/impl/io.hpp`

- 代表函数　[`template <typename PointIn1T, typename PointIn2T, typename PointOutT> void pcl::concatenateFields (const pcl::PointCloud<PointIn1T> &cloud1_in, const pcl::PointCloud<PointIn2T> &cloud2_in, pcl::PointCloud<PointOutT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/io.hpp#L442)

### `L1_Norm`

`common/include/pcl/common/impl/norms.hpp`

- 代表函数　[`template <typename FloatVectorT> inline float pcl::L1_Norm (FloatVectorT a, FloatVectorT b, int dim)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L87)

### `L2_Norm_SQR`

`common/include/pcl/common/impl/norms.hpp`

- 代表函数　[`template <typename FloatVectorT> inline float pcl::L2_Norm_SQR (FloatVectorT a, FloatVectorT b, int dim)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L97)
- 平方和的开方入口　[`template <typename FloatVectorT> inline float pcl::L2_Norm (FloatVectorT a, FloatVectorT b, int dim)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L110)

### `Linf_Norm`

`common/include/pcl/common/impl/norms.hpp`

- 代表函数　[`template <typename FloatVectorT> inline float pcl::Linf_Norm (FloatVectorT a, FloatVectorT b, int dim)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L117)

### `JM_Norm`

`common/include/pcl/common/impl/norms.hpp`

- 代表函数　[`template <typename FloatVectorT> inline float pcl::JM_Norm (FloatVectorT a, FloatVectorT b, int dim)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L127)

### `B_Norm`

`common/include/pcl/common/impl/norms.hpp`

- 代表函数　[`template <typename FloatVectorT> inline float pcl::B_Norm (FloatVectorT a, FloatVectorT b, int dim)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L139)

### `Sublinear_Norm`

`common/include/pcl/common/impl/norms.hpp`

- 代表函数　[`template <typename FloatVectorT> inline float pcl::Sublinear_Norm (FloatVectorT a, FloatVectorT b, int dim)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L156)

### `CS_Norm`

`common/include/pcl/common/impl/norms.hpp`

- 代表函数　[`template <typename FloatVectorT> inline float pcl::CS_Norm (FloatVectorT a, FloatVectorT b, int dim)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L168)

### `PF_Norm`

`common/include/pcl/common/impl/norms.hpp`

- 代表函数　[`template <typename FloatVectorT> inline float pcl::PF_Norm (FloatVectorT a, FloatVectorT b, int dim, float P1, float P2)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L196)

### `K_Norm`

`common/include/pcl/common/impl/norms.hpp`

- 代表函数　[`template <typename FloatVectorT> inline float pcl::K_Norm (FloatVectorT a, FloatVectorT b, int dim, float P1, float P2)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L207)

### `HIK_Norm`

`common/include/pcl/common/impl/norms.hpp`

- 代表函数　[`template <typename FloatVectorT> inline float pcl::HIK_Norm(FloatVectorT a, FloatVectorT b, int dim)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L232)

### `PCA::project`

`common/include/pcl/common/impl/pca.hpp`

- 共用的逐项计算或适配　[`template<typename PointT> inline void pcl::PCA<PointT>::project (const PointT& input, PointT& projection)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/pca.hpp#L165)
- 代表函数　[`template<typename PointT> inline void pcl::PCA<PointT>::project (const PointCloud& input, PointCloud& projection)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/pca.hpp#L178)

### `PCA::reconstruct`

`common/include/pcl/common/impl/pca.hpp`

- 共用的逐项计算或适配　[`template<typename PointT> inline void pcl::PCA<PointT>::reconstruct (const PointT& projection, PointT& input)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/pca.hpp#L207)
- 代表函数　[`template<typename PointT> inline void pcl::PCA<PointT>::reconstruct (const PointCloud& projection, PointCloud& input)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/pca.hpp#L220)

### `PolynomialCalculationsT::bivariatePolynomialApproximation`

`common/include/pcl/common/impl/polynomial_calculations.hpp`

- 代表函数　[`template<typename real> inline bool pcl::PolynomialCalculationsT<real>::bivariatePolynomialApproximation ( std::vector<Eigen::Matrix<real, 3, 1>, Eigen::aligned_allocator<Eigen::Matrix<real, 3, 1> > >& samplePoints, unsigned int polynomial_degree, pcl::BivariatePolynomialT<real>& ret) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/polynomial_calculations.hpp#L407)

### `estimateProjectionMatrix`

`common/include/pcl/common/impl/projection_matrix.hpp`

- 代表函数　[`template <typename PointT> double pcl::estimateProjectionMatrix ( typename pcl::PointCloud<PointT>::ConstPtr cloud, Eigen::Matrix<float, 3, 4, Eigen::RowMajor>& projection_matrix, const Indices& indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/projection_matrix.hpp#L82)

### `transformPointCloud(cloud, Matrix4)`

`common/include/pcl/common/impl/transforms.hpp`

- 代表函数　[`template <typename PointT, typename Scalar> void pcl::transformPointCloud (const pcl::PointCloud<PointT> &cloud_in, pcl::PointCloud<PointT> &cloud_out, const Eigen::Matrix<Scalar, 4, 4> &transform, bool copy_all_fields)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/transforms.hpp#L220)
- 参数适配或转发，共用同一结果　[`template <typename PointT, typename Scalar> inline void pcl::transformPointCloud (const pcl::PointCloud<PointT> &cloud_in, pcl::PointCloud<PointT> &cloud_out, const Eigen::Matrix<Scalar, 3, 1> &offset, const Eigen::Quaternion<Scalar> &rotation, bool copy_all_fields)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/transforms.hpp#L445)

`common/include/pcl/common/transforms.h`

- 参数适配或转发，共用同一结果　[`template <typename PointT, typename Scalar> void pcl::transformPointCloud (const pcl::PointCloud<PointT> &cloud_in, pcl::PointCloud<PointT> &cloud_out, const Eigen::Transform<Scalar, 3, Eigen::Affine> &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L58)
- 参数适配或转发，共用同一结果　[`template <typename PointT> void pcl::transformPointCloud (const pcl::PointCloud<PointT> &cloud_in, pcl::PointCloud<PointT> &cloud_out, const Eigen::Affine3f &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L67)
- 参数适配或转发，共用同一结果　[`template <typename PointT> void pcl::transformPointCloud (const pcl::PointCloud<PointT> &cloud_in, pcl::PointCloud<PointT> &cloud_out, const Eigen::Matrix4f &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L235)
- 参数适配或转发，共用同一结果　[`template <typename PointT> inline void pcl::transformPointCloud (const pcl::PointCloud<PointT> &cloud_in, pcl::PointCloud<PointT> &cloud_out, const Eigen::Vector3f &offset, const Eigen::Quaternionf &rotation, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L402)

### `transformPointCloud(cloud, indices, Matrix4)`

`common/include/pcl/common/impl/transforms.hpp`

- 代表函数　[`template <typename PointT, typename Scalar> void pcl::transformPointCloud (const pcl::PointCloud<PointT> &cloud_in, const Indices &indices, pcl::PointCloud<PointT> &cloud_out, const Eigen::Matrix<Scalar, 4, 4> &transform, bool copy_all_fields)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/transforms.hpp#L262)

`common/include/pcl/common/transforms.h`

- 参数适配或转发，共用同一结果　[`template <typename PointT, typename Scalar> void pcl::transformPointCloud (const pcl::PointCloud<PointT> &cloud_in, const Indices &indices, pcl::PointCloud<PointT> &cloud_out, const Eigen::Transform<Scalar, 3, Eigen::Affine> &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L85)
- 参数适配或转发，共用同一结果　[`template <typename PointT> void pcl::transformPointCloud (const pcl::PointCloud<PointT> &cloud_in, const Indices &indices, pcl::PointCloud<PointT> &cloud_out, const Eigen::Affine3f &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L95)
- 参数适配或转发，共用同一结果　[`template <typename PointT, typename Scalar> void pcl::transformPointCloud (const pcl::PointCloud<PointT> &cloud_in, const pcl::PointIndices &indices, pcl::PointCloud<PointT> &cloud_out, const Eigen::Transform<Scalar, 3, Eigen::Affine> &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L114)
- 参数适配或转发，共用同一结果　[`template <typename PointT> void pcl::transformPointCloud (const pcl::PointCloud<PointT> &cloud_in, const pcl::PointIndices &indices, pcl::PointCloud<PointT> &cloud_out, const Eigen::Affine3f &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L124)
- 参数适配或转发，共用同一结果　[`template <typename PointT> void pcl::transformPointCloud (const pcl::PointCloud<PointT> &cloud_in, const Indices &indices, pcl::PointCloud<PointT> &cloud_out, const Eigen::Matrix4f &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L260)
- 参数适配或转发，共用同一结果　[`template <typename PointT, typename Scalar> void pcl::transformPointCloud (const pcl::PointCloud<PointT> &cloud_in, const pcl::PointIndices &indices, pcl::PointCloud<PointT> &cloud_out, const Eigen::Matrix<Scalar, 4, 4> &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L279)
- 参数适配或转发，共用同一结果　[`template <typename PointT> void pcl::transformPointCloud (const pcl::PointCloud<PointT> &cloud_in, const pcl::PointIndices &indices, pcl::PointCloud<PointT> &cloud_out, const Eigen::Matrix4f &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L289)

### `transformPointCloud(PointXY, Affine2f)`

`common/include/pcl/common/impl/transforms.hpp`

- 代表函数　[`inline void pcl::transformPointCloud(const pcl::PointCloud<pcl::PointXY> &cloud_in, pcl::PointCloud<pcl::PointXY> &cloud_out, const Eigen::Affine2f &transform, bool copy_all_fields)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/transforms.hpp#L309)

### `transformPointCloudWithNormals(cloud, Matrix4)`

`common/include/pcl/common/impl/transforms.hpp`

- 代表函数　[`template <typename PointT, typename Scalar> void pcl::transformPointCloudWithNormals (const pcl::PointCloud<PointT> &cloud_in, pcl::PointCloud<PointT> &cloud_out, const Eigen::Matrix<Scalar, 4, 4> &transform, bool copy_all_fields)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/transforms.hpp#L348)
- 参数适配或转发，共用同一结果　[`template <typename PointT, typename Scalar> inline void pcl::transformPointCloudWithNormals (const pcl::PointCloud<PointT> &cloud_in, pcl::PointCloud<PointT> &cloud_out, const Eigen::Matrix<Scalar, 3, 1> &offset, const Eigen::Quaternion<Scalar> &rotation, bool copy_all_fields)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/transforms.hpp#L459)

`common/include/pcl/common/transforms.h`

- 参数适配或转发，共用同一结果　[`template <typename PointT, typename Scalar> void pcl::transformPointCloudWithNormals (const pcl::PointCloud<PointT> &cloud_in, pcl::PointCloud<PointT> &cloud_out, const Eigen::Transform<Scalar, 3, Eigen::Affine> &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L143)
- 参数适配或转发，共用同一结果　[`template <typename PointT> void pcl::transformPointCloudWithNormals (const pcl::PointCloud<PointT> &cloud_in, pcl::PointCloud<PointT> &cloud_out, const Eigen::Affine3f &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L152)
- 参数适配或转发，共用同一结果　[`template <typename PointT> void pcl::transformPointCloudWithNormals (const pcl::PointCloud<PointT> &cloud_in, pcl::PointCloud<PointT> &cloud_out, const Eigen::Matrix4f &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L316)
- 参数适配或转发，共用同一结果　[`template <typename PointT> void pcl::transformPointCloudWithNormals (const pcl::PointCloud<PointT> &cloud_in, pcl::PointCloud<PointT> &cloud_out, const Eigen::Vector3f &offset, const Eigen::Quaternionf &rotation, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L429)

### `transformPointCloudWithNormals(cloud, indices, Matrix4)`

`common/include/pcl/common/impl/transforms.hpp`

- 代表函数　[`template <typename PointT, typename Scalar> void pcl::transformPointCloudWithNormals (const pcl::PointCloud<PointT> &cloud_in, const Indices &indices, pcl::PointCloud<PointT> &cloud_out, const Eigen::Matrix<Scalar, 4, 4> &transform, bool copy_all_fields)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/transforms.hpp#L394)

`common/include/pcl/common/transforms.h`

- 参数适配或转发，共用同一结果　[`template <typename PointT, typename Scalar> void pcl::transformPointCloudWithNormals (const pcl::PointCloud<PointT> &cloud_in, const Indices &indices, pcl::PointCloud<PointT> &cloud_out, const Eigen::Transform<Scalar, 3, Eigen::Affine> &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L170)
- 参数适配或转发，共用同一结果　[`template <typename PointT> void pcl::transformPointCloudWithNormals (const pcl::PointCloud<PointT> &cloud_in, const Indices &indices, pcl::PointCloud<PointT> &cloud_out, const Eigen::Affine3f &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L180)
- 参数适配或转发，共用同一结果　[`template <typename PointT, typename Scalar> void pcl::transformPointCloudWithNormals (const pcl::PointCloud<PointT> &cloud_in, const pcl::PointIndices &indices, pcl::PointCloud<PointT> &cloud_out, const Eigen::Transform<Scalar, 3, Eigen::Affine> &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L199)
- 参数适配或转发，共用同一结果　[`template <typename PointT> void pcl::transformPointCloudWithNormals (const pcl::PointCloud<PointT> &cloud_in, const pcl::PointIndices &indices, pcl::PointCloud<PointT> &cloud_out, const Eigen::Affine3f &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L210)
- 参数适配或转发，共用同一结果　[`template <typename PointT> void pcl::transformPointCloudWithNormals (const pcl::PointCloud<PointT> &cloud_in, const Indices &indices, pcl::PointCloud<PointT> &cloud_out, const Eigen::Matrix4f &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L344)
- 参数适配或转发，共用同一结果　[`template <typename PointT, typename Scalar> void pcl::transformPointCloudWithNormals (const pcl::PointCloud<PointT> &cloud_in, const pcl::PointIndices &indices, pcl::PointCloud<PointT> &cloud_out, const Eigen::Matrix<Scalar, 4, 4> &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L365)
- 参数适配或转发，共用同一结果　[`template <typename PointT> void pcl::transformPointCloudWithNormals (const pcl::PointCloud<PointT> &cloud_in, const pcl::PointIndices &indices, pcl::PointCloud<PointT> &cloud_out, const Eigen::Matrix4f &transform, bool copy_all_fields = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/transforms.h#L376)

### `detail::FieldCaster::operator ()`

`common/include/pcl/conversions.h`

- 代表函数　[`template<typename Tag> void pcl::detail::FieldCaster::operator () ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/conversions.h#L129)

### `fromPCLPointCloud2`

`common/include/pcl/conversions.h`

- 代表函数　[`template <typename PointT> void pcl::fromPCLPointCloud2 (const pcl::PCLPointCloud2& msg, pcl::PointCloud<PointT>& cloud, const MsgFieldMap& field_map, const std::uint8_t* msg_data)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/conversions.h#L228)
- 参数适配或转发，共用同一结果　[`template <typename PointT> void pcl::fromPCLPointCloud2 (const pcl::PCLPointCloud2& msg, pcl::PointCloud<PointT>& cloud, const MsgFieldMap& field_map)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/conversions.h#L308)
- 参数适配或转发，共用同一结果　[`template<typename PointT> void pcl::fromPCLPointCloud2 (const pcl::PCLPointCloud2& msg, pcl::PointCloud<PointT>& cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/conversions.h#L319)

### `toPCLPointCloud2(const PointCloud<PointT>& cloud, PCLPointCloud2& msg, bool padding)`

`common/include/pcl/conversions.h`

- 代表函数　[`template<typename PointT> void pcl::toPCLPointCloud2 (const pcl::PointCloud<PointT>& cloud, pcl::PCLPointCloud2& msg, bool padding)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/conversions.h#L371)
- 参数适配或转发，共用同一结果　[`template<typename PointT> void pcl::toPCLPointCloud2 (const pcl::PointCloud<PointT>& cloud, pcl::PCLPointCloud2& msg)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/conversions.h#L429)

### `toPCLPointCloud2(const CloudT& cloud, PCLImage& msg)`

`common/include/pcl/conversions.h`

- 代表函数　[`template<typename CloudT> void pcl::toPCLPointCloud2 (const CloudT& cloud, pcl::PCLImage& msg)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/conversions.h#L441)

### `toPCLPointCloud2(const PCLPointCloud2& cloud, PCLImage& msg)`

`common/include/pcl/conversions.h`

- 代表函数　[`inline void pcl::toPCLPointCloud2 (const pcl::PCLPointCloud2& cloud, pcl::PCLImage& msg)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/conversions.h#L475)

### `PCLBase::setIndices(矩形)`

`common/include/pcl/impl/pcl_base.hpp`

- 代表函数　[`template <typename PointT> void pcl::PCLBase<PointT>::setIndices (std::size_t row_start, std::size_t col_start, std::size_t nb_rows, std::size_t nb_cols)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/impl/pcl_base.hpp#L98)

### `PointCloud::PointCloud（Indices）`

`common/include/pcl/point_cloud.h`

- 代表函数　[`pcl::PointCloud::PointCloud (const PointCloud<PointT> &pc, const Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_cloud.h#L186)

### `PointRepresentation::isValid`

`common/include/pcl/point_representation.h`

- 代表函数　[`virtual bool pcl::PointRepresentation::isValid (const PointT &p) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_representation.h#L103)

### `PointRepresentation::vectorize(const PointT &p, OutputType &out)`

`common/include/pcl/point_representation.h`

- 代表函数　[`template <typename OutputType> void pcl::PointRepresentation::vectorize (const PointT &p, OutputType &out) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_representation.h#L143)

### `PointRepresentation::vectorize(const PointT &p, float* out)`

`common/include/pcl/point_representation.h`

- 代表函数　[`void pcl::PointRepresentation::vectorize (const PointT &p, float* out) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_representation.h#L161)

### `PointRepresentation::vectorize(const PointT &p, std::vector<float> &out)`

`common/include/pcl/point_representation.h`

- 代表函数　[`void pcl::PointRepresentation::vectorize (const PointT &p, std::vector<float> &out) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_representation.h#L170)

### `DefaultPointRepresentation::copyToFloatArray`

`common/include/pcl/point_representation.h`

- 代表函数　[`void pcl::DefaultPointRepresentation <BRISKSignature512>::copyToFloatArray (const BRISKSignature512 &p, float * out) const override`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_representation.h#L506)

### `PointXYZRGBtoXYZLAB`

`common/include/pcl/point_types_conversion.h`

- 代表函数　[`template <typename PointT, traits::HasColor<PointT> = true> inline void pcl::PointXYZRGBtoXYZLAB (const PointT& in, PointXYZLAB& out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L145)

### `PointCloudRGBtoI(const PointCloud<RGB>& in, PointCloud<Intensity>& out)`

`common/include/pcl/point_types_conversion.h`

- 共用的逐项计算或适配　[`inline void pcl::PointRGBtoI (const RGB& in, Intensity& out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L72)
- 代表函数　[`inline void pcl::PointCloudRGBtoI (const PointCloud<RGB>& in, PointCloud<Intensity>& out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L301)

### `PointCloudRGBtoI(const PointCloud<RGB>& in, PointCloud<Intensity8u>& out)`

`common/include/pcl/point_types_conversion.h`

- 共用的逐项计算或适配　[`inline void pcl::PointRGBtoI (const RGB& in, Intensity8u& out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L83)
- 代表函数　[`inline void pcl::PointCloudRGBtoI (const PointCloud<RGB>& in, PointCloud<Intensity8u>& out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L319)

### `PointCloudRGBtoI(const PointCloud<RGB>& in, PointCloud<Intensity32u>& out)`

`common/include/pcl/point_types_conversion.h`

- 共用的逐项计算或适配　[`inline void pcl::PointRGBtoI (const RGB& in, Intensity32u& out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L95)
- 代表函数　[`inline void pcl::PointCloudRGBtoI (const PointCloud<RGB>& in, PointCloud<Intensity32u>& out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L337)

### `PointCloudXYZRGBtoXYZHSV`

`common/include/pcl/point_types_conversion.h`

- 共用的逐项计算或适配　[`inline void pcl::PointXYZRGBtoXYZHSV (const PointXYZRGB& in, PointXYZHSV& out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L107)
- 代表函数　[`inline void pcl::PointCloudXYZRGBtoXYZHSV (const PointCloud<PointXYZRGB>& in, PointCloud<PointXYZHSV>& out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L355)

### `PointCloudXYZHSVtoXYZRGB`

`common/include/pcl/point_types_conversion.h`

- 共用的逐项计算或适配　[`inline void pcl::PointXYZHSVtoXYZRGB (const PointXYZHSV& in, PointXYZRGB& out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L233)
- 代表函数　[`inline void pcl::PointCloudXYZHSVtoXYZRGB (const PointCloud<PointXYZHSV>& in, PointCloud<PointXYZRGB>& out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L373)

### `PointCloudXYZRGBAtoXYZHSV`

`common/include/pcl/point_types_conversion.h`

- 共用的逐项计算或适配　[`inline void pcl::PointXYZRGBAtoXYZHSV (const PointXYZRGBA& in, PointXYZHSV& out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L196)
- 代表函数　[`inline void pcl::PointCloudXYZRGBAtoXYZHSV (const PointCloud<PointXYZRGBA>& in, PointCloud<PointXYZHSV>& out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L391)

### `PointCloudXYZRGBtoXYZI`

`common/include/pcl/point_types_conversion.h`

- 共用的逐项计算或适配　[`inline void pcl::PointXYZRGBtoXYZI (const PointXYZRGB& in, PointXYZI& out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L60)
- 代表函数　[`inline void pcl::PointCloudXYZRGBtoXYZI (const PointCloud<PointXYZRGB>& in, PointCloud<PointXYZI>& out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L409)

### `PointCloudDepthAndRGBtoXYZRGBA`

`common/include/pcl/point_types_conversion.h`

- 代表函数　[`inline void pcl::PointCloudDepthAndRGBtoXYZRGBA (const PointCloud<Intensity>& depth, const PointCloud<RGB>& image, const float& focal, PointCloud<PointXYZRGBA>& out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L429)

### `RangeImage::getSurfaceInformation`

`common/include/pcl/range_image/impl/range_image.hpp`

- 代表函数　[`bool pcl::RangeImage::getSurfaceInformation (int x, int y, int radius, const Eigen::Vector3f& point, int no_of_closest_neighbors, int step_size, float& max_closest_neighbor_distance_squared, Eigen::Vector3f& normal, Eigen::Vector3f& mean, Eigen::Vector3f& eigen_values, Eigen::Vector3f* normal_all_neighbors, Eigen::Vector3f* mean_all_neighbors, Eigen::Vector3f* eigen_values_all_neighbors) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/range_image/impl/range_image.hpp#L971)

### `RangeImage::getSquaredDistanceOfNthNeighbor`

`common/include/pcl/range_image/impl/range_image.hpp`

- 代表函数　[`float pcl::RangeImage::getSquaredDistanceOfNthNeighbor (int x, int y, int radius, int n, int step_size) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/range_image/impl/range_image.hpp#L1058)

### `RangeImage::getAverageViewPoint`

`common/include/pcl/range_image/impl/range_image.hpp`

- 代表函数　[`template <typename PointCloudTypeWithViewpoints> Eigen::Vector3f pcl::RangeImage::getAverageViewPoint (const PointCloudTypeWithViewpoints& point_cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/range_image/impl/range_image.hpp#L1132)

### `traits::plus`

`common/include/pcl/register_point_struct.h`

- 代表函数　[`template<typename T> inline std::enable_if_t<std::is_array<T>::value> pcl::traits::plus (std::remove_const_t<T> &l, const T &r)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L98)

### `traits::plusscalar`

`common/include/pcl/register_point_struct.h`

- 代表函数　[`template<typename T1, typename T2> inline std::enable_if_t<std::is_array<T1>::value> pcl::traits::plusscalar (T1 &p, const T2 &scalar)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L115)

### `traits::minus`

`common/include/pcl/register_point_struct.h`

- 代表函数　[`template<typename T> inline std::enable_if_t<std::is_array<T>::value> pcl::traits::minus (std::remove_const_t<T> &l, const T &r)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L132)

### `traits::minusscalar`

`common/include/pcl/register_point_struct.h`

- 代表函数　[`template<typename T1, typename T2> inline std::enable_if_t<std::is_array<T1>::value> pcl::traits::minusscalar (T1 &p, const T2 &scalar)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L149)

### `traits::mulscalar`

`common/include/pcl/register_point_struct.h`

- 代表函数　[`template<typename T1, typename T2> inline std::enable_if_t<std::is_array<T1>::value> pcl::traits::mulscalar (T1 &p, const T2 &scalar)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L166)

### `traits::divscalar`

`common/include/pcl/register_point_struct.h`

- 代表函数　[`template<typename T1, typename T2> inline std::enable_if_t<std::is_array<T1>::value> pcl::traits::divscalar (T1 &p, const T2 &scalar)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L183)

### `traits::divscalar2`

`common/include/pcl/register_point_struct.h`

- 代表函数　[`template<typename ArrayT, typename ScalarT> inline std::enable_if_t<std::is_array<ArrayT>::value> pcl::traits::divscalar2 (ArrayT &p, const ScalarT &scalar)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/register_point_struct.h#L200)

### `PCLPointCloud2::concatenate`

`common/include/pcl/PCLPointCloud2.h`

- 参数适配或转发，共用同一结果　[`static bool pcl::PCLPointCloud2::concatenate (const PCLPointCloud2 &cloud1, const PCLPointCloud2 &cloud2, PCLPointCloud2 &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/PCLPointCloud2.h#L63)
- 参数适配或转发，共用同一结果　[`inline PCLPointCloud2 pcl::PCLPointCloud2::operator + (const PCLPointCloud2& rhs)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/PCLPointCloud2.h#L83)

`common/include/pcl/common/io.h`

- 参数适配或转发，共用同一结果　[`inline bool pcl::concatenate (const pcl::PCLPointCloud2 &cloud1, const pcl::PCLPointCloud2 &cloud2, pcl::PCLPointCloud2 &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/io.h#L333)

`common/src/PCLPointCloud2.cpp`

- 代表函数　[`bool pcl::PCLPointCloud2::concatenate (pcl::PCLPointCloud2 &cloud1, const pcl::PCLPointCloud2 &cloud2)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/PCLPointCloud2.cpp#L48)
- 参数适配或转发，共用同一结果　[`pcl::PCLPointCloud2& pcl::PCLPointCloud2::operator += (const PCLPointCloud2& rhs)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/PCLPointCloud2.cpp#L166)

### `BearingAngleImage::generateBAImage`

`common/src/bearing_angle_image.cpp`

- 代表函数　[`void pcl::BearingAngleImage::generateBAImage (PointCloud<PointXYZ>& point_cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/bearing_angle_image.cpp#L88)

### `getMinMax(PCLPointCloud2, field_name)`

`common/src/common.cpp`

- 代表函数　[`void pcl::getMinMax (const pcl::PCLPointCloud2 &cloud, int, const std::string &field_name, float &min_p, float &max_p)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/common.cpp#L47)

### `getMeanStdDev`

`common/src/common.cpp`

- 代表函数　[`void pcl::getMeanStdDev (const std::vector<float> &values, double &mean, double &stddev)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/common.cpp#L74)

### `getRejectedQueryIndices`

`common/src/correspondence.cpp`

- 代表函数　[`void pcl::getRejectedQueryIndices (const pcl::Correspondences &correspondences_before, const pcl::Correspondences &correspondences_after, Indices& indices, bool presorting_required)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/correspondence.cpp#L45)

### `FeatureHistogram::getMeanValue`

`common/src/feature_histogram.cpp`

- 代表函数　[`float pcl::FeatureHistogram::getMeanValue ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/feature_histogram.cpp#L108)

### `FeatureHistogram::getVariance`

`common/src/feature_histogram.cpp`

- 代表函数　[`float pcl::FeatureHistogram::getVariance (float mean)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/feature_histogram.cpp#L145)

### `GaussianKernel::convolveRows(PointCloud<float>)`

`common/src/gaussian.cpp`

- 代表函数　[`void pcl::GaussianKernel::convolveRows (const pcl::PointCloud<float>& input, const Eigen::VectorXf& kernel, pcl::PointCloud<float>& output) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/gaussian.cpp#L134)

### `GaussianKernel::convolveCols(PointCloud<float>)`

`common/src/gaussian.cpp`

- 代表函数　[`void pcl::GaussianKernel::convolveCols (const pcl::PointCloud<float>& input, const Eigen::VectorXf& kernel, pcl::PointCloud<float>& output) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/gaussian.cpp#L176)

### `concatenateFields(PCLPointCloud2)`

`common/src/io.cpp`

- 代表函数　[`bool pcl::concatenateFields (const pcl::PCLPointCloud2 &cloud1, const pcl::PCLPointCloud2 &cloud2, pcl::PCLPointCloud2 &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/io.cpp#L68)

### `getPointCloudAsEigen`

`common/src/io.cpp`

- 代表函数　[`bool pcl::getPointCloudAsEigen (const pcl::PCLPointCloud2 &in, Eigen::MatrixXf &out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/io.cpp#L213)

### `getEigenAsPointCloud`

`common/src/io.cpp`

- 代表函数　[`bool pcl::getEigenAsPointCloud (Eigen::MatrixXf &in, pcl::PCLPointCloud2 &out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/io.cpp#L255)

### `copyPointCloud(PCLPointCloud2, Indices)`

`common/src/io.cpp`

- 代表函数　[`void pcl::copyPointCloud ( const pcl::PCLPointCloud2 &cloud_in, const Indices &indices, pcl::PCLPointCloud2 &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/io.cpp#L302)

### `copyPointCloud(PCLPointCloud2, aligned_allocator)`

`common/src/io.cpp`

- 代表函数　[`void pcl::copyPointCloud ( const pcl::PCLPointCloud2 &cloud_in, const IndicesAllocator< Eigen::aligned_allocator<index_t> > &indices, pcl::PCLPointCloud2 &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/io.cpp#L325)

### `RangeImage::getRangesArray`

`common/src/range_image.cpp`

- 代表函数　[`float* pcl::RangeImage::getRangesArray () const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L279)

### `RangeImage::setUnseenToMaxRange`

`common/src/range_image.cpp`

- 代表函数　[`void pcl::RangeImage::setUnseenToMaxRange ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L336)

### `RangeImage::getHalfImage`

`common/src/range_image.cpp`

- 代表函数　[`void pcl::RangeImage::getHalfImage (RangeImage& half_image) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L345)

### `RangeImage::getSubImage`

`common/src/range_image.cpp`

- 代表函数　[`void pcl::RangeImage::getSubImage (int sub_image_image_offset_x, int sub_image_image_offset_y, int sub_image_width, int sub_image_height, int combine_pixels, RangeImage& sub_image) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L387)

### `RangeImage::getMinMaxRanges`

`common/src/range_image.cpp`

- 代表函数　[`void pcl::RangeImage::getMinMaxRanges (float& min_range, float& max_range) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L432)

### `RangeImage::extractFarRanges`

`common/src/range_image.cpp`

- 代表函数　[`void pcl::RangeImage::extractFarRanges (const pcl::PCLPointCloud2& point_cloud_data, PointCloud<PointWithViewpoint>& far_ranges)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L805)

### `RangeImage::getBlurredImageUsingIntegralImage`

`common/src/range_image.cpp`

- 代表函数　[`void pcl::RangeImage::getBlurredImageUsingIntegralImage (int blur_radius, float* integral_image, int* valid_points_num_image, RangeImage& blurred_image) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L916)

### `RangeImage::getBlurredImage`

`common/src/range_image.cpp`

- 代表函数　[`void pcl::RangeImage::getBlurredImage (int blur_radius, RangeImage& blurred_image) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L962)

### `RangeImagePlanar::setDisparityImage`

`common/src/range_image_planar.cpp`

- 代表函数　[`void pcl::RangeImagePlanar::setDisparityImage (const float* disparity_image, int di_width, int di_height, float focal_length, float base_line, float desired_angular_resolution)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image_planar.cpp#L53)

### `RangeImagePlanar::setDepthImage(const float*)`

`common/src/range_image_planar.cpp`

- 代表函数　[`void pcl::RangeImagePlanar::setDepthImage (const float* depth_image, int di_width, int di_height, float di_center_x, float di_center_y, float di_focal_length_x, float di_focal_length_y, float desired_angular_resolution)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image_planar.cpp#L110)

### `RangeImagePlanar::setDepthImage(const unsigned short*)`

`common/src/range_image_planar.cpp`

- 代表函数　[`void pcl::RangeImagePlanar::setDepthImage (const unsigned short* depth_image, int di_width, int di_height, float di_center_x, float di_center_y, float di_focal_length_x, float di_focal_length_y, float desired_angular_resolution)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image_planar.cpp#L156)
