# 推荐优化

本组共 20 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 推荐理由 |
| --- | --- | --- | --- |
| [`ApproximateProgressiveMorphologicalFilter::extract`](analysis/planes.md#approximateprogressivemorphologicalfilterextract) | [`segmentation/include/pcl/segmentation/impl/approximate_progressive_morphological_filter.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/approximate_progressive_morphological_filter.hpp#L59) | 同一尺度内批量判断高度差并压缩地面下标 | 尺度间有反馈，本尺度的地面集合在 swap 前固定。 |
| [`CrfSegmentation::createDataVectorFromVoxelGrid`](analysis/label.md#crfsegmentationcreatedatavectorfromvoxelgrid) | [`segmentation/include/pcl/segmentation/impl/crf_segmentation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/crf_segmentation.hpp#L190) | 成批形成坐标、颜色及可选法向数组 | 同一体素的字段可在一次加载后分流到特征数组，按启用的特征逐组验证。 |
| [`CrfSegmentation::segmentPoints`](analysis/label.md#crfsegmentationsegmentpoints) | [`segmentation/include/pcl/segmentation/impl/crf_segmentation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/crf_segmentation.hpp#L381) | 按推断结果聚集标签并写入点记录 | 推断完成后每个体素独立映射回标签表。 |
| [`isPointIn2DPolygon`](analysis/planes.md#ispointin2dpolygon) | [`segmentation/include/pcl/segmentation/impl/extract_polygonal_prism_data.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/extract_polygonal_prism_data.hpp#L47) | 投影整组轮廓到选定的两个分量 | 平面估计后维度选择固定，可跨顶点重排。 |
| [`isXYPointIn2DXYPolygon`](analysis/planes.md#isxypointin2dxypolygon) | [`segmentation/include/pcl/segmentation/impl/extract_polygonal_prism_data.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/extract_polygonal_prism_data.hpp#L107) | 分块比较相邻边交叉判据并归约奇偶 | 前一个端点就是错位读取的顶点，翻转状态可用异或归约。 |
| [`ExtractPolygonalPrismData::segment`](analysis/planes.md#extractpolygonalprismdatasegment) | [`segmentation/include/pcl/segmentation/impl/extract_polygonal_prism_data.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/extract_polygonal_prism_data.hpp#L148) | 批量计算棱柱高度并筛选投影位置 | 拟合平面后各输入点独立，可先按高度压缩再判轮廓。 |
| [`GrabCut::computeNLinksOrganized`](analysis/graph.md#grabcutcomputenlinksorganized) | [`segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp#L355) | 跨像素同步计算邻色差或由边距生成权重 | 有组织图的邻接方向固定，内区各行可并行求值。 |
| [`GrabCut::computeBetaOrganized`](analysis/graph.md#grabcutcomputebetaorganized) | [`segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp#L421) | 跨像素同步计算邻色差或由边距生成权重 | 有组织图的邻接方向固定，内区各行可并行求值。 |
| [`MinCutSegmentation::calculateUnaryPotential`](analysis/graph.md#mincutsegmentationcalculateunarypotential) | [`segmentation/include/pcl/segmentation/impl/min_cut_segmentation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/min_cut_segmentation.hpp#L352) | 批量求当前点到前景种子的最小平面距离 | 种子集固定，只用 XY，可归约平方距离后再缩放。 |
| [`projectToPlaneFromViewpoint`](analysis/planes.md#projecttoplanefromviewpoint) | [`segmentation/include/pcl/segmentation/impl/organized_multi_plane_segmentation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/organized_multi_plane_segmentation.hpp#L49) | 同步计算多条视线与平面的交点 | 各点共享法向和分子，点积和除法可并行。 |
| [`OrganizedMultiPlaneSegmentation::segment`](analysis/planes.md#organizedmultiplanesegmentationsegment) | [`segmentation/include/pcl/segmentation/impl/organized_multi_plane_segmentation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/organized_multi_plane_segmentation.hpp#L82) | 成批计算输入点与对应法向的点积 | 连通分割之前需要整云的 plane_d 数组。 |
| [`OrganizedMultiPlaneSegmentation::segment(PlanarRegion)`](analysis/planes.md#organizedmultiplanesegmentationsegmentplanarregion) | [`segmentation/include/pcl/segmentation/impl/organized_multi_plane_segmentation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/organized_multi_plane_segmentation.hpp#L195) | 按边界序列聚集点记录 | 找完区域边界后下标数组固定，批量聚集到连续边界云不影响此前的连通标记。 |
| [`ProgressiveMorphologicalFilter::extract`](analysis/planes.md#progressivemorphologicalfilterextract) | [`segmentation/include/pcl/segmentation/impl/progressive_morphological_filter.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/progressive_morphological_filter.hpp#L58) | 同一尺度内批量判断高度差并压缩地面下标 | 尺度间有反馈，本尺度的地面集合在 swap 前固定。 |
| [`RegionGrowing::getColoredCloud`](analysis/labels.md#regiongrowinggetcoloredcloud) | [`segmentation/include/pcl/segmentation/impl/region_growing.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/region_growing.hpp#L612) | 批量抽取坐标并生成初始颜色 | 随机调色后先逐点复制 XYZ 并设初色，整云初始化可独立分块，随后按簇散写仍保序。 |
| [`RegionGrowing::getColoredCloudRGBA`](analysis/labels.md#regiongrowinggetcoloredcloudrgba) | [`segmentation/include/pcl/segmentation/impl/region_growing.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/region_growing.hpp#L662) | 批量抽取坐标并生成初始颜色 | 随机调色后先逐点复制 XYZ 并设初色，整云初始化可独立分块，随后按簇散写仍保序。 |
| [`UnaryClassifier::convertCloud(PointXYZ)`](analysis/label.md#unaryclassifierconvertcloudpointxyz) | [`segmentation/include/pcl/segmentation/impl/unary_classifier.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/unary_classifier.hpp#L79) | 批量抽取 XYZ、初始化或按标签压缩 | 源字段偏移固定，保留点的坐标可按掩码紧凑写。 |
| [`UnaryClassifier::convertCloud(PointXYZRGBL)`](analysis/label.md#unaryclassifierconvertcloudpointxyzrgbl) | [`segmentation/include/pcl/segmentation/impl/unary_classifier.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/unary_classifier.hpp#L100) | 批量抽取 XYZ、初始化或按标签压缩 | 源字段偏移固定，保留点的坐标可按掩码紧凑写。 |
| [`UnaryClassifier::getCloudWithLabel`](analysis/label.md#unaryclassifiergetcloudwithlabel) | [`segmentation/include/pcl/segmentation/impl/unary_classifier.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/unary_classifier.hpp#L160) | 批量抽取 XYZ、初始化或按标签压缩 | 源字段偏移固定，保留点的坐标可按掩码紧凑写。 |
| [`UnaryClassifier::assignLabels`](analysis/label.md#unaryclassifierassignlabels) | [`segmentation/include/pcl/segmentation/impl/unary_classifier.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/unary_classifier.hpp#L320) | 按距离阈值成批换算类别编号 | 距离与最近中心下标同序，筛选后只更新命中点。 |
| [`segmentation::grabcut::learnGMMs`](analysis/terminals.md#segmentationgrabcutlearngmms) | [`segmentation/src/grabcut_segmentation.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/src/grabcut_segmentation.cpp#L787) | 批量计算固定高斯分量下的颜色概率并保留最佳编号 | 分配阶段模型固定，各点可独立取最大概率，下一遍按分量写拟合器才有冲突。 |

## 定义归属

### `ApproximateProgressiveMorphologicalFilter::extract`

`segmentation/include/pcl/segmentation/impl/approximate_progressive_morphological_filter.hpp`

- 代表函数　[`template <typename PointT> void pcl::ApproximateProgressiveMorphologicalFilter<PointT>::extract (Indices& ground)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/approximate_progressive_morphological_filter.hpp#L59)

### `CrfSegmentation::createDataVectorFromVoxelGrid`

`segmentation/include/pcl/segmentation/impl/crf_segmentation.hpp`

- 代表函数　[`template <typename PointT> void pcl::CrfSegmentation<PointT>::createDataVectorFromVoxelGrid ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/crf_segmentation.hpp#L190)

### `CrfSegmentation::segmentPoints`

`segmentation/include/pcl/segmentation/impl/crf_segmentation.hpp`

- 代表函数　[`template <typename PointT> void pcl::CrfSegmentation<PointT>::segmentPoints (pcl::PointCloud<pcl::PointXYZRGBL> &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/crf_segmentation.hpp#L381)

### `isPointIn2DPolygon`

`segmentation/include/pcl/segmentation/impl/extract_polygonal_prism_data.hpp`

- 代表函数　[`template <typename PointT> bool pcl::isPointIn2DPolygon (const PointT &point, const pcl::PointCloud<PointT> &polygon)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/extract_polygonal_prism_data.hpp#L47)

### `isXYPointIn2DXYPolygon`

`segmentation/include/pcl/segmentation/impl/extract_polygonal_prism_data.hpp`

- 代表函数　[`template <typename PointT> bool pcl::isXYPointIn2DXYPolygon (const PointT &point, const pcl::PointCloud<PointT> &polygon)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/extract_polygonal_prism_data.hpp#L107)

### `ExtractPolygonalPrismData::segment`

`segmentation/include/pcl/segmentation/impl/extract_polygonal_prism_data.hpp`

- 代表函数　[`template <typename PointT> void pcl::ExtractPolygonalPrismData<PointT>::segment (pcl::PointIndices &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/extract_polygonal_prism_data.hpp#L148)

### `GrabCut::computeNLinksOrganized`

`segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp`

- 代表函数　[`template <typename PointT> void pcl::GrabCut<PointT>::computeNLinksOrganized ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp#L355)

### `GrabCut::computeBetaOrganized`

`segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp`

- 代表函数　[`template <typename PointT> void pcl::GrabCut<PointT>::computeBetaOrganized ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp#L421)

### `MinCutSegmentation::calculateUnaryPotential`

`segmentation/include/pcl/segmentation/impl/min_cut_segmentation.hpp`

- 代表函数　[`template <typename PointT> void pcl::MinCutSegmentation<PointT>::calculateUnaryPotential (int point, double& source_weight, double& sink_weight) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/min_cut_segmentation.hpp#L352)

### `projectToPlaneFromViewpoint`

`segmentation/include/pcl/segmentation/impl/organized_multi_plane_segmentation.hpp`

- 代表函数　[`template <typename PointT> pcl::PointCloud<PointT> projectToPlaneFromViewpoint (pcl::PointCloud<PointT>& cloud, Eigen::Vector4f& normal, Eigen::Vector3f& centroid, Eigen::Vector3f& vp)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/organized_multi_plane_segmentation.hpp#L49)

### `OrganizedMultiPlaneSegmentation::segment`

`segmentation/include/pcl/segmentation/impl/organized_multi_plane_segmentation.hpp`

- 代表函数　[`template<typename PointT, typename PointNT, typename PointLT> void pcl::OrganizedMultiPlaneSegmentation<PointT, PointNT, PointLT>::segment (std::vector<ModelCoefficients>& model_coefficients, std::vector<PointIndices>& inlier_indices, std::vector<Eigen::Vector4f, Eigen::aligned_allocator<Eigen::Vector4f> >& centroids, std::vector <Eigen::Matrix3f, Eigen::aligned_allocator<Eigen::Matrix3f> >& covariances, pcl::PointCloud<PointLT>& labels, std::vector<pcl::PointIndices>& label_indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/organized_multi_plane_segmentation.hpp#L82)

### `OrganizedMultiPlaneSegmentation::segment(PlanarRegion)`

`segmentation/include/pcl/segmentation/impl/organized_multi_plane_segmentation.hpp`

- 代表函数　[`template<typename PointT, typename PointNT, typename PointLT> void pcl::OrganizedMultiPlaneSegmentation<PointT, PointNT, PointLT>::segment (std::vector<PlanarRegion<PointT>, Eigen::aligned_allocator<PlanarRegion<PointT> > >& regions)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/organized_multi_plane_segmentation.hpp#L195)

### `ProgressiveMorphologicalFilter::extract`

`segmentation/include/pcl/segmentation/impl/progressive_morphological_filter.hpp`

- 代表函数　[`template <typename PointT> void pcl::ProgressiveMorphologicalFilter<PointT>::extract (Indices& ground)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/progressive_morphological_filter.hpp#L58)

### `RegionGrowing::getColoredCloud`

`segmentation/include/pcl/segmentation/impl/region_growing.hpp`

- 代表函数　[`template <typename PointT, typename NormalT> pcl::PointCloud<pcl::PointXYZRGB>::Ptr pcl::RegionGrowing<PointT, NormalT>::getColoredCloud ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/region_growing.hpp#L612)

### `RegionGrowing::getColoredCloudRGBA`

`segmentation/include/pcl/segmentation/impl/region_growing.hpp`

- 代表函数　[`template <typename PointT, typename NormalT> pcl::PointCloud<pcl::PointXYZRGBA>::Ptr pcl::RegionGrowing<PointT, NormalT>::getColoredCloudRGBA ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/region_growing.hpp#L662)

### `UnaryClassifier::convertCloud(PointXYZ)`

`segmentation/include/pcl/segmentation/impl/unary_classifier.hpp`

- 代表函数　[`template <typename PointT> void pcl::UnaryClassifier<PointT>::convertCloud (typename pcl::PointCloud<PointT>::Ptr in, pcl::PointCloud<pcl::PointXYZ>::Ptr out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/unary_classifier.hpp#L79)

### `UnaryClassifier::convertCloud(PointXYZRGBL)`

`segmentation/include/pcl/segmentation/impl/unary_classifier.hpp`

- 代表函数　[`template <typename PointT> void pcl::UnaryClassifier<PointT>::convertCloud (typename pcl::PointCloud<PointT>::Ptr in, pcl::PointCloud<pcl::PointXYZRGBL>::Ptr out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/unary_classifier.hpp#L100)

### `UnaryClassifier::getCloudWithLabel`

`segmentation/include/pcl/segmentation/impl/unary_classifier.hpp`

- 代表函数　[`template <typename PointT> void pcl::UnaryClassifier<PointT>::getCloudWithLabel (typename pcl::PointCloud<PointT>::Ptr in, pcl::PointCloud<pcl::PointXYZ>::Ptr out, int label_num)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/unary_classifier.hpp#L160)

### `UnaryClassifier::assignLabels`

`segmentation/include/pcl/segmentation/impl/unary_classifier.hpp`

- 代表函数　[`template <typename PointT> void pcl::UnaryClassifier<PointT>::assignLabels (pcl::Indices &indi, std::vector<float> &dist, int n_feature_means, float feature_threshold, pcl::PointCloud<pcl::PointXYZRGBL>::Ptr out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/unary_classifier.hpp#L320)

### `segmentation::grabcut::learnGMMs`

`segmentation/src/grabcut_segmentation.cpp`

- 代表函数　[`void pcl::segmentation::grabcut::learnGMMs (const Image& image, const Indices& indices, const std::vector<SegmentationValue>& hard_segmentation, std::vector<std::size_t>& components, GMM& background_GMM, GMM& foreground_GMM)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/src/grabcut_segmentation.cpp#L787)
