# 推荐优化

本组共 41 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 推荐理由 |
| --- | --- | --- | --- |
| [`ColorGradientDOTModality::computeMaxColorGradients`](analysis/gradient.md#colorgradientdotmodalitycomputemaxcolorgradients) | [`recognition/include/pcl/recognition/color_gradient_dot_modality.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_gradient_dot_modality.h#L163) | 跨列计算通道差分并选最强梯度 | 邻域偏移固定，可并行完成通道比较和平方运算。 |
| [`ColorGradientModality::processInputData`](analysis/gradient.md#colorgradientmodalityprocessinputdata) | [`recognition/include/pcl/recognition/color_gradient_modality.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_gradient_modality.h#L334) | 按像素提取并重排三个颜色字段 | 临时 RGB 输入按像素同序生成，通道复制可以合并。 |
| [`ColorGradientModality::computeMaxColorGradients`](analysis/gradient.md#colorgradientmodalitycomputemaxcolorgradients) | [`recognition/include/pcl/recognition/color_gradient_modality.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_gradient_modality.h#L740) | 跨列计算通道差分并选最强梯度 | 邻域偏移固定，可并行完成通道比较和平方运算。 |
| [`ColorGradientModality::computeMaxColorGradientsSobel`](analysis/gradient.md#colorgradientmodalitycomputemaxcolorgradientssobel) | [`recognition/include/pcl/recognition/color_gradient_modality.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_gradient_modality.h#L827) | 跨列计算通道差分并选最强梯度 | 邻域偏移固定，可并行完成通道比较和平方运算。 |
| [`ColorGradientModality::quantizeColorGradients`](analysis/gradient.md#colorgradientmodalityquantizecolorgradients) | [`recognition/include/pcl/recognition/color_gradient_modality.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_gradient_modality.h#L949) | 对角度、颜色极值或法向分量并行分箱 | 每个像素仅更新自己的量化字节。 |
| [`ColorGradientModality::filterQuantizedColorGradients`](analysis/gradient.md#colorgradientmodalityfilterquantizedcolorgradients) | [`recognition/include/pcl/recognition/color_gradient_modality.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_gradient_modality.h#L1012) | 跨窗口中心同步统计有限种类的箱并择优 | 固定模板可横跨多个窗口中心统计，同一中心的并列选择和边界条件保持不变。 |
| [`ColorGradientModality::erode`](analysis/mask.md#colorgradientmodalityerode) | [`recognition/include/pcl/recognition/color_gradient_modality.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_gradient_modality.h#L1082) | 按相邻行的多个位置同时判断腐蚀条件 | 每个窗口只读相邻标记，可用掩码组合。 |
| [`ColorModality::quantizeColors`](analysis/gradient.md#colormodalityquantizecolors) | [`recognition/include/pcl/recognition/color_modality.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_modality.h#L331) | 对角度、颜色极值或法向分量并行分箱 | 每个像素仅更新自己的量化字节。 |
| [`ColorModality::filterQuantizedColors`](analysis/gradient.md#colormodalityfilterquantizedcolors) | [`recognition/include/pcl/recognition/color_modality.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_modality.h#L354) | 跨窗口中心同步统计有限种类的箱并择优 | 固定模板可横跨多个窗口中心统计，同一中心的并列选择和边界条件保持不变。 |
| [`face_detection::PoseClassRegressionVarianceStatsEstimator::computeMeanAndCovarianceOffset`](analysis/face.md#face_detectionposeclassregressionvariancestatsestimatorcomputemeanandcovarianceoffset) | [`recognition/include/pcl/recognition/face_detection/rf_face_utils.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/face_detection/rf_face_utils.h#L229) | 同步累计平移或旋转三分量与六个二阶积 | 当前批次的输入在更新前已确定，分块计算局部贡献，保留冲突写入和下一轮依赖。 |
| [`face_detection::PoseClassRegressionVarianceStatsEstimator::computeMeanAndCovarianceAngles`](analysis/face.md#face_detectionposeclassregressionvariancestatsestimatorcomputemeanandcovarianceangles) | [`recognition/include/pcl/recognition/face_detection/rf_face_utils.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/face_detection/rf_face_utils.h#L273) | 同步累计平移或旋转三分量与六个二阶积 | 当前批次的输入在更新前已确定，分块计算局部贡献，保留冲突写入和下一轮依赖。 |
| [`face_detection::PoseClassRegressionVarianceStatsEstimator::computeAndSetNodeStats`](analysis/face.md#face_detectionposeclassregressionvariancestatsestimatorcomputeandsetnodestats) | [`recognition/include/pcl/recognition/face_detection/rf_face_utils.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/face_detection/rf_face_utils.h#L471) | 同步归约标签并筛出正样本编号 | 当前批次的输入在更新前已确定，分块计算局部贡献，保留冲突写入和下一轮依赖。 |
| [`GlobalHypothesesVerification::getTotalExplainedInformation`](analysis/votes.md#globalhypothesesverificationgettotalexplainedinformation) | [`recognition/include/pcl/recognition/hv/hv_go.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/hv/hv_go.h#L387) | 按两种门槛分别累计解释得分和重复量 | 连续解释次数同时决定权重与重复数的贡献。 |
| [`GlobalHypothesesVerification::getUnexplainedInformationInNeighborhood`](analysis/votes.md#globalhypothesesverificationgetunexplainedinformationinneighborhood) | [`recognition/include/pcl/recognition/hv/hv_go.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/hv/hv_go.h#L415) | 批量求尚未解释的邻域贡献 | 当前批次的输入在更新前已确定，分块计算局部贡献，保留冲突写入和下一轮依赖。 |
| [`occlusion_reasoning::filter(ConstPtr, ConstPtr)`](analysis/occlusion.md#occlusion_reasoningfilterconstptr-constptr) | [`recognition/include/pcl/recognition/hv/occlusion_reasoning.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/hv/occlusion_reasoning.h#L71) | 分批投影、掩码读取有效深度并压缩原下标 | 像素坐标可并行形成，目标深度图只读。 |
| [`occlusion_reasoning::filter(Ptr, Ptr, check_invalid_depth)`](analysis/occlusion.md#occlusion_reasoningfilterptr-ptr-check_invalid_depth) | [`recognition/include/pcl/recognition/hv/occlusion_reasoning.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/hv/occlusion_reasoning.h#L115) | 分批投影、掩码读取有效深度并压缩原下标 | 像素坐标可并行形成，目标深度图只读。 |
| [`occlusion_reasoning::getOccludedCloud`](analysis/occlusion.md#occlusion_reasoninggetoccludedcloud) | [`recognition/include/pcl/recognition/hv/occlusion_reasoning.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/hv/occlusion_reasoning.h#L162) | 分批投影、掩码读取有效深度并压缩原下标 | 像素坐标可并行形成，目标深度图只读。 |
| [`Hough3DGrouping::houghVoting`](analysis/grouping.md#hough3dgroupinghoughvoting) | [`recognition/include/pcl/recognition/impl/cg/hough_3d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/cg/hough_3d.hpp#L137) | 按对应记录生成场景投票坐标并归约范围 | 训练和场景参考系就绪后，每条对应独立生成三个坐标，可在写入 scene_votes 时同步更新各轴极值。 |
| [`GlobalHypothesesVerification::SAOptimize`](analysis/votes.md#globalhypothesesverificationsaoptimize) | [`recognition/include/pcl/recognition/impl/hv/hv_go.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/hv/hv_go.hpp#L378) | 汇总重复占据与初始模型得分 | 当前批次的输入在更新前已确定，分块计算局部贡献，保留冲突写入和下一轮依赖。 |
| [`occlusion_reasoning::ZBuffering::filter`](analysis/occlusion.md#occlusion_reasoningzbufferingfilter) | [`recognition/include/pcl/recognition/impl/hv/occlusion_reasoning.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/hv/occlusion_reasoning.hpp#L76) | 分批投影、掩码读取有效深度并压缩原下标 | 像素坐标可并行形成，目标深度图只读。 |
| [`occlusion_reasoning::ZBuffering::computeDepthMap`](analysis/occlusion.md#occlusion_reasoningzbufferingcomputedepthmap) | [`recognition/include/pcl/recognition/impl/hv/occlusion_reasoning.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/hv/occlusion_reasoning.hpp#L110) | 并行归约焦距范围并进行窗口深度选择 | 当前批次的输入在更新前已确定，分块计算局部贡献，保留冲突写入和下一轮依赖。 |
| [`ism::ImplicitShapeModelEstimation::trainISM`](analysis/descriptor.md#ismimplicitshapemodelestimationtrainism) | [`recognition/include/pcl/recognition/impl/implicit_shape_model.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L668) | 成批求类别上界、点集跨度或类别权重 | 当前批次的输入在更新前已确定，分块计算局部贡献，保留冲突写入和下一轮依赖。 |
| [`ism::ImplicitShapeModelEstimation::findObjects`](analysis/cluster-search.md#ismimplicitshapemodelestimationfindobjects) | [`recognition/include/pcl/recognition/impl/implicit_shape_model.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L722) | 按中心成批读取各维特征并选择最小距离 | 对每个有效描述子，当前路径反复把中心行搬入临时向量，跨中心累加可免去逐行复制，后续投票仍按关键点顺序。 |
| [`ism::ImplicitShapeModelEstimation::calculateSigmas`](analysis/descriptor.md#ismimplicitshapemodelestimationcalculatesigmas) | [`recognition/include/pcl/recognition/impl/implicit_shape_model.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L904) | 成批求类别上界、点集跨度或类别权重 | 当前批次的输入在更新前已确定，分块计算局部贡献，保留冲突写入和下一轮依赖。 |
| [`ism::ImplicitShapeModelEstimation::calculateWeights`](analysis/descriptor.md#ismimplicitshapemodelestimationcalculateweights) | [`recognition/include/pcl/recognition/impl/implicit_shape_model.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L955) | 成批求类别上界、点集跨度或类别权重 | 当前批次的输入在更新前已确定，分块计算局部贡献，保留冲突写入和下一轮依赖。 |
| [`ism::ImplicitShapeModelEstimation::shiftCloud`](analysis/occlusion.md#ismimplicitshapemodelestimationshiftcloud) | [`recognition/include/pcl/recognition/impl/implicit_shape_model.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L1149) | 跨点广播平移并更新三坐标 | 同一偏移量覆盖模型中的多个点。 |
| [`ism::ImplicitShapeModelEstimation::computeKMeansClustering`](analysis/descriptor.md#ismimplicitshapemodelestimationcomputekmeansclustering) | [`recognition/include/pcl/recognition/impl/implicit_shape_model.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L1222) | 跨样本计算固定中心的平方距离与逐点最小值 | 当前批次的输入在更新前已确定，分块计算局部贡献，保留冲突写入和下一轮依赖。 |
| [`ism::ImplicitShapeModelEstimation::generateCentersPP`](analysis/descriptor.md#ismimplicitshapemodelestimationgeneratecenterspp) | [`recognition/include/pcl/recognition/impl/implicit_shape_model.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L1388) | 跨样本计算固定中心的平方距离与逐点最小值 | 当前批次的输入在更新前已确定，分块计算局部贡献，保留冲突写入和下一轮依赖。 |
| [`ism::ImplicitShapeModelEstimation::computeDistance`](analysis/descriptor.md#ismimplicitshapemodelestimationcomputedistance) | [`recognition/include/pcl/recognition/impl/implicit_shape_model.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L1480) | 对描述子维度做平方差归约 | 长度从矩阵形状取得，连续分量可以共同计算。 |
| [`LineRGBD::computeTransformedTemplatePoints`](analysis/occlusion.md#linergbdcomputetransformedtemplatepoints) | [`recognition/include/pcl/recognition/impl/linemod/line_rgbd.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/linemod/line_rgbd.hpp#L593) | 跨点广播平移并更新三坐标 | 同一偏移量覆盖模型中的多个点。 |
| [`SurfaceNormalModality::computeAndQuantizeSurfaceNormals`](analysis/gradient.md#surfacenormalmodalitycomputeandquantizesurfacenormals) | [`recognition/include/pcl/recognition/surface_normal_modality.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/surface_normal_modality.h#L545) | 跨列求深度差及法向量化结果 | 当前批次的输入在更新前已确定，分块计算局部贡献，保留冲突写入和下一轮依赖。 |
| [`SurfaceNormalModality::computeAndQuantizeSurfaceNormals2`](analysis/gradient.md#surfacenormalmodalitycomputeandquantizesurfacenormals2) | [`recognition/include/pcl/recognition/surface_normal_modality.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/surface_normal_modality.h#L712) | 跨列求深度差及法向量化结果 | 当前批次的输入在更新前已确定，分块计算局部贡献，保留冲突写入和下一轮依赖。 |
| [`SurfaceNormalModality::quantizeSurfaceNormals`](analysis/gradient.md#surfacenormalmodalityquantizesurfacenormals) | [`recognition/include/pcl/recognition/surface_normal_modality.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/surface_normal_modality.h#L1350) | 对角度、颜色极值或法向分量并行分箱 | 每个像素仅更新自己的量化字节。 |
| [`SurfaceNormalModality::filterQuantizedSurfaceNormals`](analysis/gradient.md#surfacenormalmodalityfilterquantizedsurfacenormals) | [`recognition/include/pcl/recognition/surface_normal_modality.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/surface_normal_modality.h#L1392) | 跨窗口中心同步统计有限种类的箱并择优 | 固定模板可横跨多个窗口中心统计，同一中心的并列选择和边界条件保持不变。 |
| [`DOTMOD::detectTemplates`](analysis/templates.md#dotmoddetecttemplates) | [`recognition/src/dotmod.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/src/dotmod.cpp#L108) | 按字节判交计数，再缩放各模板得分并保序追加检测 | 子图与模板都是连续字节，逐位与后可按掩码计数，响应表另有独立阈值扫描。 |
| [`LINEMOD::matchTemplates`](analysis/templates.md#linemodmatchtemplates) | [`recognition/src/linemod.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/src/linemod.cpp#L116) | 跨位置生成能量图并累加线性化模板响应 | 固定特征偏移对应连续得分段，现有 SSE2 提供字节并行参考。 |
| [`LINEMOD::detectTemplates`](analysis/templates.md#linemoddetecttemplates) | [`recognition/src/linemod.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/src/linemod.cpp#L363) | 跨位置生成能量图并累加线性化模板响应 | 固定特征偏移对应连续得分段，现有 SSE2 提供字节并行参考。 |
| [`LINEMOD::detectTemplatesSemiScaleInvariant`](analysis/templates.md#linemoddetecttemplatessemiscaleinvariant) | [`recognition/src/linemod.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/src/linemod.cpp#L822) | 跨位置生成能量图并累加线性化模板响应 | 固定特征偏移对应连续得分段，现有 SSE2 提供字节并行参考。 |
| [`MaskMap::getDifferenceMask`](analysis/mask.md#maskmapgetdifferencemask) | [`recognition/src/mask_map.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/src/mask_map.cpp#L58) | 对两张掩码并行比较生成差异图 | std::transform 的双输入均连续且谓词固定，可一次生成多个字节。 |
| [`MaskMap::erode`](analysis/mask.md#maskmaperode) | [`recognition/src/mask_map.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/src/mask_map.cpp#L76) | 按相邻行的多个位置同时判断腐蚀条件 | 每个窗口只读相邻标记，可用掩码组合。 |
| [`QuantizedMap::spreadQuantizedMap`](analysis/mask.md#quantizedmapspreadquantizedmap) | [`recognition/src/quantizable_modality.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/src/quantizable_modality.cpp#L80) | 横纵两遍按位或扩展量化码 | 同一偏移上的多列连续，窗口内可并行合并标志。 |

## 定义归属

### `ColorGradientDOTModality::computeMaxColorGradients`

`recognition/include/pcl/recognition/color_gradient_dot_modality.h`

- 代表函数　[`template <typename PointInT> void pcl::ColorGradientDOTModality<PointInT>::computeMaxColorGradients ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_gradient_dot_modality.h#L163)

### `ColorGradientModality::processInputData`

`recognition/include/pcl/recognition/color_gradient_modality.h`

- 代表函数　[`template <typename PointInT> void pcl::ColorGradientModality<PointInT>::processInputData ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_gradient_modality.h#L334)

### `ColorGradientModality::computeMaxColorGradients`

`recognition/include/pcl/recognition/color_gradient_modality.h`

- 代表函数　[`template <typename PointInT> void pcl::ColorGradientModality<PointInT>::computeMaxColorGradients (const typename pcl::PointCloud<pcl::RGB>::ConstPtr & cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_gradient_modality.h#L740)

### `ColorGradientModality::computeMaxColorGradientsSobel`

`recognition/include/pcl/recognition/color_gradient_modality.h`

- 代表函数　[`template <typename PointInT> void pcl::ColorGradientModality<PointInT>::computeMaxColorGradientsSobel (const typename pcl::PointCloud<pcl::RGB>::ConstPtr & cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_gradient_modality.h#L827)

### `ColorGradientModality::quantizeColorGradients`

`recognition/include/pcl/recognition/color_gradient_modality.h`

- 代表函数　[`template <typename PointInT> void pcl::ColorGradientModality<PointInT>::quantizeColorGradients ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_gradient_modality.h#L949)

### `ColorGradientModality::filterQuantizedColorGradients`

`recognition/include/pcl/recognition/color_gradient_modality.h`

- 代表函数　[`template <typename PointInT> void pcl::ColorGradientModality<PointInT>::filterQuantizedColorGradients ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_gradient_modality.h#L1012)

### `ColorGradientModality::erode`

`recognition/include/pcl/recognition/color_gradient_modality.h`

- 代表函数　[`template <typename PointInT> void pcl::ColorGradientModality<PointInT>::erode (const pcl::MaskMap & mask_in, pcl::MaskMap & mask_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_gradient_modality.h#L1082)

### `ColorModality::quantizeColors`

`recognition/include/pcl/recognition/color_modality.h`

- 代表函数　[`template <typename PointInT> void pcl::ColorModality<PointInT>::quantizeColors ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_modality.h#L331)

### `ColorModality::filterQuantizedColors`

`recognition/include/pcl/recognition/color_modality.h`

- 代表函数　[`template <typename PointInT> void pcl::ColorModality<PointInT>::filterQuantizedColors ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_modality.h#L354)

### `face_detection::PoseClassRegressionVarianceStatsEstimator::computeMeanAndCovarianceOffset`

`recognition/include/pcl/recognition/face_detection/rf_face_utils.h`

- 代表函数　[`inline unsigned int pcl::face_detection::PoseClassRegressionVarianceStatsEstimator::computeMeanAndCovarianceOffset(DataSet & data_set, std::vector<ExampleIndex> & examples, Eigen::Matrix3d & covariance_matrix, Eigen::Vector3d & centroid) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/face_detection/rf_face_utils.h#L229)

### `face_detection::PoseClassRegressionVarianceStatsEstimator::computeMeanAndCovarianceAngles`

`recognition/include/pcl/recognition/face_detection/rf_face_utils.h`

- 代表函数　[`inline unsigned int pcl::face_detection::PoseClassRegressionVarianceStatsEstimator::computeMeanAndCovarianceAngles(DataSet & data_set, std::vector<ExampleIndex> & examples, Eigen::Matrix3d & covariance_matrix, Eigen::Vector3d & centroid) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/face_detection/rf_face_utils.h#L273)

### `face_detection::PoseClassRegressionVarianceStatsEstimator::computeAndSetNodeStats`

`recognition/include/pcl/recognition/face_detection/rf_face_utils.h`

- 代表函数　[`void pcl::face_detection::PoseClassRegressionVarianceStatsEstimator::computeAndSetNodeStats(DataSet & data_set, std::vector<ExampleIndex> & examples, std::vector<LabelDataType> & label_data, NodeType & node) const override`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/face_detection/rf_face_utils.h#L471)

### `GlobalHypothesesVerification::getTotalExplainedInformation`

`recognition/include/pcl/recognition/hv/hv_go.h`

- 代表函数　[`float pcl::GlobalHypothesesVerification::getTotalExplainedInformation(std::vector<int> & explained_, std::vector<float> & explained_by_RM_distance_weighted, int * duplicity_)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/hv/hv_go.h#L387)

### `GlobalHypothesesVerification::getUnexplainedInformationInNeighborhood`

`recognition/include/pcl/recognition/hv/hv_go.h`

- 代表函数　[`float pcl::GlobalHypothesesVerification::getUnexplainedInformationInNeighborhood(std::vector<float> & unexplained, std::vector<int> & explained)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/hv/hv_go.h#L415)

### `occlusion_reasoning::filter(ConstPtr, ConstPtr)`

`recognition/include/pcl/recognition/hv/occlusion_reasoning.h`

- 代表函数　[`template<typename ModelT, typename SceneT> typename pcl::PointCloud<ModelT>::Ptr filter (typename pcl::PointCloud<SceneT>::ConstPtr & organized_cloud, typename pcl::PointCloud<ModelT>::ConstPtr & to_be_pcl::occlusion_reasoning::filtered, float f, float threshold)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/hv/occlusion_reasoning.h#L71)

### `occlusion_reasoning::filter(Ptr, Ptr, check_invalid_depth)`

`recognition/include/pcl/recognition/hv/occlusion_reasoning.h`

- 代表函数　[`template<typename ModelT, typename SceneT> typename pcl::PointCloud<ModelT>::Ptr filter (typename pcl::PointCloud<SceneT>::Ptr & organized_cloud, typename pcl::PointCloud<ModelT>::Ptr & to_be_pcl::occlusion_reasoning::filtered, float f, float threshold, bool check_invalid_depth = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/hv/occlusion_reasoning.h#L115)

### `occlusion_reasoning::getOccludedCloud`

`recognition/include/pcl/recognition/hv/occlusion_reasoning.h`

- 代表函数　[`template<typename ModelT, typename SceneT> typename pcl::PointCloud<ModelT>::Ptr pcl::occlusion_reasoning::getOccludedCloud (typename pcl::PointCloud<SceneT>::Ptr & organized_cloud, typename pcl::PointCloud<ModelT>::Ptr & to_be_filtered, float f, float threshold, bool check_invalid_depth = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/hv/occlusion_reasoning.h#L162)

### `Hough3DGrouping::houghVoting`

`recognition/include/pcl/recognition/impl/cg/hough_3d.hpp`

- 代表函数　[`template<typename PointModelT, typename PointSceneT, typename PointModelRfT, typename PointSceneRfT> bool pcl::Hough3DGrouping<PointModelT, PointSceneT, PointModelRfT, PointSceneRfT>::houghVoting ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/cg/hough_3d.hpp#L137)

### `GlobalHypothesesVerification::SAOptimize`

`recognition/include/pcl/recognition/impl/hv/hv_go.hpp`

- 代表函数　[`template<typename ModelT, typename SceneT> void pcl::GlobalHypothesesVerification<ModelT, SceneT>::SAOptimize(std::vector<int> & cc_indices, std::vector<bool> & initial_solution)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/hv/hv_go.hpp#L378)

### `occlusion_reasoning::ZBuffering::filter`

`recognition/include/pcl/recognition/impl/hv/occlusion_reasoning.hpp`

- 代表函数　[`template<typename ModelT, typename SceneT> void pcl::occlusion_reasoning::ZBuffering<ModelT, SceneT>::filter (typename pcl::PointCloud<ModelT>::ConstPtr & model, pcl::Indices & indices_to_keep, float thres)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/hv/occlusion_reasoning.hpp#L76)

### `occlusion_reasoning::ZBuffering::computeDepthMap`

`recognition/include/pcl/recognition/impl/hv/occlusion_reasoning.hpp`

- 代表函数　[`template<typename ModelT, typename SceneT> void pcl::occlusion_reasoning::ZBuffering<ModelT, SceneT>::computeDepthMap (typename pcl::PointCloud<SceneT>::ConstPtr & scene, bool compute_focal, bool smooth, int wsize)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/hv/occlusion_reasoning.hpp#L110)

### `ism::ImplicitShapeModelEstimation::trainISM`

`recognition/include/pcl/recognition/impl/implicit_shape_model.hpp`

- 代表函数　[`template <int FeatureSize, typename PointT, typename NormalT> bool pcl::ism::ImplicitShapeModelEstimation<FeatureSize, PointT, NormalT>::trainISM (ISMModelPtr& trained_model)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L668)

### `ism::ImplicitShapeModelEstimation::findObjects`

`recognition/include/pcl/recognition/impl/implicit_shape_model.hpp`

- 代表函数　[`template <int FeatureSize, typename PointT, typename NormalT> typename pcl::features::ISMVoteList<PointT>::Ptr pcl::ism::ImplicitShapeModelEstimation<FeatureSize, PointT, NormalT>::findObjects ( ISMModelPtr model, typename pcl::PointCloud<PointT>::Ptr in_cloud, typename pcl::PointCloud<Normal>::Ptr in_normals, int in_class_of_interest)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L722)

### `ism::ImplicitShapeModelEstimation::calculateSigmas`

`recognition/include/pcl/recognition/impl/implicit_shape_model.hpp`

- 代表函数　[`template <int FeatureSize, typename PointT, typename NormalT> void pcl::ism::ImplicitShapeModelEstimation<FeatureSize, PointT, NormalT>::calculateSigmas (std::vector<float>& sigmas)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L904)

### `ism::ImplicitShapeModelEstimation::calculateWeights`

`recognition/include/pcl/recognition/impl/implicit_shape_model.hpp`

- 代表函数　[`template <int FeatureSize, typename PointT, typename NormalT> void pcl::ism::ImplicitShapeModelEstimation<FeatureSize, PointT, NormalT>::calculateWeights ( const std::vector< LocationInfo, Eigen::aligned_allocator<LocationInfo> >& locations, const Eigen::MatrixXi &labels, std::vector<float>& sigmas, std::vector<std::vector<unsigned int> >& clusters, std::vector<std::vector<float> >& statistical_weights, std::vector<float>& learned_weights)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L955)

### `ism::ImplicitShapeModelEstimation::shiftCloud`

`recognition/include/pcl/recognition/impl/implicit_shape_model.hpp`

- 代表函数　[`template <int FeatureSize, typename PointT, typename NormalT> void pcl::ism::ImplicitShapeModelEstimation<FeatureSize, PointT, NormalT>::shiftCloud ( typename pcl::PointCloud<PointT>::Ptr in_cloud, Eigen::Vector3f shift_point)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L1149)

### `ism::ImplicitShapeModelEstimation::computeKMeansClustering`

`recognition/include/pcl/recognition/impl/implicit_shape_model.hpp`

- 代表函数　[`template <int FeatureSize, typename PointT, typename NormalT> double pcl::ism::ImplicitShapeModelEstimation<FeatureSize, PointT, NormalT>::computeKMeansClustering ( const Eigen::MatrixXf& points_to_cluster, int number_of_clusters, Eigen::MatrixXi& io_labels, TermCriteria criteria, int attempts, int flags, Eigen::MatrixXf& cluster_centers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L1222)

### `ism::ImplicitShapeModelEstimation::generateCentersPP`

`recognition/include/pcl/recognition/impl/implicit_shape_model.hpp`

- 代表函数　[`template <int FeatureSize, typename PointT, typename NormalT> void pcl::ism::ImplicitShapeModelEstimation<FeatureSize, PointT, NormalT>::generateCentersPP ( const Eigen::MatrixXf& data, Eigen::MatrixXf& out_centers, int number_of_clusters, int trials)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L1388)

### `ism::ImplicitShapeModelEstimation::computeDistance`

`recognition/include/pcl/recognition/impl/implicit_shape_model.hpp`

- 代表函数　[`template <int FeatureSize, typename PointT, typename NormalT> float pcl::ism::ImplicitShapeModelEstimation<FeatureSize, PointT, NormalT>::computeDistance (Eigen::VectorXf& vec_1, Eigen::VectorXf& vec_2)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L1480)

### `LineRGBD::computeTransformedTemplatePoints`

`recognition/include/pcl/recognition/impl/linemod/line_rgbd.hpp`

- 代表函数　[`template <typename PointXYZT, typename PointRGBT> void pcl::LineRGBD<PointXYZT, PointRGBT>::computeTransformedTemplatePoints ( const std::size_t detection_id, pcl::PointCloud<pcl::PointXYZRGBA> &cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/linemod/line_rgbd.hpp#L593)

### `SurfaceNormalModality::computeAndQuantizeSurfaceNormals`

`recognition/include/pcl/recognition/surface_normal_modality.h`

- 代表函数　[`template <typename PointInT> void pcl::SurfaceNormalModality<PointInT>::computeAndQuantizeSurfaceNormals ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/surface_normal_modality.h#L545)

### `SurfaceNormalModality::computeAndQuantizeSurfaceNormals2`

`recognition/include/pcl/recognition/surface_normal_modality.h`

- 代表函数　[`template <typename PointInT> void pcl::SurfaceNormalModality<PointInT>::computeAndQuantizeSurfaceNormals2 ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/surface_normal_modality.h#L712)

### `SurfaceNormalModality::quantizeSurfaceNormals`

`recognition/include/pcl/recognition/surface_normal_modality.h`

- 代表函数　[`template <typename PointInT> void pcl::SurfaceNormalModality<PointInT>::quantizeSurfaceNormals ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/surface_normal_modality.h#L1350)

### `SurfaceNormalModality::filterQuantizedSurfaceNormals`

`recognition/include/pcl/recognition/surface_normal_modality.h`

- 代表函数　[`template <typename PointInT> void pcl::SurfaceNormalModality<PointInT>::filterQuantizedSurfaceNormals ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/surface_normal_modality.h#L1392)

### `DOTMOD::detectTemplates`

`recognition/src/dotmod.cpp`

- 代表函数　[`void pcl::DOTMOD::detectTemplates (const std::vector<DOTModality*> & modalities, const float template_response_threshold, std::vector<DOTMODDetection> & detections, const std::size_t bin_size ) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/src/dotmod.cpp#L108)

### `LINEMOD::matchTemplates`

`recognition/src/linemod.cpp`

- 代表函数　[`void pcl::LINEMOD::matchTemplates (const std::vector<QuantizableModality*> & modalities, std::vector<LINEMODDetection> & detections) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/src/linemod.cpp#L116)

### `LINEMOD::detectTemplates`

`recognition/src/linemod.cpp`

- 代表函数　[`void pcl::LINEMOD::detectTemplates (const std::vector<QuantizableModality*> & modalities, std::vector<LINEMODDetection> & detections) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/src/linemod.cpp#L363)

### `LINEMOD::detectTemplatesSemiScaleInvariant`

`recognition/src/linemod.cpp`

- 代表函数　[`void pcl::LINEMOD::detectTemplatesSemiScaleInvariant ( const std::vector<QuantizableModality*> & modalities, std::vector<LINEMODDetection> & detections, const float min_scale, const float max_scale, const float scale_multiplier) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/src/linemod.cpp#L822)

### `MaskMap::getDifferenceMask`

`recognition/src/mask_map.cpp`

- 代表函数　[`pcl::MaskMap pcl::MaskMap::getDifferenceMask(const MaskMap& mask0, const MaskMap& mask1)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/src/mask_map.cpp#L58)

### `MaskMap::erode`

`recognition/src/mask_map.cpp`

- 代表函数　[`void pcl::MaskMap::erode(MaskMap& eroded_mask) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/src/mask_map.cpp#L76)

### `QuantizedMap::spreadQuantizedMap`

`recognition/src/quantizable_modality.cpp`

- 代表函数　[`void pcl::QuantizedMap::spreadQuantizedMap (const QuantizedMap & input_map, QuantizedMap & output_map, const std::size_t spreading_size)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/src/quantizable_modality.cpp#L80)
