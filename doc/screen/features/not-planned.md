# 不做优化

本组共 577 个函数定义

[模块总览](report.md) · [逐文件覆盖](coverage.md)

## features/include/pcl/features/3dsc.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::ShapeContext3DEstimation::ShapeContext3DEstimation (bool random = false)` | [`features/include/pcl/features/3dsc.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/3dsc.h#L95) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::ShapeContext3DEstimation::~ShapeContext3DEstimation() override = default` | [`features/include/pcl/features/3dsc.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/3dsc.h#L116) | — | 显式默认定义，未提供自有计算体。 |
| `inline std::size_t pcl::ShapeContext3DEstimation::getAzimuthBins ()` | [`features/include/pcl/features/3dsc.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/3dsc.h#L122) | — | 仅返回 `azimuth_bins_` 的当前值。 |
| `inline std::size_t pcl::ShapeContext3DEstimation::getElevationBins ()` | [`features/include/pcl/features/3dsc.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/3dsc.h#L129) | — | 仅返回 `elevation_bins_` 的当前值。 |
| `inline std::size_t pcl::ShapeContext3DEstimation::getRadiusBins ()` | [`features/include/pcl/features/3dsc.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/3dsc.h#L136) | — | 仅返回 `radius_bins_` 的当前值。 |
| `inline void pcl::ShapeContext3DEstimation::setMinimalRadius (double radius)` | [`features/include/pcl/features/3dsc.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/3dsc.h#L142) | — | 仅更新 `min_radius_`，无逐项遍历。 |
| `inline double pcl::ShapeContext3DEstimation::getMinimalRadius ()` | [`features/include/pcl/features/3dsc.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/3dsc.h#L146) | — | 仅返回 `min_radius_` 的当前值。 |
| `inline void pcl::ShapeContext3DEstimation::setPointDensityRadius (double radius)` | [`features/include/pcl/features/3dsc.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/3dsc.h#L153) | — | 仅更新 `point_density_radius_`，无逐项遍历。 |
| `inline double pcl::ShapeContext3DEstimation::getPointDensityRadius ()` | [`features/include/pcl/features/3dsc.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/3dsc.h#L157) | — | 仅返回 `point_density_radius_` 的当前值。 |
| `inline float pcl::ShapeContext3DEstimation::rnd ()` | [`features/include/pcl/features/3dsc.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/3dsc.h#L227) | — | 本层调用 `rng_dist_`，没有独立的批量读写。 |

## features/include/pcl/features/board.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::BOARDLocalReferenceFrameEstimation::BOARDLocalReferenceFrameEstimation ()` | [`features/include/pcl/features/board.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/board.h#L65) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::BOARDLocalReferenceFrameEstimation::~BOARDLocalReferenceFrameEstimation () override = default` | [`features/include/pcl/features/board.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/board.h#L72) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::BOARDLocalReferenceFrameEstimation::setTangentRadius (float radius)` | [`features/include/pcl/features/board.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/board.h#L80) | — | 仅更新 `tangent_radius_`，无逐项遍历。 |
| `inline float pcl::BOARDLocalReferenceFrameEstimation::getTangentRadius () const` | [`features/include/pcl/features/board.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/board.h#L90) | — | 仅返回 `tangent_radius_` 的当前值。 |
| `inline void pcl::BOARDLocalReferenceFrameEstimation::setFindHoles (bool find_holes)` | [`features/include/pcl/features/board.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/board.h#L101) | — | 仅更新 `find_holes_`，无逐项遍历。 |
| `inline bool pcl::BOARDLocalReferenceFrameEstimation::getFindHoles () const` | [`features/include/pcl/features/board.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/board.h#L112) | — | 仅返回 `find_holes_` 的当前值。 |
| `inline void pcl::BOARDLocalReferenceFrameEstimation::setMarginThresh (float margin_thresh)` | [`features/include/pcl/features/board.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/board.h#L122) | — | 仅更新 `margin_thresh_`，无逐项遍历。 |
| `inline float pcl::BOARDLocalReferenceFrameEstimation::getMarginThresh () const` | [`features/include/pcl/features/board.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/board.h#L132) | — | 仅返回 `margin_thresh_` 的当前值。 |
| `void pcl::BOARDLocalReferenceFrameEstimation::setCheckMarginArraySize (int size)` | [`features/include/pcl/features/board.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/board.h#L142) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `inline int pcl::BOARDLocalReferenceFrameEstimation::getCheckMarginArraySize () const` | [`features/include/pcl/features/board.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/board.h#L167) | — | 仅返回 `check_margin_array_size_` 的当前值。 |
| `inline void pcl::BOARDLocalReferenceFrameEstimation::setHoleSizeProbThresh (float prob_thresh)` | [`features/include/pcl/features/board.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/board.h#L178) | — | 仅更新 `hole_size_prob_thresh_`，无逐项遍历。 |
| `inline float pcl::BOARDLocalReferenceFrameEstimation::getHoleSizeProbThresh () const` | [`features/include/pcl/features/board.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/board.h#L189) | — | 仅返回 `hole_size_prob_thresh_` 的当前值。 |
| `inline void pcl::BOARDLocalReferenceFrameEstimation::setSteepThresh (float steep_thresh)` | [`features/include/pcl/features/board.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/board.h#L200) | — | 仅更新 `steep_thresh_`，无逐项遍历。 |
| `inline float pcl::BOARDLocalReferenceFrameEstimation::getSteepThresh () const` | [`features/include/pcl/features/board.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/board.h#L211) | — | 仅返回 `steep_thresh_` 的当前值。 |
| `void pcl::BOARDLocalReferenceFrameEstimation::resetData ()` | [`features/include/pcl/features/board.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/board.h#L230) | — | 本层调用 `setCheckMarginArraySize`，没有独立的批量读写。 |
| `inline bool pcl::BOARDLocalReferenceFrameEstimation::areEquals (float val1, float val2, float zero_float_eps = 1E-8f) const` | [`features/include/pcl/features/board.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/board.h#L320) | — | 本层调用 `abs`，没有独立的批量读写。 |

## features/include/pcl/features/boundary.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::BoundaryEstimation::BoundaryEstimation ()` | [`features/include/pcl/features/boundary.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/boundary.h#L104) | — | 仅更新 `feature_name_`，无逐项遍历。 |
| `inline void pcl::BoundaryEstimation::setAngleThreshold (float angle)` | [`features/include/pcl/features/boundary.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/boundary.h#L142) | — | 仅更新 `angle_threshold_`，无逐项遍历。 |
| `inline float pcl::BoundaryEstimation::getAngleThreshold () const` | [`features/include/pcl/features/boundary.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/boundary.h#L149) | — | 仅返回 `angle_threshold_` 的当前值。 |
| `inline void pcl::BoundaryEstimation::getCoordinateSystemOnPlane (const PointNT &p_coeff, Eigen::Vector4f &u, Eigen::Vector4f &v) const` | [`features/include/pcl/features/boundary.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/boundary.h#L160) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |

## features/include/pcl/features/brisk_2d.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline void pcl::BRISK2DEstimation::setRotationInvariance (const bool enable)` | [`features/include/pcl/features/brisk_2d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/brisk_2d.h#L91) | — | 仅更新 `rotation_invariance_enabled_`，无逐项遍历。 |
| `inline void pcl::BRISK2DEstimation::setScaleInvariance (const bool enable)` | [`features/include/pcl/features/brisk_2d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/brisk_2d.h#L100) | — | 仅更新 `scale_invariance_enabled_`，无逐项遍历。 |
| `inline void pcl::BRISK2DEstimation::setInputCloud (const PointCloudInTConstPtr & cloud)` | [`features/include/pcl/features/brisk_2d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/brisk_2d.h#L109) | — | 仅更新 `input_cloud_`，无逐项遍历。 |
| `inline void pcl::BRISK2DEstimation::setKeypoints (const KeypointPointCloudTPtr &keypoints)` | [`features/include/pcl/features/brisk_2d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/brisk_2d.h#L118) | — | 仅更新 `keypoints_`，无逐项遍历。 |

## features/include/pcl/features/crh.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::CRHEstimation::CRHEstimation ()` | [`features/include/pcl/features/crh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/crh.h#L78) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `inline void pcl::CRHEstimation::setViewPoint (float vpx, float vpy, float vpz)` | [`features/include/pcl/features/crh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/crh.h#L89) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::CRHEstimation::getViewPoint (float &vpx, float &vpy, float &vpz)` | [`features/include/pcl/features/crh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/crh.h#L102) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::CRHEstimation::setCentroid (Eigen::Vector4f & centroid)` | [`features/include/pcl/features/crh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/crh.h#L110) | — | 仅更新 `centroid_`，无逐项遍历。 |

## features/include/pcl/features/cvfh.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::CVFHEstimation::CVFHEstimation ()` | [`features/include/pcl/features/cvfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/cvfh.h#L82) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `inline void pcl::CVFHEstimation::setViewPoint (float vpx, float vpy, float vpz)` | [`features/include/pcl/features/cvfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/cvfh.h#L110) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::CVFHEstimation::setRadiusNormals (float radius_normals)` | [`features/include/pcl/features/cvfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/cvfh.h#L121) | — | 仅更新 `radius_normals_`，无逐项遍历。 |
| `inline void pcl::CVFHEstimation::getViewPoint (float &vpx, float &vpy, float &vpz)` | [`features/include/pcl/features/cvfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/cvfh.h#L132) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::CVFHEstimation::getCentroidClusters (std::vector<Eigen::Vector3f, Eigen::aligned_allocator<Eigen::Vector3f> > & centroids)` | [`features/include/pcl/features/cvfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/cvfh.h#L143) | — | 本层调用 `insert`，没有独立的批量读写。 |
| `inline void pcl::CVFHEstimation::getCentroidNormalClusters (std::vector<Eigen::Vector3f, Eigen::aligned_allocator<Eigen::Vector3f> > & centroids)` | [`features/include/pcl/features/cvfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/cvfh.h#L153) | — | 逐项维护邻接或分组状态，下一次访问随已有结果变化。 |
| `inline void pcl::CVFHEstimation::setClusterTolerance (float d)` | [`features/include/pcl/features/cvfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/cvfh.h#L164) | — | 仅更新 `cluster_tolerance_`，无逐项遍历。 |
| `inline void pcl::CVFHEstimation::setEPSAngleThreshold (float d)` | [`features/include/pcl/features/cvfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/cvfh.h#L173) | — | 仅更新 `eps_angle_threshold_`，无逐项遍历。 |
| `inline void pcl::CVFHEstimation::setCurvatureThreshold (float d)` | [`features/include/pcl/features/cvfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/cvfh.h#L182) | — | 仅更新 `curv_threshold_`，无逐项遍历。 |
| `inline void pcl::CVFHEstimation::setMinPoints (std::size_t min)` | [`features/include/pcl/features/cvfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/cvfh.h#L191) | — | 仅更新 `min_points_`，无逐项遍历。 |
| `inline void pcl::CVFHEstimation::setNormalizeBins (bool normalize)` | [`features/include/pcl/features/cvfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/cvfh.h#L200) | — | 仅更新 `normalize_bins_`，无逐项遍历。 |

## features/include/pcl/features/don.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::DifferenceOfNormalsEstimation::DifferenceOfNormalsEstimation ()` | [`features/include/pcl/features/don.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/don.h#L84) | — | 仅更新 `feature_name_`，无逐项遍历。 |
| `pcl::DifferenceOfNormalsEstimation::~DifferenceOfNormalsEstimation () override = default` | [`features/include/pcl/features/don.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/don.h#L89) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::DifferenceOfNormalsEstimation::setNormalScaleSmall (const PointCloudNConstPtr &normals)` | [`features/include/pcl/features/don.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/don.h#L95) | — | 仅更新 `input_normals_small_`，无逐项遍历。 |
| `inline void pcl::DifferenceOfNormalsEstimation::setNormalScaleLarge (const PointCloudNConstPtr &normals)` | [`features/include/pcl/features/don.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/don.h#L105) | — | 仅更新 `input_normals_large_`，无逐项遍历。 |
| `void pcl::DifferenceOfNormalsEstimation::compute (PointCloudOut &)` | [`features/include/pcl/features/don.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/don.h#L128) | — | 函数体为空，仅保留接口或初始化列表。 |

## features/include/pcl/features/esf.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::ESFEstimation::ESFEstimation ()` | [`features/include/pcl/features/esf.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/esf.h#L78) | — | 按 `i < GRIDSIZE` 逐项处理，暂未识别出可省去的独立数值操作或数据重排。 |

## features/include/pcl/features/feature.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::Feature::Feature ()` | [`features/include/pcl/features/feature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/feature.h#L131) | — | 函数体为空，仅保留接口或初始化列表。 |
| `inline void pcl::Feature::setSearchSurface (const PointCloudInConstPtr &cloud)` | [`features/include/pcl/features/feature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/feature.h#L145) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline PointCloudInConstPtr pcl::Feature::getSearchSurface () const` | [`features/include/pcl/features/feature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/feature.h#L154) | — | 仅返回 `surface_` 的当前值。 |
| `inline void pcl::Feature::setSearchMethod (const KdTreePtr &tree)` | [`features/include/pcl/features/feature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/feature.h#L163) | — | 仅更新 `tree_`，无逐项遍历。 |
| `inline KdTreePtr pcl::Feature::getSearchMethod () const` | [`features/include/pcl/features/feature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/feature.h#L167) | — | 仅返回 `tree_` 的当前值。 |
| `inline double pcl::Feature::getSearchParameter () const` | [`features/include/pcl/features/feature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/feature.h#L174) | — | 仅返回 `search_parameter_` 的当前值。 |
| `inline void pcl::Feature::setKSearch (int k)` | [`features/include/pcl/features/feature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/feature.h#L183) | — | 仅更新 `k_`，无逐项遍历。 |
| `inline int pcl::Feature::getKSearch () const` | [`features/include/pcl/features/feature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/feature.h#L187) | — | 仅返回 `k_` 的当前值。 |
| `inline void pcl::Feature::setRadiusSearch (double radius)` | [`features/include/pcl/features/feature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/feature.h#L197) | — | 仅更新 `search_radius_`，无逐项遍历。 |
| `inline double pcl::Feature::getRadiusSearch () const` | [`features/include/pcl/features/feature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/feature.h#L204) | — | 仅返回 `search_radius_` 的当前值。 |
| `inline const std::string& pcl::Feature::getClassName () const` | [`features/include/pcl/features/feature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/feature.h#L243) | — | 仅返回 `feature_name_` 的当前值。 |
| `inline int pcl::Feature::searchForNeighbors (std::size_t index, double parameter, pcl::Indices &indices, std::vector<float> &distances) const` | [`features/include/pcl/features/feature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/feature.h#L267) | — | 本层调用 `search_method_surface_`，没有独立的批量读写。 |
| `inline int pcl::Feature::searchForNeighbors (const PointCloudIn &cloud, std::size_t index, double parameter, pcl::Indices &indices, std::vector<float> &distances) const` | [`features/include/pcl/features/feature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/feature.h#L285) | — | 本层调用 `search_method_surface_`，没有独立的批量读写。 |
| `pcl::FeatureFromNormals::FeatureFromNormals ()` | [`features/include/pcl/features/feature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/feature.h#L329) | — | 函数体为空，仅保留接口或初始化列表。 |
| `inline void pcl::FeatureFromNormals::setInputNormals (const PointCloudNConstPtr &normals)` | [`features/include/pcl/features/feature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/feature.h#L338) | — | 仅更新 `normals_`，无逐项遍历。 |
| `inline PointCloudNConstPtr pcl::FeatureFromNormals::getInputNormals () const` | [`features/include/pcl/features/feature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/feature.h#L342) | — | 仅返回 `normals_` 的当前值。 |
| `pcl::FeatureFromLabels::FeatureFromLabels ()` | [`features/include/pcl/features/feature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/feature.h#L386) | — | 仅更新 `k_`，无逐项遍历。 |
| `inline void pcl::FeatureFromLabels::setInputLabels (const PointCloudLConstPtr &labels)` | [`features/include/pcl/features/feature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/feature.h#L397) | — | 仅更新 `labels_`，无逐项遍历。 |
| `inline PointCloudLConstPtr pcl::FeatureFromLabels::getInputLabels () const` | [`features/include/pcl/features/feature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/feature.h#L404) | — | 仅返回 `labels_` 的当前值。 |
| `pcl::FeatureWithLocalReferenceFrames::FeatureWithLocalReferenceFrames ()` | [`features/include/pcl/features/feature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/feature.h#L447) | — | 函数体为空，仅保留接口或初始化列表。 |
| `virtual pcl::FeatureWithLocalReferenceFrames::~FeatureWithLocalReferenceFrames() = default` | [`features/include/pcl/features/feature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/feature.h#L450) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::FeatureWithLocalReferenceFrames::setInputReferenceFrames (const PointCloudLRFConstPtr &frames)` | [`features/include/pcl/features/feature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/feature.h#L459) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline PointCloudLRFConstPtr pcl::FeatureWithLocalReferenceFrames::getInputReferenceFrames () const` | [`features/include/pcl/features/feature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/feature.h#L467) | — | 仅返回 `frames_` 的当前值。 |

## features/include/pcl/features/flare.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::FLARELocalReferenceFrameEstimation::FLARELocalReferenceFrameEstimation ()` | [`features/include/pcl/features/flare.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/flare.h#L92) | — | 仅更新 `feature_name_`，无逐项遍历。 |
| `inline void pcl::FLARELocalReferenceFrameEstimation::setTangentRadius (float radius)` | [`features/include/pcl/features/flare.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/flare.h#L106) | — | 仅更新 `tangent_radius_`，无逐项遍历。 |
| `inline float pcl::FLARELocalReferenceFrameEstimation::getTangentRadius () const` | [`features/include/pcl/features/flare.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/flare.h#L116) | — | 仅返回 `tangent_radius_` 的当前值。 |
| `inline void pcl::FLARELocalReferenceFrameEstimation::setMarginThresh (float margin_thresh)` | [`features/include/pcl/features/flare.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/flare.h#L126) | — | 仅更新 `margin_thresh_`，无逐项遍历。 |
| `inline float pcl::FLARELocalReferenceFrameEstimation::getMarginThresh () const` | [`features/include/pcl/features/flare.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/flare.h#L136) | — | 仅返回 `margin_thresh_` 的当前值。 |
| `inline void pcl::FLARELocalReferenceFrameEstimation::setMinNeighboursForNormalAxis (int min_neighbors_for_normal_axis)` | [`features/include/pcl/features/flare.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/flare.h#L147) | — | 仅更新 `min_neighbors_for_normal_axis_`，无逐项遍历。 |
| `inline int pcl::FLARELocalReferenceFrameEstimation::getMinNeighboursForNormalAxis () const` | [`features/include/pcl/features/flare.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/flare.h#L157) | — | 仅返回 `min_neighbors_for_normal_axis_` 的当前值。 |
| `inline void pcl::FLARELocalReferenceFrameEstimation::setMinNeighboursForTangentAxis (int min_neighbors_for_tangent_axis)` | [`features/include/pcl/features/flare.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/flare.h#L168) | — | 仅更新 `min_neighbors_for_tangent_axis_`，无逐项遍历。 |
| `inline int pcl::FLARELocalReferenceFrameEstimation::getMinNeighboursForTangentAxis () const` | [`features/include/pcl/features/flare.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/flare.h#L178) | — | 仅返回 `min_neighbors_for_tangent_axis_` 的当前值。 |
| `inline void pcl::FLARELocalReferenceFrameEstimation::setSearchSampledSurface(const PointCloudInConstPtr &cloud)` | [`features/include/pcl/features/flare.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/flare.h#L192) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline const PointCloudInConstPtr& pcl::FLARELocalReferenceFrameEstimation::getSearchSampledSurface() const` | [`features/include/pcl/features/flare.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/flare.h#L200) | — | 仅返回 `sampled_surface_` 的当前值。 |
| `inline void pcl::FLARELocalReferenceFrameEstimation::setSearchMethodForSampledSurface (const KdTreePtr &tree)` | [`features/include/pcl/features/flare.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/flare.h#L209) | — | 仅更新 `sampled_tree_`，无逐项遍历。 |
| `inline const KdTreePtr& pcl::FLARELocalReferenceFrameEstimation::getSearchMethodForSampledSurface () const` | [`features/include/pcl/features/flare.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/flare.h#L213) | — | 仅返回 `sampled_tree_` 的当前值。 |
| `inline const std::vector<SignedDistanceT> & pcl::FLARELocalReferenceFrameEstimation::getSignedDistancesFromHighestPoints () const` | [`features/include/pcl/features/flare.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/flare.h#L220) | — | 仅返回 `signed_distances_from_highest_points_` 的当前值。 |

## features/include/pcl/features/fpfh.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::FPFHEstimation::FPFHEstimation ()` | [`features/include/pcl/features/fpfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/fpfh.h#L96) | — | 仅更新 `feature_name_`，无逐项遍历。 |
| `inline void pcl::FPFHEstimation::setNrSubdivisions (int nr_bins_f1, int nr_bins_f2, int nr_bins_f3)` | [`features/include/pcl/features/fpfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/fpfh.h#L159) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::FPFHEstimation::getNrSubdivisions (int &nr_bins_f1, int &nr_bins_f2, int &nr_bins_f3)` | [`features/include/pcl/features/fpfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/fpfh.h#L172) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |

## features/include/pcl/features/fpfh_omp.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::FPFHEstimationOMP::FPFHEstimationOMP (unsigned int nr_threads = 0)` | [`features/include/pcl/features/fpfh_omp.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/fpfh_omp.h#L97) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |

## features/include/pcl/features/gasd.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::GASDEstimation::GASDEstimation (const Eigen::Vector3f &view_direction = Eigen::Vector3f (0.0f, 0.0f, 1.0f), const std::size_t shape_half_grid_size = 4, const std::size_t shape_hists_size = 1, const HistogramInterpolationMethod shape_interp = INTERP_TRILINEAR)` | [`features/include/pcl/features/gasd.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/gasd.h#L89) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `inline void pcl::GASDEstimation::setViewDirection (const Eigen::Vector3f &dir)` | [`features/include/pcl/features/gasd.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/gasd.h#L106) | — | 仅更新 `view_direction_`，无逐项遍历。 |
| `inline void pcl::GASDEstimation::setShapeHalfGridSize (const std::size_t shgs)` | [`features/include/pcl/features/gasd.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/gasd.h#L115) | — | 仅更新 `shape_half_grid_size_`，无逐项遍历。 |
| `inline void pcl::GASDEstimation::setShapeHistsSize (const std::size_t shs)` | [`features/include/pcl/features/gasd.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/gasd.h#L126) | — | 仅更新 `shape_hists_size_`，无逐项遍历。 |
| `inline void pcl::GASDEstimation::setShapeHistsInterpMethod (const HistogramInterpolationMethod interp)` | [`features/include/pcl/features/gasd.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/gasd.h#L135) | — | 仅更新 `shape_interp_`，无逐项遍历。 |
| `const Eigen::Matrix4f& pcl::GASDEstimation::getTransform () const` | [`features/include/pcl/features/gasd.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/gasd.h#L144) | — | 仅返回 `transform_` 的当前值。 |
| `pcl::GASDColorEstimation::GASDColorEstimation (const Eigen::Vector3f &view_direction = Eigen::Vector3f (0.0f, 0.0f, 1.0f), const std::size_t shape_half_grid_size = 3, const std::size_t shape_hists_size = 1, const std::size_t color_half_grid_size = 2, const std::size_t color_hists_size = 12, const HistogramInterpolationMethod shape_interp = INTERP_NONE, const HistogramInterpolationMethod color_interp = INTERP_NONE)` | [`features/include/pcl/features/gasd.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/gasd.h#L273) | — | 仅更新 `feature_name_`，无逐项遍历。 |
| `inline void pcl::GASDColorEstimation::setColorHalfGridSize (const std::size_t chgs)` | [`features/include/pcl/features/gasd.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/gasd.h#L291) | — | 仅更新 `color_half_grid_size_`，无逐项遍历。 |
| `inline void pcl::GASDColorEstimation::setColorHistsSize (const std::size_t chs)` | [`features/include/pcl/features/gasd.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/gasd.h#L300) | — | 仅更新 `color_hists_size_`，无逐项遍历。 |
| `inline void pcl::GASDColorEstimation::setColorHistsInterpMethod (const HistogramInterpolationMethod interp)` | [`features/include/pcl/features/gasd.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/gasd.h#L309) | — | 仅更新 `color_interp_`，无逐项遍历。 |

## features/include/pcl/features/gfpfh.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::GFPFHEstimation::GFPFHEstimation ()` | [`features/include/pcl/features/gfpfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/gfpfh.h#L84) | — | 仅更新 `feature_name_`，无逐项遍历。 |
| `inline void pcl::GFPFHEstimation::setOctreeLeafSize (double size)` | [`features/include/pcl/features/gfpfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/gfpfh.h#L93) | — | 仅更新 `octree_leaf_size_`，无逐项遍历。 |
| `inline double pcl::GFPFHEstimation::getOctreeLeafSize ()` | [`features/include/pcl/features/gfpfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/gfpfh.h#L97) | — | 仅返回 `octree_leaf_size_` 的当前值。 |
| `inline std::uint32_t pcl::GFPFHEstimation::emptyLabel () const` | [`features/include/pcl/features/gfpfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/gfpfh.h#L101) | — | 仅返回 `0` 的当前值。 |
| `inline std::uint32_t pcl::GFPFHEstimation::getNumberOfClasses () const` | [`features/include/pcl/features/gfpfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/gfpfh.h#L105) | — | 仅返回 `number_of_classes_` 的当前值。 |
| `inline void pcl::GFPFHEstimation::setNumberOfClasses (std::uint32_t n)` | [`features/include/pcl/features/gfpfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/gfpfh.h#L111) | — | 仅更新 `number_of_classes_`，无逐项遍历。 |
| `inline int pcl::GFPFHEstimation::descriptorSize () const` | [`features/include/pcl/features/gfpfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/gfpfh.h#L115) | — | 仅返回 `descriptor_size_` 的当前值。 |

## features/include/pcl/features/grsd.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::GRSDEstimation::GRSDEstimation ()` | [`features/include/pcl/features/grsd.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/grsd.h#L90) | — | 仅更新 `feature_name_`，无逐项遍历。 |
| `inline void pcl::GRSDEstimation::setRadiusSearch (double radius)` | [`features/include/pcl/features/grsd.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/grsd.h#L100) | — | 仅更新 `width_`，无逐项遍历。 |
| `inline double pcl::GRSDEstimation::getRadiusSearch () const` | [`features/include/pcl/features/grsd.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/grsd.h#L106) | — | 仅返回 `search_radius_` 的当前值。 |
| `inline void pcl::GRSDEstimation::setNrSubdivisions (int nr_subdiv)` | [`features/include/pcl/features/grsd.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/grsd.h#L114) | — | 仅更新 `rsd_nr_subdiv_`，无逐项遍历。 |
| `inline void pcl::GRSDEstimation::setPlaneRadius (double plane_radius)` | [`features/include/pcl/features/grsd.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/grsd.h#L122) | — | 仅更新 `rsd_plane_radius_`，无逐项遍历。 |

## features/include/pcl/features/impl/3dsc.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointInT, typename PointNT, typename PointOutT> void pcl::ShapeContext3DEstimation<PointInT, PointNT, PointOutT>::computeFeature (PointCloudOut &output)` | [`features/include/pcl/features/impl/3dsc.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/3dsc.hpp#L258) | — | 循环围绕 `computePoint` 的逐项结果组织，未识别出可单独合批的后处理。 |

## features/include/pcl/features/impl/board.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template<typename PointInT, typename PointNT, typename PointOutT> void pcl::BOARDLocalReferenceFrameEstimation<PointInT, PointNT, PointOutT>::directedOrthogonalAxis ( Eigen::Vector3f const &axis, Eigen::Vector3f const &axis_origin, Eigen::Vector3f const &point, Eigen::Vector3f &directed_ortho_axis)` | [`features/include/pcl/features/impl/board.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/board.hpp#L47) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template<typename PointInT, typename PointNT, typename PointOutT> void pcl::BOARDLocalReferenceFrameEstimation<PointInT, PointNT, PointOutT>::projectPointOnPlane ( Eigen::Vector3f const &point, Eigen::Vector3f const &origin_point, Eigen::Vector3f const &plane_normal, Eigen::Vector3f &projected_point)` | [`features/include/pcl/features/impl/board.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/board.hpp#L65) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template<typename PointInT, typename PointNT, typename PointOutT> float pcl::BOARDLocalReferenceFrameEstimation<PointInT, PointNT, PointOutT>::getAngleBetweenUnitVectors ( Eigen::Vector3f const &v1, Eigen::Vector3f const &v2, Eigen::Vector3f const &axis)` | [`features/include/pcl/features/impl/board.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/board.hpp#L82) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template<typename PointInT, typename PointNT, typename PointOutT> void pcl::BOARDLocalReferenceFrameEstimation<PointInT, PointNT, PointOutT>::randomOrthogonalAxis ( Eigen::Vector3f const &axis, Eigen::Vector3f &rand_ortho_axis)` | [`features/include/pcl/features/impl/board.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/board.hpp#L98) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template<typename PointInT, typename PointNT, typename PointOutT> void pcl::BOARDLocalReferenceFrameEstimation<PointInT, PointNT, PointOutT>::planeFitting ( Eigen::Matrix<float, Eigen::Dynamic, 3> const &points, Eigen::Vector3f &center, Eigen::Vector3f &norm)` | [`features/include/pcl/features/impl/board.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/board.hpp#L129) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template<typename PointInT, typename PointNT, typename PointOutT> float pcl::BOARDLocalReferenceFrameEstimation<PointInT, PointNT, PointOutT>::computePointLRF (const int &index, Eigen::Matrix3f &lrf)` | [`features/include/pcl/features/impl/board.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/board.hpp#L182) | — | 循环围绕 `searchForNeighbors` 的逐项结果组织，未识别出可单独合批的后处理。 |
| `template<typename PointInT, typename PointNT, typename PointOutT> void pcl::BOARDLocalReferenceFrameEstimation<PointInT, PointNT, PointOutT>::computeFeature (PointCloudOut &output)` | [`features/include/pcl/features/impl/board.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/board.hpp#L568) | — | 按数据选择邻域或桶位置，同址更新和边界分支限制直接合批。 |

## features/include/pcl/features/impl/boundary.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointInT, typename PointNT, typename PointOutT> void pcl::BoundaryEstimation<PointInT, PointNT, PointOutT>::setNumberOfThreads( unsigned int nr_threads)` | [`features/include/pcl/features/impl/boundary.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/boundary.hpp#L53) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename PointInT, typename PointNT, typename PointOutT> void pcl::BoundaryEstimation<PointInT, PointNT, PointOutT>::computeFeature (PointCloudOut &output)` | [`features/include/pcl/features/impl/boundary.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/boundary.hpp#L140) | — | 循环围绕 `searchForNeighbors` 的逐项结果组织，未识别出可单独合批的后处理。 |

## features/include/pcl/features/impl/brisk_2d.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointInT, typename PointOutT, typename KeypointT, typename IntensityT> pcl::BRISK2DEstimation<PointInT, PointOutT, KeypointT, IntensityT>::BRISK2DEstimation ()` | [`features/include/pcl/features/impl/brisk_2d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/brisk_2d.hpp#L49) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `template <typename PointInT, typename PointOutT, typename KeypointT, typename IntensityT> pcl::BRISK2DEstimation<PointInT, PointOutT, KeypointT, IntensityT>::~BRISK2DEstimation ()` | [`features/include/pcl/features/impl/brisk_2d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/brisk_2d.hpp#L83) | — | 释放对象资源，未承担逐元素数值变换。 |
| `template <typename PointInT, typename PointOutT, typename KeypointT, typename IntensityT> void pcl::BRISK2DEstimation<PointInT, PointOutT, KeypointT, IntensityT>::generateKernel ( std::vector<float> &radius_list, std::vector<int> &number_list, float d_max, float d_min, std::vector<int> index_change)` | [`features/include/pcl/features/impl/brisk_2d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/brisk_2d.hpp#L93) | — | 按数据选择邻域或桶位置，同址更新和边界分支限制直接合批。 |
| `template <typename PointInT, typename PointOutT, typename KeypointT, typename IntensityT> bool pcl::BRISK2DEstimation<PointInT, PointOutT, KeypointT, IntensityT>::RoiPredicate ( const float min_x, const float min_y, const float max_x, const float max_y, const KeypointT& pt)` | [`features/include/pcl/features/impl/brisk_2d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/brisk_2d.hpp#L429) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## features/include/pcl/features/impl/cppf.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointInT, typename PointNT, typename PointOutT> pcl::CPPFEstimation<PointInT, PointNT, PointOutT>::CPPFEstimation ()` | [`features/include/pcl/features/impl/cppf.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/cppf.hpp#L49) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |

## features/include/pcl/features/impl/cvfh.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template<typename PointInT, typename PointNT, typename PointOutT> void pcl::CVFHEstimation<PointInT, PointNT, PointOutT>::compute (PointCloudOut &output)` | [`features/include/pcl/features/impl/cvfh.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/cvfh.hpp#L50) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template<typename PointInT, typename PointNT, typename PointOutT> void pcl::CVFHEstimation<PointInT, PointNT, PointOutT>::extractEuclideanClustersSmooth ( const pcl::PointCloud<pcl::PointNormal> &cloud, const pcl::PointCloud<pcl::PointNormal> &normals, float tolerance, const pcl::search::Search<pcl::PointNormal>::Ptr &tree, std::vector<pcl::PointIndices> &clusters, double eps_angle, unsigned int min_pts_per_cluster, unsigned int max_pts_per_cluster)` | [`features/include/pcl/features/impl/cvfh.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/cvfh.hpp#L73) | — | 邻居通过后会加入当前扩展队列并影响后续访问。 |
| `template<typename PointInT, typename PointNT, typename PointOutT> void pcl::CVFHEstimation<PointInT, PointNT, PointOutT>::computeFeature (PointCloudOut &output)` | [`features/include/pcl/features/impl/cvfh.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/cvfh.hpp#L194) | — | 循环围绕 `compute3DCentroid` 的逐项结果组织，未识别出可单独合批的后处理。 |

## features/include/pcl/features/impl/don.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointInT, typename PointNT, typename PointOutT> bool pcl::DifferenceOfNormalsEstimation<PointInT, PointNT, PointOutT>::initCompute ()` | [`features/include/pcl/features/impl/don.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/don.hpp#L43) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## features/include/pcl/features/impl/esf.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointInT, typename PointOutT> int pcl::ESFEstimation<PointInT, PointOutT>::lci ( const int x1, const int y1, const int z1, const int x2, const int y2, const int z2, float &ratio, int &incnt, int &pointcount)` | [`features/include/pcl/features/impl/esf.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/esf.hpp#L305) | — | 按 `i<l` 逐项处理，暂未识别出可省去的独立数值操作或数据重排。 |
| `template<typename PointInT, typename PointOutT> void pcl::ESFEstimation<PointInT, PointOutT>::compute (PointCloudOut &output)` | [`features/include/pcl/features/impl/esf.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/esf.hpp#L505) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename PointInT, typename PointOutT> void pcl::ESFEstimation<PointInT, PointOutT>::computeFeature (PointCloudOut &output)` | [`features/include/pcl/features/impl/esf.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/esf.hpp#L533) | — | 按数据选择邻域或桶位置，同址更新和边界分支限制直接合批。 |

## features/include/pcl/features/impl/feature.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline void pcl::solvePlaneParameters (const Eigen::Matrix3f &covariance_matrix, const Eigen::Vector4f &point, Eigen::Vector4f &plane_parameters, float &curvature)` | [`features/include/pcl/features/impl/feature.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/feature.hpp#L51) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `inline void pcl::solvePlaneParameters (const Eigen::Matrix3f &covariance_matrix, float &nx, float &ny, float &nz, float &curvature)` | [`features/include/pcl/features/impl/feature.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/feature.hpp#L64) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template <typename PointInT, typename PointOutT> bool pcl::Feature<PointInT, PointOutT>::initCompute ()` | [`features/include/pcl/features/impl/feature.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/feature.hpp#L94) | — | 本层调用 `initCompute`，没有独立的批量读写。 |
| `template <typename PointInT, typename PointOutT> bool pcl::Feature<PointInT, PointOutT>::deinitCompute ()` | [`features/include/pcl/features/impl/feature.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/feature.hpp#L181) | — | 本层调用 `reset`，没有独立的批量读写。 |
| `template <typename PointInT, typename PointOutT> void pcl::Feature<PointInT, PointOutT>::compute (PointCloudOut &output)` | [`features/include/pcl/features/impl/feature.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/feature.hpp#L194) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename PointInT, typename PointNT, typename PointOutT> bool pcl::FeatureFromNormals<PointInT, PointNT, PointOutT>::initCompute ()` | [`features/include/pcl/features/impl/feature.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/feature.hpp#L232) | — | 本层调用 `initCompute`，没有独立的批量读写。 |
| `template <typename PointInT, typename PointLT, typename PointOutT> bool pcl::FeatureFromLabels<PointInT, PointLT, PointOutT>::initCompute ()` | [`features/include/pcl/features/impl/feature.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/feature.hpp#L265) | — | 本层调用 `initCompute`，没有独立的批量读写。 |
| `template <typename PointInT, typename PointRFT> bool pcl::FeatureWithLocalReferenceFrames<PointInT, PointRFT>::initLocalReferenceFrames (const std::size_t& indices_size, const LRFEstimationPtr& lrf_estimation)` | [`features/include/pcl/features/impl/feature.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/feature.hpp#L294) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## features/include/pcl/features/impl/flare.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template<typename PointInT, typename PointNT, typename PointOutT, typename SignedDistanceT> bool pcl::FLARELocalReferenceFrameEstimation<PointInT, PointNT, PointOutT, SignedDistanceT>::initCompute ()` | [`features/include/pcl/features/impl/flare.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/flare.hpp#L47) | — | 本层调用 `initCompute`，没有独立的批量读写。 |
| `template<typename PointInT, typename PointNT, typename PointOutT, typename SignedDistanceT> bool pcl::FLARELocalReferenceFrameEstimation<PointInT, PointNT, PointOutT, SignedDistanceT>::deinitCompute ()` | [`features/include/pcl/features/impl/flare.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/flare.hpp#L88) | — | 本层调用 `reset`，没有独立的批量读写。 |
| `template<typename PointInT, typename PointNT, typename PointOutT, typename SignedDistanceT> SignedDistanceT pcl::FLARELocalReferenceFrameEstimation<PointInT, PointNT, PointOutT, SignedDistanceT>::computePointLRF (const int index, Eigen::Matrix3f &lrf)` | [`features/include/pcl/features/impl/flare.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/flare.hpp#L107) | — | 循环围绕 `radiusSearch` 的逐项结果组织，未识别出可单独合批的后处理。 |
| `template<typename PointInT, typename PointNT, typename PointOutT, typename SignedDistanceT> void pcl::FLARELocalReferenceFrameEstimation<PointInT, PointNT, PointOutT, SignedDistanceT>::computeFeature (PointCloudOut &output)` | [`features/include/pcl/features/impl/flare.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/flare.hpp#L228) | — | 按数据选择邻域或桶位置，同址更新和边界分支限制直接合批。 |

## features/include/pcl/features/impl/fpfh.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointInT, typename PointNT, typename PointOutT> void pcl::FPFHEstimation<PointInT, PointNT, PointOutT>::computeSPFHSignatures (std::vector<int> &spfh_hist_lookup, Eigen::MatrixXf &hist_f1, Eigen::MatrixXf &hist_f2, Eigen::MatrixXf &hist_f3)` | [`features/include/pcl/features/impl/fpfh.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/fpfh.hpp#L181) | — | 循环围绕 `searchForNeighbors` 的逐项结果组织，未识别出可单独合批的后处理。 |

## features/include/pcl/features/impl/fpfh_omp.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointInT, typename PointNT, typename PointOutT> void pcl::FPFHEstimationOMP<PointInT, PointNT, PointOutT>::setNumberOfThreads (unsigned int nr_threads)` | [`features/include/pcl/features/impl/fpfh_omp.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/fpfh_omp.hpp#L51) | — | 本层调用 `omp_get_num_procs`，没有独立的批量读写。 |

## features/include/pcl/features/impl/gasd.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointInT, typename PointOutT> void pcl::GASDEstimation<PointInT, PointOutT>::compute (PointCloudOut &output)` | [`features/include/pcl/features/impl/gasd.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/gasd.hpp#L49) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename PointInT, typename PointOutT> void pcl::GASDEstimation<PointInT, PointOutT>::computeAlignmentTransform ()` | [`features/include/pcl/features/impl/gasd.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/gasd.hpp#L73) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template <typename PointInT, typename PointOutT> void pcl::GASDEstimation<PointInT, PointOutT>::addSampleToHistograms (const Eigen::Vector4f &p, const float max_coord, const std::size_t half_grid_size, const HistogramInterpolationMethod interp, const float hbin, const float hist_incr, std::vector<Eigen::VectorXf> &hists)` | [`features/include/pcl/features/impl/gasd.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/gasd.hpp#L117) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template <typename PointInT, typename PointOutT> void pcl::GASDEstimation<PointInT, PointOutT>::copyShapeHistogramsToOutput (const std::size_t grid_size, const std::size_t hists_size, const std::vector<Eigen::VectorXf> &hists, PointCloudOut &output, std::size_t &pos)` | [`features/include/pcl/features/impl/gasd.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/gasd.hpp#L229) | — | 按数据选择邻域或桶位置，同址更新和边界分支限制直接合批。 |
| `template <typename PointInT, typename PointOutT> void pcl::GASDEstimation<PointInT, PointOutT>::computeFeature (PointCloudOut &output)` | [`features/include/pcl/features/impl/gasd.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/gasd.hpp#L252) | — | 循环围绕 `transformPointCloud` 的逐项结果组织，未识别出可单独合批的后处理。 |
| `template <typename PointInT, typename PointOutT> void pcl::GASDColorEstimation<PointInT, PointOutT>::copyColorHistogramsToOutput (const std::size_t grid_size, const std::size_t hists_size, std::vector<Eigen::VectorXf> &hists, PointCloudOut &output, std::size_t &pos)` | [`features/include/pcl/features/impl/gasd.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/gasd.hpp#L312) | — | 按数据选择邻域或桶位置，同址更新和边界分支限制直接合批。 |
| `template <typename PointInT, typename PointOutT> void pcl::GASDColorEstimation<PointInT, PointOutT>::computeFeature (PointCloudOut &output)` | [`features/include/pcl/features/impl/gasd.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/gasd.hpp#L338) | — | 循环围绕 `computeFeature` 的逐项结果组织，未识别出可单独合批的后处理。 |

## features/include/pcl/features/impl/gfpfh.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template<typename PointInT, typename PointNT, typename PointOutT> void pcl::GFPFHEstimation<PointInT, PointNT, PointOutT>::compute (PointCloudOut &output)` | [`features/include/pcl/features/impl/gfpfh.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/gfpfh.hpp#L52) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename PointInT, typename PointNT, typename PointOutT> void pcl::GFPFHEstimation<PointInT, PointNT, PointOutT>::computeFeature (PointCloudOut &output)` | [`features/include/pcl/features/impl/gfpfh.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/gfpfh.hpp#L79) | — | 按数据选择邻域或桶位置，同址更新和边界分支限制直接合批。 |
| `template <typename PointInT, typename PointNT, typename PointOutT> void pcl::GFPFHEstimation<PointInT, PointNT, PointOutT>::computeTransitionHistograms (const std::vector< std::vector<int> >& label_histograms, std::vector< std::vector<int> >& transition_histograms)` | [`features/include/pcl/features/impl/gfpfh.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/gfpfh.hpp#L137) | — | 按数据选择邻域或桶位置，同址更新和边界分支限制直接合批。 |

## features/include/pcl/features/impl/grsd.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointInT, typename PointNT, typename PointOutT> int pcl::GRSDEstimation<PointInT, PointNT, PointOutT>::getSimpleType (float min_radius, float max_radius, double min_radius_plane, double max_radius_noise, double min_radius_cylinder, double max_min_radius_diff)` | [`features/include/pcl/features/impl/grsd.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/grsd.hpp#L45) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |

## features/include/pcl/features/impl/integral_image2D.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename DataType, unsigned Dimension> void pcl::IntegralImage2D<DataType, Dimension>::setSecondOrderComputation (bool compute_second_order_integral_images)` | [`features/include/pcl/features/impl/integral_image2D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image2D.hpp#L48) | — | 仅更新 `compute_second_order_integral_images_`，无逐项遍历。 |
| `template <typename DataType, unsigned Dimension> void pcl::IntegralImage2D<DataType, Dimension>::setInput (const DataType * data, unsigned width,unsigned height, unsigned element_stride, unsigned row_stride)` | [`features/include/pcl/features/impl/integral_image2D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image2D.hpp#L55) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename DataType, unsigned Dimension> typename pcl::IntegralImage2D<DataType, Dimension>::ElementType pcl::IntegralImage2D<DataType, Dimension>::getFirstOrderSum ( unsigned start_x, unsigned start_y, unsigned width, unsigned height) const` | [`features/include/pcl/features/impl/integral_image2D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image2D.hpp#L72) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename DataType, unsigned Dimension> typename pcl::IntegralImage2D<DataType, Dimension>::SecondOrderType pcl::IntegralImage2D<DataType, Dimension>::getSecondOrderSum ( unsigned start_x, unsigned start_y, unsigned width, unsigned height) const` | [`features/include/pcl/features/impl/integral_image2D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image2D.hpp#L86) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename DataType, unsigned Dimension> unsigned pcl::IntegralImage2D<DataType, Dimension>::getFiniteElementsCount ( unsigned start_x, unsigned start_y, unsigned width, unsigned height) const` | [`features/include/pcl/features/impl/integral_image2D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image2D.hpp#L100) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename DataType, unsigned Dimension> typename pcl::IntegralImage2D<DataType, Dimension>::ElementType pcl::IntegralImage2D<DataType, Dimension>::getFirstOrderSumSE ( unsigned start_x, unsigned start_y, unsigned end_x, unsigned end_y) const` | [`features/include/pcl/features/impl/integral_image2D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image2D.hpp#L114) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename DataType, unsigned Dimension> typename pcl::IntegralImage2D<DataType, Dimension>::SecondOrderType pcl::IntegralImage2D<DataType, Dimension>::getSecondOrderSumSE ( unsigned start_x, unsigned start_y, unsigned end_x, unsigned end_y) const` | [`features/include/pcl/features/impl/integral_image2D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image2D.hpp#L128) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename DataType, unsigned Dimension> unsigned pcl::IntegralImage2D<DataType, Dimension>::getFiniteElementsCountSE ( unsigned start_x, unsigned start_y, unsigned end_x, unsigned end_y) const` | [`features/include/pcl/features/impl/integral_image2D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image2D.hpp#L142) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename DataType> void pcl::IntegralImage2D<DataType, 1>::setInput (const DataType * data, unsigned width,unsigned height, unsigned element_stride, unsigned row_stride)` | [`features/include/pcl/features/impl/integral_image2D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image2D.hpp#L226) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename DataType> typename pcl::IntegralImage2D<DataType, 1>::ElementType pcl::IntegralImage2D<DataType, 1>::getFirstOrderSum ( unsigned start_x, unsigned start_y, unsigned width, unsigned height) const` | [`features/include/pcl/features/impl/integral_image2D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image2D.hpp#L243) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename DataType> typename pcl::IntegralImage2D<DataType, 1>::SecondOrderType pcl::IntegralImage2D<DataType, 1>::getSecondOrderSum ( unsigned start_x, unsigned start_y, unsigned width, unsigned height) const` | [`features/include/pcl/features/impl/integral_image2D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image2D.hpp#L257) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename DataType> unsigned pcl::IntegralImage2D<DataType, 1>::getFiniteElementsCount ( unsigned start_x, unsigned start_y, unsigned width, unsigned height) const` | [`features/include/pcl/features/impl/integral_image2D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image2D.hpp#L271) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename DataType> typename pcl::IntegralImage2D<DataType, 1>::ElementType pcl::IntegralImage2D<DataType, 1>::getFirstOrderSumSE ( unsigned start_x, unsigned start_y, unsigned end_x, unsigned end_y) const` | [`features/include/pcl/features/impl/integral_image2D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image2D.hpp#L285) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename DataType> typename pcl::IntegralImage2D<DataType, 1>::SecondOrderType pcl::IntegralImage2D<DataType, 1>::getSecondOrderSumSE ( unsigned start_x, unsigned start_y, unsigned end_x, unsigned end_y) const` | [`features/include/pcl/features/impl/integral_image2D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image2D.hpp#L299) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename DataType> unsigned pcl::IntegralImage2D<DataType, 1>::getFiniteElementsCountSE ( unsigned start_x, unsigned start_y, unsigned end_x, unsigned end_y) const` | [`features/include/pcl/features/impl/integral_image2D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image2D.hpp#L313) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |

## features/include/pcl/features/impl/integral_image_normal.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointInT, typename PointOutT> pcl::IntegralImageNormalEstimation<PointInT, PointOutT>::~IntegralImageNormalEstimation ()` | [`features/include/pcl/features/impl/integral_image_normal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image_normal.hpp#L46) | — | 释放对象资源，未承担逐元素数值变换。 |
| `template <typename PointInT, typename PointOutT> void pcl::IntegralImageNormalEstimation<PointInT, PointOutT>::initData ()` | [`features/include/pcl/features/impl/integral_image_normal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image_normal.hpp#L55) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <typename PointInT, typename PointOutT> void pcl::IntegralImageNormalEstimation<PointInT, PointOutT>::setRectSize (const int width, const int height)` | [`features/include/pcl/features/impl/integral_image_normal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image_normal.hpp#L92) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename PointInT, typename PointOutT> void pcl::IntegralImageNormalEstimation<PointInT, PointOutT>::initSimple3DGradientMethod ()` | [`features/include/pcl/features/impl/integral_image_normal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image_normal.hpp#L104) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <typename PointInT, typename PointOutT> void pcl::IntegralImageNormalEstimation<PointInT, PointOutT>::initCovarianceMatrixMethod ()` | [`features/include/pcl/features/impl/integral_image_normal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image_normal.hpp#L122) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <typename PointInT, typename PointOutT> void pcl::IntegralImageNormalEstimation<PointInT, PointOutT>::initAverageDepthChangeMethod ()` | [`features/include/pcl/features/impl/integral_image_normal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image_normal.hpp#L188) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <typename PointInT, typename PointOutT> void pcl::IntegralImageNormalEstimation<PointInT, PointOutT>::computePointNormal ( const int pos_x, const int pos_y, const unsigned point_index, PointOutT &normal)` | [`features/include/pcl/features/impl/integral_image_normal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image_normal.hpp#L205) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template <typename T> void sumArea (int start_x, int start_y, int end_x, int end_y, const int width, const int height, const std::function<T(unsigned, unsigned, unsigned, unsigned)> &f, T & result)` | [`features/include/pcl/features/impl/integral_image_normal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image_normal.hpp#L391) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <typename PointInT, typename PointOutT> void pcl::IntegralImageNormalEstimation<PointInT, PointOutT>::computePointNormalMirror ( const int pos_x, const int pos_y, const unsigned point_index, PointOutT &normal)` | [`features/include/pcl/features/impl/integral_image_normal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image_normal.hpp#L460) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template <typename PointInT, typename PointOutT> bool pcl::IntegralImageNormalEstimation<PointInT, PointOutT>::initCompute ()` | [`features/include/pcl/features/impl/integral_image_normal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image_normal.hpp#L1189) | — | 本层调用 `isOrganized`，没有独立的批量读写。 |

## features/include/pcl/features/impl/intensity_gradient.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointInT, typename PointNT, typename PointOutT, typename IntensitySelectorT> void pcl::IntensityGradientEstimation<PointInT, PointNT, PointOutT, IntensitySelectorT>::computeFeature (PointCloudOut &output)` | [`features/include/pcl/features/impl/intensity_gradient.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/intensity_gradient.hpp#L143) | — | 循环围绕 `searchForNeighbors` 的逐项结果组织，未识别出可单独合批的后处理。 |

## features/include/pcl/features/impl/intensity_spin.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointInT, typename PointOutT> void pcl::IntensitySpinEstimation<PointInT, PointOutT>::computeFeature (PointCloudOut &output)` | [`features/include/pcl/features/impl/intensity_spin.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/intensity_spin.hpp#L109) | — | 循环围绕 `radiusSearch` 的逐项结果组织，未识别出可单独合批的后处理。 |

## features/include/pcl/features/impl/linear_least_squares_normal.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointInT, typename PointOutT> pcl::LinearLeastSquaresNormalEstimation<PointInT, PointOutT>::~LinearLeastSquaresNormalEstimation () = default` | [`features/include/pcl/features/impl/linear_least_squares_normal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/linear_least_squares_normal.hpp#L47) | — | 显式默认定义，未提供自有计算体。 |
| `template <typename PointInT, typename PointOutT> void pcl::LinearLeastSquaresNormalEstimation<PointInT, PointOutT>::computePointNormal ( const int pos_x, const int pos_y, PointOutT &normal)` | [`features/include/pcl/features/impl/linear_least_squares_normal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/linear_least_squares_normal.hpp#L50) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |

## features/include/pcl/features/impl/moment_invariants.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointInT, typename PointOutT> void pcl::MomentInvariantsEstimation<PointInT, PointOutT>::computeFeature (PointCloudOut &output)` | [`features/include/pcl/features/impl/moment_invariants.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_invariants.hpp#L115) | — | 循环围绕 `searchForNeighbors` 的逐项结果组织，未识别出可单独合批的后处理。 |

## features/include/pcl/features/impl/moment_of_inertia_estimation.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> pcl::MomentOfInertiaEstimation<PointT>::MomentOfInertiaEstimation ()` | [`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L50) | — | 函数体为空，仅保留接口或初始化列表。 |
| `template <typename PointT> pcl::MomentOfInertiaEstimation<PointT>::~MomentOfInertiaEstimation ()` | [`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L67) | — | 释放对象资源，未承担逐元素数值变换。 |
| `template <typename PointT> void pcl::MomentOfInertiaEstimation<PointT>::setAngleStep (const float step)` | [`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L74) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename PointT> float pcl::MomentOfInertiaEstimation<PointT>::getAngleStep () const` | [`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L86) | — | 仅返回 `step_` 的当前值。 |
| `template <typename PointT> void pcl::MomentOfInertiaEstimation<PointT>::setNormalizePointMassFlag (bool need_to_normalize)` | [`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L93) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename PointT> bool pcl::MomentOfInertiaEstimation<PointT>::getNormalizePointMassFlag () const` | [`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L102) | — | 仅返回 `normalize_` 的当前值。 |
| `template <typename PointT> void pcl::MomentOfInertiaEstimation<PointT>::setPointMass (const float point_mass)` | [`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L109) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename PointT> float pcl::MomentOfInertiaEstimation<PointT>::getPointMass () const` | [`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L121) | — | 仅返回 `point_mass_` 的当前值。 |
| `template <typename PointT> bool pcl::MomentOfInertiaEstimation<PointT>::getAABB (PointT& min_point, PointT& max_point) const` | [`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L195) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename PointT> bool pcl::MomentOfInertiaEstimation<PointT>::getOBB (PointT& min_point, PointT& max_point, PointT& position, Eigen::Matrix3f& rotational_matrix) const` | [`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L205) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename PointT> bool pcl::MomentOfInertiaEstimation<PointT>::getEigenValues (float& major, float& middle, float& minor) const` | [`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L273) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename PointT> bool pcl::MomentOfInertiaEstimation<PointT>::getEigenVectors (Eigen::Vector3f& major, Eigen::Vector3f& middle, Eigen::Vector3f& minor) const` | [`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L284) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename PointT> bool pcl::MomentOfInertiaEstimation<PointT>::getMomentOfInertia (std::vector <float>& moment_of_inertia) const` | [`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L295) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename PointT> bool pcl::MomentOfInertiaEstimation<PointT>::getEccentricity (std::vector <float>& eccentricity) const` | [`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L305) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename PointT> void pcl::MomentOfInertiaEstimation<PointT>::computeEigenVectors (const Eigen::Matrix <float, 3, 3>& covariance_matrix, Eigen::Vector3f& major_axis, Eigen::Vector3f& middle_axis, Eigen::Vector3f& minor_axis, float& major_value, float& middle_value, float& minor_value)` | [`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L397) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template <typename PointT> void pcl::MomentOfInertiaEstimation<PointT>::rotateVector (const Eigen::Vector3f& vector, const Eigen::Vector3f& axis, const float angle, Eigen::Vector3f& rotated_vector) const` | [`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L455) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template <typename PointT> float pcl::MomentOfInertiaEstimation<PointT>::computeEccentricity (const Eigen::Matrix <float, 3, 3>& covariance_matrix, const Eigen::Vector3f& normal_vector)` | [`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L520) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template <typename PointT> bool pcl::MomentOfInertiaEstimation<PointT>::getMassCenter (Eigen::Vector3f& mass_center) const` | [`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L550) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename PointT> void pcl::MomentOfInertiaEstimation<PointT>::setInputCloud (const PointCloudConstPtr& cloud)` | [`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L559) | — | 本层调用 `setInputCloud`，没有独立的批量读写。 |
| `template <typename PointT> void pcl::MomentOfInertiaEstimation<PointT>::setIndices (const IndicesPtr& indices)` | [`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L567) | — | 本层调用 `setIndices`，没有独立的批量读写。 |
| `template <typename PointT> void pcl::MomentOfInertiaEstimation<PointT>::setIndices (const IndicesConstPtr& indices)` | [`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L575) | — | 本层调用 `setIndices`，没有独立的批量读写。 |
| `template <typename PointT> void pcl::MomentOfInertiaEstimation<PointT>::setIndices (const PointIndicesConstPtr& indices)` | [`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L583) | — | 本层调用 `setIndices`，没有独立的批量读写。 |
| `template <typename PointT> void pcl::MomentOfInertiaEstimation<PointT>::setIndices (std::size_t row_start, std::size_t col_start, std::size_t nb_rows, std::size_t nb_cols)` | [`features/include/pcl/features/impl/moment_of_inertia_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/moment_of_inertia_estimation.hpp#L591) | — | 本层调用 `setIndices`，没有独立的批量读写。 |

## features/include/pcl/features/impl/multiscale_feature_persistence.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointSource, typename PointFeature> pcl::MultiscaleFeaturePersistence<PointSource, PointFeature>::MultiscaleFeaturePersistence ()` | [`features/include/pcl/features/impl/multiscale_feature_persistence.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/multiscale_feature_persistence.hpp#L47) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `template <typename PointSource, typename PointFeature> bool pcl::MultiscaleFeaturePersistence<PointSource, PointFeature>::initCompute ()` | [`features/include/pcl/features/impl/multiscale_feature_persistence.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/multiscale_feature_persistence.hpp#L60) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename PointSource, typename PointFeature> void pcl::MultiscaleFeaturePersistence<PointSource, PointFeature>::computeFeaturesAtAllScales ()` | [`features/include/pcl/features/impl/multiscale_feature_persistence.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/multiscale_feature_persistence.hpp#L86) | — | 逐尺度重新配置特征计算，批量数值工作在对应特征器内。 |
| `template <typename PointSource, typename PointFeature> void pcl::MultiscaleFeaturePersistence<PointSource, PointFeature>::computeFeatureAtScale (float &scale, FeatureCloudPtr &features)` | [`features/include/pcl/features/impl/multiscale_feature_persistence.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/multiscale_feature_persistence.hpp#L115) | — | 本层调用 `setRadiusSearch`，没有独立的批量读写。 |
| `template <typename PointSource, typename PointFeature> float pcl::MultiscaleFeaturePersistence<PointSource, PointFeature>::distanceBetweenFeatures (const std::vector<float> &a, const std::vector<float> &b)` | [`features/include/pcl/features/impl/multiscale_feature_persistence.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/multiscale_feature_persistence.hpp#L125) | — | 本层调用 `size`，没有独立的批量读写。 |
| `template <typename PointSource, typename PointFeature> void pcl::MultiscaleFeaturePersistence<PointSource, PointFeature>::determinePersistentFeatures (FeatureCloud &output_features, pcl::IndicesPtr &output_indices)` | [`features/include/pcl/features/impl/multiscale_feature_persistence.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/multiscale_feature_persistence.hpp#L208) | — | 按数据选择邻域或桶位置，同址更新和边界分支限制直接合批。 |

## features/include/pcl/features/impl/narf.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline float pcl::Narf::getDescriptorDistance(const Narf& other) const` | [`features/include/pcl/features/impl/narf.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/narf.hpp#L45) | — | 本层调用 `L1_Norm`，没有独立的批量读写。 |
| `inline void pcl::Narf::copyToNarf36(Narf36& narf36) const` | [`features/include/pcl/features/impl/narf.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/narf.hpp#L54) | — | 按流或文件接口处理单次输入输出，顺序由格式约定决定。 |

## features/include/pcl/features/impl/normal_3d.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointInT, typename PointOutT> void pcl::NormalEstimation<PointInT, PointOutT>::computeFeature (PointCloudOut &output)` | [`features/include/pcl/features/impl/normal_3d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/normal_3d.hpp#L47) | — | 循环围绕 `searchForNeighbors` 的逐项结果组织，未识别出可单独合批的后处理。 |

## features/include/pcl/features/impl/normal_3d_omp.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointInT, typename PointOutT> void pcl::NormalEstimationOMP<PointInT, PointOutT>::setNumberOfThreads (unsigned int nr_threads)` | [`features/include/pcl/features/impl/normal_3d_omp.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/normal_3d_omp.hpp#L47) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename PointInT, typename PointOutT> void pcl::NormalEstimationOMP<PointInT, PointOutT>::computeFeature (PointCloudOut &output)` | [`features/include/pcl/features/impl/normal_3d_omp.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/normal_3d_omp.hpp#L64) | — | 循环围绕 `searchForNeighbors` 的逐项结果组织，未识别出可单独合批的后处理。 |

## features/include/pcl/features/impl/normal_based_signature.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT, typename PointNT, typename PointFeature> void pcl::NormalBasedSignatureEstimation<PointT, PointNT, PointFeature>::computeFeature (FeatureCloud &output)` | [`features/include/pcl/features/impl/normal_based_signature.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/normal_based_signature.hpp#L45) | — | 循环围绕 `nearestKSearch` 的逐项结果组织，未识别出可单独合批的后处理。 |

## features/include/pcl/features/impl/organized_edge_detection.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template<typename PointT, typename PointLT> void pcl::OrganizedEdgeBase<PointT, PointLT>::compute (pcl::PointCloud<PointLT>& labels, std::vector<pcl::PointIndices>& label_indices) const` | [`features/include/pcl/features/impl/organized_edge_detection.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/organized_edge_detection.hpp#L51) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template<typename PointT, typename PointLT> void pcl::OrganizedEdgeFromRGB<PointT, PointLT>::compute (pcl::PointCloud<PointLT>& labels, std::vector<pcl::PointIndices>& label_indices) const` | [`features/include/pcl/features/impl/organized_edge_detection.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/organized_edge_detection.hpp#L225) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template<typename PointT, typename PointNT, typename PointLT> void pcl::OrganizedEdgeFromNormals<PointT, PointNT, PointLT>::compute (pcl::PointCloud<PointLT>& labels, std::vector<pcl::PointIndices>& label_indices) const` | [`features/include/pcl/features/impl/organized_edge_detection.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/organized_edge_detection.hpp#L273) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template<typename PointT, typename PointNT, typename PointLT> void pcl::OrganizedEdgeFromRGBNormals<PointT, PointNT, PointLT>::compute (pcl::PointCloud<PointLT>& labels, std::vector<pcl::PointIndices>& label_indices) const` | [`features/include/pcl/features/impl/organized_edge_detection.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/organized_edge_detection.hpp#L331) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |

## features/include/pcl/features/impl/our_cvfh.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template<typename PointInT, typename PointNT, typename PointOutT> void pcl::OURCVFHEstimation<PointInT, PointNT, PointOutT>::compute (PointCloudOut &output)` | [`features/include/pcl/features/impl/our_cvfh.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/our_cvfh.hpp#L53) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template<typename PointInT, typename PointNT, typename PointOutT> void pcl::OURCVFHEstimation<PointInT, PointNT, PointOutT>::extractEuclideanClustersSmooth (const pcl::PointCloud<pcl::PointNormal> &cloud, const pcl::PointCloud<pcl::PointNormal> &normals, float tolerance, const pcl::search::Search<pcl::PointNormal>::Ptr &tree, std::vector<pcl::PointIndices> &clusters, double eps_angle, unsigned int min_pts_per_cluster, unsigned int max_pts_per_cluster)` | [`features/include/pcl/features/impl/our_cvfh.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/our_cvfh.hpp#L76) | — | 逐项维护邻接或分组状态，下一次访问随已有结果变化。 |
| `template<typename PointInT, typename PointNT, typename PointOutT> bool pcl::OURCVFHEstimation<PointInT, PointNT, PointOutT>::sgurf (Eigen::Vector3f & centroid, Eigen::Vector3f & normal_centroid, PointInTPtr & processed, std::vector<Eigen::Matrix4f, Eigen::aligned_allocator<Eigen::Matrix4f> > & transformations, PointInTPtr & grid, pcl::PointIndices & indices)` | [`features/include/pcl/features/impl/our_cvfh.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/our_cvfh.hpp#L200) | — | 循环围绕 `transformPointCloud` 的逐项结果组织，未识别出可单独合批的后处理。 |
| `template<typename PointInT, typename PointNT, typename PointOutT> void pcl::OURCVFHEstimation<PointInT, PointNT, PointOutT>::computeRFAndShapeDistribution (PointInTPtr & processed, PointCloudOut & output, std::vector<pcl::PointIndices> & cluster_indices)` | [`features/include/pcl/features/impl/our_cvfh.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/our_cvfh.hpp#L383) | — | 循环围绕 `transformPointCloud` 的逐项结果组织，未识别出可单独合批的后处理。 |
| `template<typename PointInT, typename PointNT, typename PointOutT> void pcl::OURCVFHEstimation<PointInT, PointNT, PointOutT>::computeFeature (PointCloudOut &output)` | [`features/include/pcl/features/impl/our_cvfh.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/our_cvfh.hpp#L551) | — | 循环围绕 `compute3DCentroid` 的逐项结果组织，未识别出可单独合批的后处理。 |

## features/include/pcl/features/impl/pfh.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointInT, typename PointNT, typename PointOutT> void pcl::PFHEstimation<PointInT, PointNT, PointOutT>::computeFeature (PointCloudOut &output)` | [`features/include/pcl/features/impl/pfh.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/pfh.hpp#L166) | — | 循环围绕 `searchForNeighbors` 的逐项结果组织，未识别出可单独合批的后处理。 |

## features/include/pcl/features/impl/pfhrgb.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointInT, typename PointNT, typename PointOutT> void pcl::PFHRGBEstimation<PointInT, PointNT, PointOutT>::computeFeature (PointCloudOut &output)` | [`features/include/pcl/features/impl/pfhrgb.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/pfhrgb.hpp#L134) | — | 循环围绕 `searchForNeighbors` 的逐项结果组织，未识别出可单独合批的后处理。 |

## features/include/pcl/features/impl/ppf.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointInT, typename PointNT, typename PointOutT> pcl::PPFEstimation<PointInT, PointNT, PointOutT>::PPFEstimation ()` | [`features/include/pcl/features/impl/ppf.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/ppf.hpp#L50) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |

## features/include/pcl/features/impl/ppfrgb.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointInT, typename PointNT, typename PointOutT> pcl::PPFRGBEstimation<PointInT, PointNT, PointOutT>::PPFRGBEstimation ()` | [`features/include/pcl/features/impl/ppfrgb.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/ppfrgb.hpp#L47) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `template <typename PointInT, typename PointNT, typename PointOutT> pcl::PPFRGBRegionEstimation<PointInT, PointNT, PointOutT>::PPFRGBRegionEstimation ()` | [`features/include/pcl/features/impl/ppfrgb.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/ppfrgb.hpp#L115) | — | 仅更新 `feature_name_`，无逐项遍历。 |

## features/include/pcl/features/impl/principal_curvatures.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointInT, typename PointNT, typename PointOutT> void pcl::PrincipalCurvaturesEstimation<PointInT, PointNT, PointOutT>::setNumberOfThreads (unsigned int nr_threads)` | [`features/include/pcl/features/impl/principal_curvatures.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/principal_curvatures.hpp#L49) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename PointInT, typename PointNT, typename PointOutT> void pcl::PrincipalCurvaturesEstimation<PointInT, PointNT, PointOutT>::computeFeature (PointCloudOut &output)` | [`features/include/pcl/features/impl/principal_curvatures.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/principal_curvatures.hpp#L129) | — | 循环围绕 `searchForNeighbors` 的逐项结果组织，未识别出可单独合批的后处理。 |

## features/include/pcl/features/impl/range_image_border_extractor.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `float pcl::RangeImageBorderExtractor::getObstacleBorderAngle(const BorderTraits& border_traits)` | [`features/include/pcl/features/impl/range_image_border_extractor.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/range_image_border_extractor.hpp#L45) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline std::ostream& pcl::operator << (std::ostream& os, const RangeImageBorderExtractor::Parameters& p)` | [`features/include/pcl/features/impl/range_image_border_extractor.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/range_image_border_extractor.hpp#L60) | — | 按流或文件接口处理单次输入输出，顺序由格式约定决定。 |
| `float pcl::RangeImageBorderExtractor::getNeighborDistanceChangeScore( const RangeImageBorderExtractor::LocalSurface& local_surface, int x, int y, int offset_x, int offset_y, int pixel_radius) const` | [`features/include/pcl/features/impl/range_image_border_extractor.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/range_image_border_extractor.hpp#L70) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `bool pcl::RangeImageBorderExtractor::get3dDirection(const BorderDescription& border_description, Eigen::Vector3f& direction, const LocalSurface* local_surface)` | [`features/include/pcl/features/impl/range_image_border_extractor.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/range_image_border_extractor.hpp#L120) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `void pcl::RangeImageBorderExtractor::calculateBorderDirection(int x, int y)` | [`features/include/pcl/features/impl/range_image_border_extractor.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/range_image_border_extractor.hpp#L162) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `bool pcl::RangeImageBorderExtractor::changeScoreAccordingToShadowBorderValue(int x, int y, int offset_x, int offset_y, float* border_scores, float* border_scores_other_direction, int& shadow_border_idx) const` | [`features/include/pcl/features/impl/range_image_border_extractor.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/range_image_border_extractor.hpp#L180) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `float pcl::RangeImageBorderExtractor::updatedScoreAccordingToNeighborValues(int x, int y, const float* border_scores) const` | [`features/include/pcl/features/impl/range_image_border_extractor.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/range_image_border_extractor.hpp#L226) | — | 逐项维护邻接或分组状态，下一次访问随已有结果变化。 |
| `bool pcl::RangeImageBorderExtractor::checkPotentialBorder(int x, int y, int offset_x, int offset_y, float* border_scores, float* border_scores_other_direction, int& shadow_border_idx) const` | [`features/include/pcl/features/impl/range_image_border_extractor.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/range_image_border_extractor.hpp#L258) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `bool pcl::RangeImageBorderExtractor::checkIfMaximum(int x, int y, int offset_x, int offset_y, float* border_scores, int shadow_border_idx) const` | [`features/include/pcl/features/impl/range_image_border_extractor.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/range_image_border_extractor.hpp#L289) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `bool pcl::RangeImageBorderExtractor::calculateMainPrincipalCurvature(int x, int y, int radius, float& magnitude, Eigen::Vector3f& main_direction) const` | [`features/include/pcl/features/impl/range_image_border_extractor.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/range_image_border_extractor.hpp#L312) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |

## features/include/pcl/features/impl/rift.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointInT, typename GradientT, typename PointOutT> void pcl::RIFTEstimation<PointInT, GradientT, PointOutT>::computeFeature (PointCloudOut &output)` | [`features/include/pcl/features/impl/rift.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rift.hpp#L114) | — | 循环围绕 `radiusSearch` 的逐项结果组织，未识别出可单独合批的后处理。 |

## features/include/pcl/features/impl/rops_estimation.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointInT, typename PointOutT> pcl::ROPSEstimation <PointInT, PointOutT>::ROPSEstimation ()` | [`features/include/pcl/features/impl/rops_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rops_estimation.hpp#L51) | — | 函数体为空，仅保留接口或初始化列表。 |
| `template <typename PointInT, typename PointOutT> pcl::ROPSEstimation <PointInT, PointOutT>::~ROPSEstimation ()` | [`features/include/pcl/features/impl/rops_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rops_estimation.hpp#L60) | — | 释放对象资源，未承担逐元素数值变换。 |
| `template <typename PointInT, typename PointOutT> void pcl::ROPSEstimation <PointInT, PointOutT>::setNumberOfPartitionBins (unsigned int number_of_bins)` | [`features/include/pcl/features/impl/rops_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rops_estimation.hpp#L67) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename PointInT, typename PointOutT> unsigned int pcl::ROPSEstimation <PointInT, PointOutT>::getNumberOfPartitionBins () const` | [`features/include/pcl/features/impl/rops_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rops_estimation.hpp#L75) | — | 仅返回 `number_of_bins_` 的当前值。 |
| `template <typename PointInT, typename PointOutT> void pcl::ROPSEstimation <PointInT, PointOutT>::setNumberOfRotations (unsigned int number_of_rotations)` | [`features/include/pcl/features/impl/rops_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rops_estimation.hpp#L82) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename PointInT, typename PointOutT> unsigned int pcl::ROPSEstimation <PointInT, PointOutT>::getNumberOfRotations () const` | [`features/include/pcl/features/impl/rops_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rops_estimation.hpp#L93) | — | 仅返回 `number_of_rotations_` 的当前值。 |
| `template <typename PointInT, typename PointOutT> void pcl::ROPSEstimation <PointInT, PointOutT>::setSupportRadius (float support_radius)` | [`features/include/pcl/features/impl/rops_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rops_estimation.hpp#L100) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename PointInT, typename PointOutT> float pcl::ROPSEstimation <PointInT, PointOutT>::getSupportRadius () const` | [`features/include/pcl/features/impl/rops_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rops_estimation.hpp#L111) | — | 仅返回 `support_radius_` 的当前值。 |
| `template <typename PointInT, typename PointOutT> void pcl::ROPSEstimation <PointInT, PointOutT>::setTriangles (const std::vector <pcl::Vertices>& triangles)` | [`features/include/pcl/features/impl/rops_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rops_estimation.hpp#L118) | — | 仅更新 `triangles_`，无逐项遍历。 |
| `template <typename PointInT, typename PointOutT> void pcl::ROPSEstimation <PointInT, PointOutT>::getTriangles (std::vector <pcl::Vertices>& triangles) const` | [`features/include/pcl/features/impl/rops_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rops_estimation.hpp#L125) | — | 仅更新 `triangles`，无逐项遍历。 |
| `template <typename PointInT, typename PointOutT> void pcl::ROPSEstimation <PointInT, PointOutT>::buildListOfPointsTriangles ()` | [`features/include/pcl/features/impl/rops_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rops_estimation.hpp#L211) | — | 按 `i_triangle < triangles_.size()` 逐项处理，暂未识别出可省去的独立数值操作或数据重排。 |
| `template <typename PointInT, typename PointOutT> void pcl::ROPSEstimation <PointInT, PointOutT>::getLocalSurface (const PointInT& point, std::set <unsigned int>& local_triangles, pcl::Indices& local_points) const` | [`features/include/pcl/features/impl/rops_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rops_estimation.hpp#L226) | — | 循环围绕 `radiusSearch` 的逐项结果组织，未识别出可单独合批的后处理。 |
| `template <typename PointInT, typename PointOutT> void pcl::ROPSEstimation <PointInT, PointOutT>::computeLRF (const PointInT& point, const std::set <unsigned int>& local_triangles, Eigen::Matrix3f& lrf_matrix) const` | [`features/include/pcl/features/impl/rops_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rops_estimation.hpp#L238) | — | 按 `const auto& triangle: local_triangles` 调用 `cross`，暂未识别出可省去的独立数值操作或数据重排。 |
| `template <typename PointInT, typename PointOutT> void pcl::ROPSEstimation <PointInT, PointOutT>::computeEigenVectors (const Eigen::Matrix3f& matrix, Eigen::Vector3f& major_axis, Eigen::Vector3f& middle_axis, Eigen::Vector3f& minor_axis) const` | [`features/include/pcl/features/impl/rops_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rops_estimation.hpp#L342) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |

## features/include/pcl/features/impl/rsd.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointInT, typename PointNT, typename PointOutT> void pcl::RSDEstimation<PointInT, PointNT, PointOutT>::computeFeature (PointCloudOut &output)` | [`features/include/pcl/features/impl/rsd.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rsd.hpp#L247) | — | 循环围绕 `searchForNeighbors` 的逐项结果组织，未识别出可单独合批的后处理。 |

## features/include/pcl/features/impl/shot.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline bool areEquals (double val1, double val2, double zeroDoubleEps = zeroDoubleEps15)` | [`features/include/pcl/features/impl/shot.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/shot.hpp#L68) | — | 本层调用 `abs`，没有独立的批量读写。 |
| `inline bool areEquals (float val1, float val2, float zeroFloatEps = zeroFloatEps8)` | [`features/include/pcl/features/impl/shot.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/shot.hpp#L82) | — | 本层调用 `fabs`，没有独立的批量读写。 |
| `template <typename PointInT, typename PointNT, typename PointOutT, typename PointRFT> void pcl::SHOTColorEstimation<PointInT, PointNT, PointOutT, PointRFT>::RGB2CIELAB (unsigned char R, unsigned char G, unsigned char B, float &L, float &A, float &B2)` | [`features/include/pcl/features/impl/shot.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/shot.hpp#L99) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <typename PointInT, typename PointNT, typename PointOutT, typename PointRFT> bool pcl::SHOTEstimationBase<PointInT, PointNT, PointOutT, PointRFT>::initCompute ()` | [`features/include/pcl/features/impl/shot.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/shot.hpp#L139) | — | 本层调用 `initCompute`，没有独立的批量读写。 |
| `template <typename PointInT, typename PointNT, typename PointOutT, typename PointRFT> void pcl::SHOTEstimationBase<PointInT, PointNT, PointOutT, PointRFT>::interpolateSingleChannel ( const pcl::Indices &indices, const std::vector<float> &sqr_dists, const int index, std::vector<double> &binDistance, const int nr_bins, Eigen::VectorXf &shot)` | [`features/include/pcl/features/impl/shot.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/shot.hpp#L236) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `template <typename PointInT, typename PointNT, typename PointOutT, typename PointRFT> void pcl::SHOTColorEstimation<PointInT, PointNT, PointOutT, PointRFT>::interpolateDoubleChannel ( const pcl::Indices &indices, const std::vector<float> &sqr_dists, const int index, std::vector<double> &binDistanceShape, std::vector<double> &binDistanceColor, const int nr_bins_shape, const int nr_bins_color, Eigen::VectorXf &shot)` | [`features/include/pcl/features/impl/shot.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/shot.hpp#L411) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `template <typename PointInT, typename PointNT, typename PointOutT, typename PointRFT> void pcl::SHOTColorEstimation<PointInT, PointNT, PointOutT, PointRFT>::computePointSHOT ( const int index, const pcl::Indices &indices, const std::vector<float> &sqr_dists, Eigen::VectorXf &shot)` | [`features/include/pcl/features/impl/shot.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/shot.hpp#L627) | — | 按 `const auto& idx: indices` 调用 `normalizeHistogram`，暂未识别出可省去的独立数值操作或数据重排。 |
| `template <typename PointInT, typename PointNT, typename PointOutT, typename PointRFT> void pcl::SHOTEstimation<PointInT, PointNT, PointOutT, PointRFT>::computePointSHOT ( const int index, const pcl::Indices &indices, const std::vector<float> &sqr_dists, Eigen::VectorXf &shot)` | [`features/include/pcl/features/impl/shot.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/shot.hpp#L712) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <typename PointInT, typename PointNT, typename PointOutT, typename PointRFT> void pcl::SHOTEstimation<PointInT, PointNT, PointOutT, PointRFT>::computeFeature (pcl::PointCloud<PointOutT> &output)` | [`features/include/pcl/features/impl/shot.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/shot.hpp#L742) | — | 循环围绕 `searchForNeighbors` 的逐项结果组织，未识别出可单独合批的后处理。 |
| `template <typename PointInT, typename PointNT, typename PointOutT, typename PointRFT> void pcl::SHOTColorEstimation<PointInT, PointNT, PointOutT, PointRFT>::computeFeature (pcl::PointCloud<PointOutT> &output)` | [`features/include/pcl/features/impl/shot.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/shot.hpp#L809) | — | 循环围绕 `searchForNeighbors` 的逐项结果组织，未识别出可单独合批的后处理。 |

## features/include/pcl/features/impl/shot_lrf.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointInT, typename PointOutT> void pcl::SHOTLocalReferenceFrameEstimation<PointInT, PointOutT>::computeFeature (PointCloudOut &output)` | [`features/include/pcl/features/impl/shot_lrf.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/shot_lrf.hpp#L169) | — | 按数据选择邻域或桶位置，同址更新和边界分支限制直接合批。 |

## features/include/pcl/features/impl/shot_lrf_omp.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template<typename PointInT, typename PointOutT> void pcl::SHOTLocalReferenceFrameEstimationOMP<PointInT, PointOutT>::setNumberOfThreads (unsigned int nr_threads)` | [`features/include/pcl/features/impl/shot_lrf_omp.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/shot_lrf_omp.hpp#L47) | — | 本层调用 `omp_get_num_procs`，没有独立的批量读写。 |
| `template<typename PointInT, typename PointOutT> void pcl::SHOTLocalReferenceFrameEstimationOMP<PointInT, PointOutT>::computeFeature (PointCloudOut &output)` | [`features/include/pcl/features/impl/shot_lrf_omp.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/shot_lrf_omp.hpp#L61) | — | 按数据选择邻域或桶位置，同址更新和边界分支限制直接合批。 |

## features/include/pcl/features/impl/shot_omp.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template<typename PointInT, typename PointNT, typename PointOutT, typename PointRFT> bool pcl::SHOTEstimationOMP<PointInT, PointNT, PointOutT, PointRFT>::initCompute ()` | [`features/include/pcl/features/impl/shot_omp.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/shot_omp.hpp#L49) | — | 本层调用 `initCompute`，没有独立的批量读写。 |
| `template<typename PointInT, typename PointNT, typename PointOutT, typename PointRFT> bool pcl::SHOTColorEstimationOMP<PointInT, PointNT, PointOutT, PointRFT>::initCompute ()` | [`features/include/pcl/features/impl/shot_omp.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/shot_omp.hpp#L87) | — | 本层调用 `initCompute`，没有独立的批量读写。 |
| `template<typename PointInT, typename PointNT, typename PointOutT, typename PointRFT> void pcl::SHOTEstimationOMP<PointInT, PointNT, PointOutT, PointRFT>::setNumberOfThreads (unsigned int nr_threads)` | [`features/include/pcl/features/impl/shot_omp.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/shot_omp.hpp#L125) | — | 本层调用 `omp_get_num_procs`，没有独立的批量读写。 |
| `template<typename PointInT, typename PointNT, typename PointOutT, typename PointRFT> void pcl::SHOTEstimationOMP<PointInT, PointNT, PointOutT, PointRFT>::computeFeature (PointCloudOut &output)` | [`features/include/pcl/features/impl/shot_omp.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/shot_omp.hpp#L139) | — | 循环围绕 `searchForNeighbors` 的逐项结果组织，未识别出可单独合批的后处理。 |
| `template <typename PointInT, typename PointNT, typename PointOutT, typename PointRFT> void pcl::SHOTColorEstimationOMP<PointInT, PointNT, PointOutT, PointRFT>::setNumberOfThreads (unsigned int nr_threads)` | [`features/include/pcl/features/impl/shot_omp.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/shot_omp.hpp#L209) | — | 本层调用 `omp_get_num_procs`，没有独立的批量读写。 |
| `template <typename PointInT, typename PointNT, typename PointOutT, typename PointRFT> void pcl::SHOTColorEstimationOMP<PointInT, PointNT, PointOutT, PointRFT>::computeFeature (PointCloudOut &output)` | [`features/include/pcl/features/impl/shot_omp.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/shot_omp.hpp#L223) | — | 循环围绕 `searchForNeighbors` 的逐项结果组织，未识别出可单独合批的后处理。 |

## features/include/pcl/features/impl/spin_image.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointInT, typename PointNT, typename PointOutT> pcl::SpinImageEstimation<PointInT, PointNT, PointOutT>::SpinImageEstimation ( unsigned int image_width, double support_angle_cos, unsigned int min_pts_neighb)` | [`features/include/pcl/features/impl/spin_image.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/spin_image.hpp#L52) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `template <typename PointInT, typename PointNT, typename PointOutT> Eigen::ArrayXXd pcl::SpinImageEstimation<PointInT, PointNT, PointOutT>::computeSiForPoint (int index) const` | [`features/include/pcl/features/impl/spin_image.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/spin_image.hpp#L68) | — | 循环围绕 `searchForNeighbors` 的逐项结果组织，未识别出可单独合批的后处理。 |
| `template <typename PointInT, typename PointNT, typename PointOutT> bool pcl::SpinImageEstimation<PointInT, PointNT, PointOutT>::initCompute ()` | [`features/include/pcl/features/impl/spin_image.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/spin_image.hpp#L238) | — | 本层调用 `initCompute`，没有独立的批量读写。 |
| `template <typename PointInT, typename PointNT, typename PointOutT> void pcl::SpinImageEstimation<PointInT, PointNT, PointOutT>::computeFeature (PointCloudOut &output)` | [`features/include/pcl/features/impl/spin_image.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/spin_image.hpp#L323) | — | 按数据选择邻域或桶位置，同址更新和边界分支限制直接合批。 |

## features/include/pcl/features/impl/statistical_multiscale_interest_region_extraction.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> void pcl::StatisticalMultiscaleInterestRegionExtraction<PointT>::generateCloudGraph ()` | [`features/include/pcl/features/impl/statistical_multiscale_interest_region_extraction.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/statistical_multiscale_interest_region_extraction.hpp#L52) | — | 逐项维护邻接或分组状态，下一次访问随已有结果变化。 |
| `template <typename PointT> bool pcl::StatisticalMultiscaleInterestRegionExtraction<PointT>::initCompute ()` | [`features/include/pcl/features/impl/statistical_multiscale_interest_region_extraction.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/statistical_multiscale_interest_region_extraction.hpp#L89) | — | 本层调用 `initCompute`，没有独立的批量读写。 |
| `template <typename PointT> void pcl::StatisticalMultiscaleInterestRegionExtraction<PointT>::geodesicFixedRadiusSearch (std::size_t &query_index, float &radius, std::vector<int> &result_indices)` | [`features/include/pcl/features/impl/statistical_multiscale_interest_region_extraction.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/statistical_multiscale_interest_region_extraction.hpp#L108) | — | 按 `i < geodesic_distances_[query_index].size()` 逐项处理，暂未识别出可省去的独立数值操作或数据重排。 |
| `template <typename PointT> void pcl::StatisticalMultiscaleInterestRegionExtraction<PointT>::computeRegionsOfInterest (std::list<IndicesPtr> &rois)` | [`features/include/pcl/features/impl/statistical_multiscale_interest_region_extraction.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/statistical_multiscale_interest_region_extraction.hpp#L120) | — | 本层调用 `initCompute`，没有独立的批量读写。 |
| `template <typename PointT> void pcl::StatisticalMultiscaleInterestRegionExtraction<PointT>::extractExtrema (std::list<IndicesPtr> &rois)` | [`features/include/pcl/features/impl/statistical_multiscale_interest_region_extraction.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/statistical_multiscale_interest_region_extraction.hpp#L198) | — | 循环围绕 `insert` 的逐项结果组织，未识别出可单独合批的后处理。 |

## features/include/pcl/features/impl/usc.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointInT, typename PointOutT, typename PointRFT> void pcl::UniqueShapeContext<PointInT, PointOutT, PointRFT>::computePointDescriptor (std::size_t index, std::vector<float> &desc)` | [`features/include/pcl/features/impl/usc.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/usc.hpp#L145) | — | 循环围绕 `searchForNeighbors` 的逐项结果组织，未识别出可单独合批的后处理。 |
| `template <typename PointInT, typename PointOutT, typename PointRFT> void pcl::UniqueShapeContext<PointInT, PointOutT, PointRFT>::computeFeature (PointCloudOut &output)` | [`features/include/pcl/features/impl/usc.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/usc.hpp#L225) | — | 按数据选择邻域或桶位置，同址更新和边界分支限制直接合批。 |

## features/include/pcl/features/impl/vfh.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template<typename PointInT, typename PointNT, typename PointOutT> bool pcl::VFHEstimation<PointInT, PointNT, PointOutT>::initCompute ()` | [`features/include/pcl/features/impl/vfh.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/vfh.hpp#L50) | — | 本层调用 `size`，没有独立的批量读写。 |
| `template<typename PointInT, typename PointNT, typename PointOutT> void pcl::VFHEstimation<PointInT, PointNT, PointOutT>::compute (PointCloudOut &output)` | [`features/include/pcl/features/impl/vfh.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/vfh.hpp#L64) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |

## features/include/pcl/features/integral_image2D.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::IntegralImage2D::IntegralImage2D (bool compute_second_order_integral_images)` | [`features/include/pcl/features/integral_image2D.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/integral_image2D.h#L121) | — | 函数体为空，仅保留接口或初始化列表。 |
| `virtual pcl::IntegralImage2D::~IntegralImage2D () = default` | [`features/include/pcl/features/integral_image2D.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/integral_image2D.h#L130) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::IntegralImage2D <DataType, 1>::IntegralImage2D (bool compute_second_order_integral_images)` | [`features/include/pcl/features/integral_image2D.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/integral_image2D.h#L245) | — | 函数体为空，仅保留接口或初始化列表。 |
| `virtual pcl::IntegralImage2D <DataType, 1>::~IntegralImage2D () = default` | [`features/include/pcl/features/integral_image2D.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/integral_image2D.h#L255) | — | 显式默认定义，未提供自有计算体。 |

## features/include/pcl/features/integral_image_normal.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::IntegralImageNormalEstimation::IntegralImageNormalEstimation ()` | [`features/include/pcl/features/integral_image_normal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/integral_image_normal.h#L107) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `void pcl::IntegralImageNormalEstimation::setBorderPolicy (const BorderPolicy border_policy)` | [`features/include/pcl/features/integral_image_normal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/integral_image_normal.h#L134) | — | 仅更新 `border_policy_`，无逐项遍历。 |
| `void pcl::IntegralImageNormalEstimation::setMaxDepthChangeFactor (float max_depth_change_factor)` | [`features/include/pcl/features/integral_image_normal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/integral_image_normal.h#L162) | — | 仅更新 `max_depth_change_factor_`，无逐项遍历。 |
| `void pcl::IntegralImageNormalEstimation::setNormalSmoothingSize (float normal_smoothing_size)` | [`features/include/pcl/features/integral_image_normal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/integral_image_normal.h#L172) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::IntegralImageNormalEstimation::setNormalEstimationMethod (NormalEstimationMethod normal_estimation_method)` | [`features/include/pcl/features/integral_image_normal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/integral_image_normal.h#L196) | — | 仅更新 `normal_estimation_method_`，无逐项遍历。 |
| `void pcl::IntegralImageNormalEstimation::setDepthDependentSmoothing (bool use_depth_dependent_smoothing)` | [`features/include/pcl/features/integral_image_normal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/integral_image_normal.h#L205) | — | 仅更新 `use_depth_dependent_smoothing_`，无逐项遍历。 |
| `inline void pcl::IntegralImageNormalEstimation::setInputCloud (const typename PointCloudIn::ConstPtr &cloud) override` | [`features/include/pcl/features/integral_image_normal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/integral_image_normal.h#L214) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline float* pcl::IntegralImageNormalEstimation::getDistanceMap ()` | [`features/include/pcl/features/integral_image_normal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/integral_image_normal.h#L239) | — | 仅返回 `distance_map_` 的当前值。 |
| `inline void pcl::IntegralImageNormalEstimation::setViewPoint (float vpx, float vpy, float vpz)` | [`features/include/pcl/features/integral_image_normal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/integral_image_normal.h#L250) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::IntegralImageNormalEstimation::getViewPoint (float &vpx, float &vpy, float &vpz)` | [`features/include/pcl/features/integral_image_normal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/integral_image_normal.h#L267) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::IntegralImageNormalEstimation::useSensorOriginAsViewPoint ()` | [`features/include/pcl/features/integral_image_normal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/integral_image_normal.h#L279) | — | 本层调用 `coeff`，没有独立的批量读写。 |
| `inline void pcl::IntegralImageNormalEstimation::flipNormalTowardsViewpoint (const PointInT &point, float vp_x, float vp_y, float vp_z, float &nx, float &ny, float &nz)` | [`features/include/pcl/features/integral_image_normal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/integral_image_normal.h#L337) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## features/include/pcl/features/intensity_gradient.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::IntensityGradientEstimation::IntensityGradientEstimation ()` | [`features/include/pcl/features/intensity_gradient.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/intensity_gradient.h#L72) | — | 仅更新 `feature_name_`，无逐项遍历。 |
| `inline void pcl::IntensityGradientEstimation::setNumberOfThreads (unsigned int nr_threads = 0)` | [`features/include/pcl/features/intensity_gradient.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/intensity_gradient.h#L80) | — | 仅更新 `threads_`，无逐项遍历。 |

## features/include/pcl/features/intensity_spin.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::IntensitySpinEstimation::IntensitySpinEstimation ()` | [`features/include/pcl/features/intensity_spin.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/intensity_spin.h#L77) | — | 仅更新 `feature_name_`，无逐项遍历。 |
| `inline void pcl::IntensitySpinEstimation::setNrDistanceBins (std::size_t nr_distance_bins)` | [`features/include/pcl/features/intensity_spin.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/intensity_spin.h#L102) | — | 仅更新 `nr_distance_bins_`，无逐项遍历。 |
| `inline int pcl::IntensitySpinEstimation::getNrDistanceBins ()` | [`features/include/pcl/features/intensity_spin.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/intensity_spin.h#L106) | — | 仅返回 `nr_distance_bins_` 的当前值。 |
| `inline void pcl::IntensitySpinEstimation::setNrIntensityBins (std::size_t nr_intensity_bins)` | [`features/include/pcl/features/intensity_spin.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/intensity_spin.h#L112) | — | 仅更新 `nr_intensity_bins_`，无逐项遍历。 |
| `inline int pcl::IntensitySpinEstimation::getNrIntensityBins ()` | [`features/include/pcl/features/intensity_spin.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/intensity_spin.h#L116) | — | 仅返回 `nr_intensity_bins_` 的当前值。 |
| `inline void pcl::IntensitySpinEstimation::setSmoothingBandwith (float sigma)` | [`features/include/pcl/features/intensity_spin.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/intensity_spin.h#L122) | — | 仅更新 `sigma_`，无逐项遍历。 |
| `inline float pcl::IntensitySpinEstimation::getSmoothingBandwith ()` | [`features/include/pcl/features/intensity_spin.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/intensity_spin.h#L126) | — | 仅返回 `sigma_` 的当前值。 |

## features/include/pcl/features/linear_least_squares_normal.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::LinearLeastSquaresNormalEstimation::LinearLeastSquaresNormalEstimation ()` | [`features/include/pcl/features/linear_least_squares_normal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/linear_least_squares_normal.h#L62) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `void pcl::LinearLeastSquaresNormalEstimation::setNormalSmoothingSize (float normal_smoothing_size)` | [`features/include/pcl/features/linear_least_squares_normal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/linear_least_squares_normal.h#L84) | — | 仅更新 `normal_smoothing_size_`，无逐项遍历。 |
| `void pcl::LinearLeastSquaresNormalEstimation::setDepthDependentSmoothing (bool use_depth_dependent_smoothing)` | [`features/include/pcl/features/linear_least_squares_normal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/linear_least_squares_normal.h#L93) | — | 仅更新 `use_depth_dependent_smoothing_`，无逐项遍历。 |
| `void pcl::LinearLeastSquaresNormalEstimation::setMaxDepthChangeFactor (float max_depth_change_factor)` | [`features/include/pcl/features/linear_least_squares_normal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/linear_least_squares_normal.h#L103) | — | 仅更新 `max_depth_change_factor_`，无逐项遍历。 |
| `inline void pcl::LinearLeastSquaresNormalEstimation::setInputCloud (const typename PointCloudIn::ConstPtr &cloud) override` | [`features/include/pcl/features/linear_least_squares_normal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/linear_least_squares_normal.h#L112) | — | 仅更新 `input_`，无逐项遍历。 |

## features/include/pcl/features/moment_invariants.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::MomentInvariantsEstimation::MomentInvariantsEstimation ()` | [`features/include/pcl/features/moment_invariants.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/moment_invariants.h#L72) | — | 仅更新 `feature_name_`，无逐项遍历。 |

## features/include/pcl/features/multiscale_feature_persistence.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::MultiscaleFeaturePersistence::~MultiscaleFeaturePersistence () override = default` | [`features/include/pcl/features/multiscale_feature_persistence.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/multiscale_feature_persistence.h#L79) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::MultiscaleFeaturePersistence::setScalesVector (std::vector<float> &scale_values)` | [`features/include/pcl/features/multiscale_feature_persistence.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/multiscale_feature_persistence.h#L97) | — | 仅更新 `scale_values_`，无逐项遍历。 |
| `inline std::vector<float> pcl::MultiscaleFeaturePersistence::getScalesVector ()` | [`features/include/pcl/features/multiscale_feature_persistence.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/multiscale_feature_persistence.h#L101) | — | 仅返回 `scale_values_` 的当前值。 |
| `inline void pcl::MultiscaleFeaturePersistence::setFeatureEstimator (FeatureEstimatorPtr feature_estimator)` | [`features/include/pcl/features/multiscale_feature_persistence.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/multiscale_feature_persistence.h#L109) | — | 仅更新 `feature_estimator_`，无逐项遍历。 |
| `inline FeatureEstimatorPtr pcl::MultiscaleFeaturePersistence::getFeatureEstimator ()` | [`features/include/pcl/features/multiscale_feature_persistence.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/multiscale_feature_persistence.h#L113) | — | 仅返回 `feature_estimator_` 的当前值。 |
| `inline void pcl::MultiscaleFeaturePersistence::setPointRepresentation (const FeatureRepresentationConstPtr& feature_representation)` | [`features/include/pcl/features/multiscale_feature_persistence.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/multiscale_feature_persistence.h#L119) | — | 仅更新 `feature_representation_`，无逐项遍历。 |
| `inline FeatureRepresentationConstPtr const pcl::MultiscaleFeaturePersistence::getPointRepresentation ()` | [`features/include/pcl/features/multiscale_feature_persistence.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/multiscale_feature_persistence.h#L123) | — | 仅返回 `feature_representation_` 的当前值。 |
| `inline void pcl::MultiscaleFeaturePersistence::setAlpha (float alpha)` | [`features/include/pcl/features/multiscale_feature_persistence.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/multiscale_feature_persistence.h#L129) | — | 仅更新 `alpha_`，无逐项遍历。 |
| `inline float pcl::MultiscaleFeaturePersistence::getAlpha ()` | [`features/include/pcl/features/multiscale_feature_persistence.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/multiscale_feature_persistence.h#L133) | — | 仅返回 `alpha_` 的当前值。 |
| `inline void pcl::MultiscaleFeaturePersistence::setDistanceMetric (NormType distance_metric)` | [`features/include/pcl/features/multiscale_feature_persistence.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/multiscale_feature_persistence.h#L139) | — | 仅更新 `distance_metric_`，无逐项遍历。 |
| `inline NormType pcl::MultiscaleFeaturePersistence::getDistanceMetric ()` | [`features/include/pcl/features/multiscale_feature_persistence.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/multiscale_feature_persistence.h#L143) | — | 仅返回 `distance_metric_` 的当前值。 |

## features/include/pcl/features/narf.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline int pcl::Narf::getNoOfBeamPoints () const` | [`features/include/pcl/features/narf.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/narf.h#L150) | — | 本层调用 `pcl_lrint`，没有独立的批量读写。 |
| `inline const float* pcl::Narf::getDescriptor () const` | [`features/include/pcl/features/narf.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/narf.h#L177) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline float* pcl::Narf::getDescriptor ()` | [`features/include/pcl/features/narf.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/narf.h#L180) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline const int& pcl::Narf::getDescriptorSize () const` | [`features/include/pcl/features/narf.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/narf.h#L183) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline int& pcl::Narf::getDescriptorSize ()` | [`features/include/pcl/features/narf.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/narf.h#L186) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline const Eigen::Vector3f& pcl::Narf::getPosition () const` | [`features/include/pcl/features/narf.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/narf.h#L189) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline Eigen::Vector3f& pcl::Narf::getPosition ()` | [`features/include/pcl/features/narf.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/narf.h#L192) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline const Eigen::Affine3f& pcl::Narf::getTransformation () const` | [`features/include/pcl/features/narf.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/narf.h#L195) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline Eigen::Affine3f& pcl::Narf::getTransformation ()` | [`features/include/pcl/features/narf.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/narf.h#L198) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline const int& pcl::Narf::getSurfacePatchPixelSize () const` | [`features/include/pcl/features/narf.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/narf.h#L201) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline int& pcl::Narf::getSurfacePatchPixelSize ()` | [`features/include/pcl/features/narf.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/narf.h#L204) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline const float& pcl::Narf::getSurfacePatchWorldSize () const` | [`features/include/pcl/features/narf.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/narf.h#L207) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline float& pcl::Narf::getSurfacePatchWorldSize ()` | [`features/include/pcl/features/narf.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/narf.h#L210) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline const float& pcl::Narf::getSurfacePatchRotation () const` | [`features/include/pcl/features/narf.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/narf.h#L213) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline float& pcl::Narf::getSurfacePatchRotation ()` | [`features/include/pcl/features/narf.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/narf.h#L216) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline const float* pcl::Narf::getSurfacePatch () const` | [`features/include/pcl/features/narf.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/narf.h#L219) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline float* pcl::Narf::getSurfacePatch ()` | [`features/include/pcl/features/narf.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/narf.h#L222) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::Narf::freeSurfacePatch ()` | [`features/include/pcl/features/narf.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/narf.h#L225) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `inline void pcl::Narf::setDescriptor (float* descriptor)` | [`features/include/pcl/features/narf.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/narf.h#L230) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::Narf::setSurfacePatch (float* surface_patch)` | [`features/include/pcl/features/narf.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/narf.h#L233) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `pcl::Narf::FeaturePointRepresentation::FeaturePointRepresentation(int nr_dimensions)` | [`features/include/pcl/features/narf.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/narf.h#L242) | — | 仅更新 `this->nr_dimensions_`，无逐项遍历。 |
| `pcl::Narf::FeaturePointRepresentation::~FeaturePointRepresentation () override = default` | [`features/include/pcl/features/narf.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/narf.h#L244) | — | 显式默认定义，未提供自有计算体。 |
| `void pcl::Narf::FeaturePointRepresentation::copyToFloatArray (const PointT& p, float* out) const override` | [`features/include/pcl/features/narf.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/narf.h#L245) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `static const std::string pcl::Narf::getHeaderKeyword ()` | [`features/include/pcl/features/narf.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/narf.h#L271) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |

## features/include/pcl/features/narf_descriptor.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::NarfDescriptor::Parameters::Parameters() = default` | [`features/include/pcl/features/narf_descriptor.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/narf_descriptor.h#L66) | — | 显式默认定义，未提供自有计算体。 |
| `Parameters& pcl::NarfDescriptor::getParameters ()` | [`features/include/pcl/features/narf_descriptor.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/narf_descriptor.h#L88) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |

## features/include/pcl/features/normal_3d.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> inline bool pcl::computePointNormal (const pcl::PointCloud<PointT> &cloud, Eigen::Vector4f &plane_parameters, float &curvature)` | [`features/include/pcl/features/normal_3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/normal_3d.h#L60) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template <typename PointT> inline bool pcl::computePointNormal (const pcl::PointCloud<PointT> &cloud, const pcl::Indices &indices, Eigen::Vector4f &plane_parameters, float &curvature)` | [`features/include/pcl/features/normal_3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/normal_3d.h#L93) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template <typename PointT, typename Scalar> inline void pcl::flipNormalTowardsViewpoint (const PointT &point, float vp_x, float vp_y, float vp_z, Eigen::Matrix<Scalar, 4, 1>& normal)` | [`features/include/pcl/features/normal_3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/normal_3d.h#L121) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template <typename PointT, typename Scalar> inline void pcl::flipNormalTowardsViewpoint (const PointT &point, float vp_x, float vp_y, float vp_z, Eigen::Matrix<Scalar, 3, 1>& normal)` | [`features/include/pcl/features/normal_3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/normal_3d.h#L148) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template <typename PointT> inline void pcl::flipNormalTowardsViewpoint (const PointT &point, float vp_x, float vp_y, float vp_z, float &nx, float &ny, float &nz)` | [`features/include/pcl/features/normal_3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/normal_3d.h#L169) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `pcl::NormalEstimation::NormalEstimation ()` | [`features/include/pcl/features/normal_3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/normal_3d.h#L261) | — | 仅更新 `feature_name_`，无逐项遍历。 |
| `pcl::NormalEstimation::~NormalEstimation () override = default` | [`features/include/pcl/features/normal_3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/normal_3d.h#L267) | — | 显式默认定义，未提供自有计算体。 |
| `inline bool pcl::NormalEstimation::computePointNormal (const pcl::PointCloud<PointInT> &cloud, const pcl::Indices &indices, Eigen::Vector4f &plane_parameters, float &curvature)` | [`features/include/pcl/features/normal_3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/normal_3d.h#L279) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `inline bool pcl::NormalEstimation::computePointNormal (const pcl::PointCloud<PointInT> &cloud, const pcl::Indices &indices, float &nx, float &ny, float &nz, float &curvature)` | [`features/include/pcl/features/normal_3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/normal_3d.h#L308) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `inline void pcl::NormalEstimation::setInputCloud (const PointCloudConstPtr &cloud) override` | [`features/include/pcl/features/normal_3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/normal_3d.h#L327) | — | 本层调用 `coeff`，没有独立的批量读写。 |
| `inline void pcl::NormalEstimation::setViewPoint (float vpx, float vpy, float vpz)` | [`features/include/pcl/features/normal_3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/normal_3d.h#L344) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::NormalEstimation::getViewPoint (float &vpx, float &vpy, float &vpz)` | [`features/include/pcl/features/normal_3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/normal_3d.h#L361) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::NormalEstimation::useSensorOriginAsViewPoint ()` | [`features/include/pcl/features/normal_3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/normal_3d.h#L373) | — | 本层调用 `coeff`，没有独立的批量读写。 |

## features/include/pcl/features/normal_3d_omp.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::NormalEstimationOMP::NormalEstimationOMP (unsigned int nr_threads = 0, int chunk_size = 256)` | [`features/include/pcl/features/normal_3d_omp.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/normal_3d_omp.h#L77) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |

## features/include/pcl/features/normal_based_signature.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::NormalBasedSignatureEstimation::NormalBasedSignatureEstimation ()` | [`features/include/pcl/features/normal_based_signature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/normal_based_signature.h#L77) | — | 函数体为空，仅保留接口或初始化列表。 |
| `inline void pcl::NormalBasedSignatureEstimation::setN (std::size_t n)` | [`features/include/pcl/features/normal_based_signature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/normal_based_signature.h#L85) | — | 仅更新 `N_`，无逐项遍历。 |
| `inline std::size_t pcl::NormalBasedSignatureEstimation::getN ()` | [`features/include/pcl/features/normal_based_signature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/normal_based_signature.h#L89) | — | 仅返回 `N_` 的当前值。 |
| `inline void pcl::NormalBasedSignatureEstimation::setM (std::size_t m)` | [`features/include/pcl/features/normal_based_signature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/normal_based_signature.h#L95) | — | 仅更新 `M_`，无逐项遍历。 |
| `inline std::size_t pcl::NormalBasedSignatureEstimation::getM ()` | [`features/include/pcl/features/normal_based_signature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/normal_based_signature.h#L99) | — | 仅返回 `M_` 的当前值。 |
| `inline void pcl::NormalBasedSignatureEstimation::setNPrime (std::size_t n_prime)` | [`features/include/pcl/features/normal_based_signature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/normal_based_signature.h#L107) | — | 仅更新 `N_prime_`，无逐项遍历。 |
| `inline std::size_t pcl::NormalBasedSignatureEstimation::getNPrime ()` | [`features/include/pcl/features/normal_based_signature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/normal_based_signature.h#L114) | — | 仅返回 `N_prime_` 的当前值。 |
| `inline void pcl::NormalBasedSignatureEstimation::setMPrime (std::size_t m_prime)` | [`features/include/pcl/features/normal_based_signature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/normal_based_signature.h#L122) | — | 仅更新 `M_prime_`，无逐项遍历。 |
| `inline std::size_t pcl::NormalBasedSignatureEstimation::getMPrime ()` | [`features/include/pcl/features/normal_based_signature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/normal_based_signature.h#L129) | — | 仅返回 `M_prime_` 的当前值。 |
| `inline void pcl::NormalBasedSignatureEstimation::setScale (float scale)` | [`features/include/pcl/features/normal_based_signature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/normal_based_signature.h#L135) | — | 仅更新 `scale_h_`，无逐项遍历。 |
| `inline float pcl::NormalBasedSignatureEstimation::getScale ()` | [`features/include/pcl/features/normal_based_signature.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/normal_based_signature.h#L141) | — | 仅返回 `scale_h_` 的当前值。 |

## features/include/pcl/features/organized_edge_detection.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::OrganizedEdgeBase::OrganizedEdgeBase ()` | [`features/include/pcl/features/organized_edge_detection.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/organized_edge_detection.h#L76) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::OrganizedEdgeBase::~OrganizedEdgeBase () override = default` | [`features/include/pcl/features/organized_edge_detection.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/organized_edge_detection.h#L84) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::OrganizedEdgeBase::setDepthDisconThreshold (const float th)` | [`features/include/pcl/features/organized_edge_detection.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/organized_edge_detection.h#L95) | — | 仅更新 `th_depth_discon_`，无逐项遍历。 |
| `inline float pcl::OrganizedEdgeBase::getDepthDisconThreshold () const` | [`features/include/pcl/features/organized_edge_detection.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/organized_edge_detection.h#L103) | — | 仅返回 `th_depth_discon_` 的当前值。 |
| `inline void pcl::OrganizedEdgeBase::setMaxSearchNeighbors (const int max_dist)` | [`features/include/pcl/features/organized_edge_detection.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/organized_edge_detection.h#L110) | — | 仅更新 `max_search_neighbors_`，无逐项遍历。 |
| `inline int pcl::OrganizedEdgeBase::getMaxSearchNeighbors () const` | [`features/include/pcl/features/organized_edge_detection.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/organized_edge_detection.h#L117) | — | 仅返回 `max_search_neighbors_` 的当前值。 |
| `inline void pcl::OrganizedEdgeBase::setEdgeType (int edge_types)` | [`features/include/pcl/features/organized_edge_detection.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/organized_edge_detection.h#L124) | — | 仅更新 `detecting_edge_types_`，无逐项遍历。 |
| `inline int pcl::OrganizedEdgeBase::getEdgeType () const` | [`features/include/pcl/features/organized_edge_detection.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/organized_edge_detection.h#L131) | — | 仅返回 `detecting_edge_types_` 的当前值。 |
| `pcl::OrganizedEdgeBase::Neighbor::Neighbor (int dx, int dy, int didx)` | [`features/include/pcl/features/organized_edge_detection.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/organized_edge_detection.h#L156) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::OrganizedEdgeFromRGB::OrganizedEdgeFromRGB ()` | [`features/include/pcl/features/organized_edge_detection.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/organized_edge_detection.h#L202) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::OrganizedEdgeFromRGB::~OrganizedEdgeFromRGB () override = default` | [`features/include/pcl/features/organized_edge_detection.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/organized_edge_detection.h#L210) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::OrganizedEdgeFromRGB::setRGBCannyLowThreshold (const float th)` | [`features/include/pcl/features/organized_edge_detection.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/organized_edge_detection.h#L220) | — | 仅更新 `th_rgb_canny_low_`，无逐项遍历。 |
| `inline float pcl::OrganizedEdgeFromRGB::getRGBCannyLowThreshold () const` | [`features/include/pcl/features/organized_edge_detection.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/organized_edge_detection.h#L227) | — | 仅返回 `th_rgb_canny_low_` 的当前值。 |
| `inline void pcl::OrganizedEdgeFromRGB::setRGBCannyHighThreshold (const float th)` | [`features/include/pcl/features/organized_edge_detection.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/organized_edge_detection.h#L234) | — | 仅更新 `th_rgb_canny_high_`，无逐项遍历。 |
| `inline float pcl::OrganizedEdgeFromRGB::getRGBCannyHighThreshold () const` | [`features/include/pcl/features/organized_edge_detection.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/organized_edge_detection.h#L241) | — | 仅返回 `th_rgb_canny_high_` 的当前值。 |
| `pcl::OrganizedEdgeFromNormals::OrganizedEdgeFromNormals ()` | [`features/include/pcl/features/organized_edge_detection.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/organized_edge_detection.h#L288) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::OrganizedEdgeFromNormals::~OrganizedEdgeFromNormals () override = default` | [`features/include/pcl/features/organized_edge_detection.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/organized_edge_detection.h#L297) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::OrganizedEdgeFromNormals::setInputNormals (const PointCloudNConstPtr &normals)` | [`features/include/pcl/features/organized_edge_detection.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/organized_edge_detection.h#L309) | — | 仅更新 `normals_`，无逐项遍历。 |
| `inline PointCloudNConstPtr pcl::OrganizedEdgeFromNormals::getInputNormals () const` | [`features/include/pcl/features/organized_edge_detection.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/organized_edge_detection.h#L316) | — | 仅返回 `normals_` 的当前值。 |
| `inline void pcl::OrganizedEdgeFromNormals::setHCCannyLowThreshold (const float th)` | [`features/include/pcl/features/organized_edge_detection.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/organized_edge_detection.h#L323) | — | 仅更新 `th_hc_canny_low_`，无逐项遍历。 |
| `inline float pcl::OrganizedEdgeFromNormals::getHCCannyLowThreshold () const` | [`features/include/pcl/features/organized_edge_detection.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/organized_edge_detection.h#L330) | — | 仅返回 `th_hc_canny_low_` 的当前值。 |
| `inline void pcl::OrganizedEdgeFromNormals::setHCCannyHighThreshold (const float th)` | [`features/include/pcl/features/organized_edge_detection.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/organized_edge_detection.h#L337) | — | 仅更新 `th_hc_canny_high_`，无逐项遍历。 |
| `inline float pcl::OrganizedEdgeFromNormals::getHCCannyHighThreshold () const` | [`features/include/pcl/features/organized_edge_detection.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/organized_edge_detection.h#L344) | — | 仅返回 `th_hc_canny_high_` 的当前值。 |
| `pcl::OrganizedEdgeFromRGBNormals::OrganizedEdgeFromRGBNormals ()` | [`features/include/pcl/features/organized_edge_detection.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/organized_edge_detection.h#L395) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::OrganizedEdgeFromRGBNormals::~OrganizedEdgeFromRGBNormals () override = default` | [`features/include/pcl/features/organized_edge_detection.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/organized_edge_detection.h#L404) | — | 显式默认定义，未提供自有计算体。 |

## features/include/pcl/features/our_cvfh.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::OURCVFHEstimation::OURCVFHEstimation ()` | [`features/include/pcl/features/our_cvfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/our_cvfh.h#L77) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `inline Eigen::Matrix4f pcl::OURCVFHEstimation::createTransFromAxes (Eigen::Vector3f & evx, Eigen::Vector3f & evy, Eigen::Vector3f & evz, Eigen::Affine3f & transformPC, Eigen::Matrix4f & center_mat)` | [`features/include/pcl/features/our_cvfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/our_cvfh.h#L97) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `inline void pcl::OURCVFHEstimation::setViewPoint (float vpx, float vpy, float vpz)` | [`features/include/pcl/features/our_cvfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/our_cvfh.h#L158) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::OURCVFHEstimation::setRadiusNormals (float radius_normals)` | [`features/include/pcl/features/our_cvfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/our_cvfh.h#L169) | — | 仅更新 `radius_normals_`，无逐项遍历。 |
| `inline void pcl::OURCVFHEstimation::getViewPoint (float &vpx, float &vpy, float &vpz)` | [`features/include/pcl/features/our_cvfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/our_cvfh.h#L180) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::OURCVFHEstimation::getCentroidClusters (std::vector<Eigen::Vector3f, Eigen::aligned_allocator<Eigen::Vector3f> > & centroids)` | [`features/include/pcl/features/our_cvfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/our_cvfh.h#L191) | — | 逐项维护邻接或分组状态，下一次访问随已有结果变化。 |
| `inline void pcl::OURCVFHEstimation::getCentroidNormalClusters (std::vector<Eigen::Vector3f, Eigen::aligned_allocator<Eigen::Vector3f> > & centroids)` | [`features/include/pcl/features/our_cvfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/our_cvfh.h#L201) | — | 逐项维护邻接或分组状态，下一次访问随已有结果变化。 |
| `inline void pcl::OURCVFHEstimation::setClusterTolerance (float d)` | [`features/include/pcl/features/our_cvfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/our_cvfh.h#L212) | — | 仅更新 `cluster_tolerance_`，无逐项遍历。 |
| `inline void pcl::OURCVFHEstimation::setEPSAngleThreshold (float d)` | [`features/include/pcl/features/our_cvfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/our_cvfh.h#L221) | — | 仅更新 `eps_angle_threshold_`，无逐项遍历。 |
| `inline void pcl::OURCVFHEstimation::setCurvatureThreshold (float d)` | [`features/include/pcl/features/our_cvfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/our_cvfh.h#L230) | — | 仅更新 `curv_threshold_`，无逐项遍历。 |
| `inline void pcl::OURCVFHEstimation::setMinPoints (std::size_t min)` | [`features/include/pcl/features/our_cvfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/our_cvfh.h#L239) | — | 仅更新 `min_points_`，无逐项遍历。 |
| `inline void pcl::OURCVFHEstimation::setNormalizeBins (bool normalize)` | [`features/include/pcl/features/our_cvfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/our_cvfh.h#L248) | — | 仅更新 `normalize_bins_`，无逐项遍历。 |
| `inline void pcl::OURCVFHEstimation::getClusterIndices (std::vector<pcl::PointIndices> & indices)` | [`features/include/pcl/features/our_cvfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/our_cvfh.h#L257) | — | 仅更新 `indices`，无逐项遍历。 |
| `inline void pcl::OURCVFHEstimation::getClusterAxes (std::vector<short> & cluster_axes)` | [`features/include/pcl/features/our_cvfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/our_cvfh.h#L266) | — | 仅更新 `cluster_axes`，无逐项遍历。 |
| `void pcl::OURCVFHEstimation::setRefineClusters (float rc)` | [`features/include/pcl/features/our_cvfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/our_cvfh.h#L275) | — | 仅更新 `refine_clusters_`，无逐项遍历。 |
| `void pcl::OURCVFHEstimation::getTransforms (std::vector<Eigen::Matrix4f, Eigen::aligned_allocator<Eigen::Matrix4f> > & trans)` | [`features/include/pcl/features/our_cvfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/our_cvfh.h#L284) | — | 仅更新 `trans`，无逐项遍历。 |
| `void pcl::OURCVFHEstimation::getValidTransformsVec (std::vector<bool> & valid)` | [`features/include/pcl/features/our_cvfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/our_cvfh.h#L294) | — | 仅更新 `valid`，无逐项遍历。 |
| `void pcl::OURCVFHEstimation::setAxisRatio (float f)` | [`features/include/pcl/features/our_cvfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/our_cvfh.h#L303) | — | 仅更新 `axis_ratio_`，无逐项遍历。 |
| `void pcl::OURCVFHEstimation::setMinAxisValue (float f)` | [`features/include/pcl/features/our_cvfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/our_cvfh.h#L312) | — | 仅更新 `min_axis_value_`，无逐项遍历。 |

## features/include/pcl/features/pfh.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::PFHEstimation::PFHEstimation ()` | [`features/include/pcl/features/pfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/pfh.h#L101) | — | 仅更新 `feature_name_`，无逐项遍历。 |
| `inline void pcl::PFHEstimation::setMaximumCacheSize (unsigned int cache_size)` | [`features/include/pcl/features/pfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/pfh.h#L114) | — | 仅更新 `max_cache_size_`，无逐项遍历。 |
| `inline unsigned int pcl::PFHEstimation::getMaximumCacheSize ()` | [`features/include/pcl/features/pfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/pfh.h#L121) | — | 仅返回 `max_cache_size_` 的当前值。 |
| `inline void pcl::PFHEstimation::setUseInternalCache (bool use_cache)` | [`features/include/pcl/features/pfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/pfh.h#L138) | — | 仅更新 `use_cache_`，无逐项遍历。 |
| `inline bool pcl::PFHEstimation::getUseInternalCache ()` | [`features/include/pcl/features/pfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/pfh.h#L145) | — | 仅返回 `use_cache_` 的当前值。 |

## features/include/pcl/features/pfhrgb.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::PFHRGBEstimation::PFHRGBEstimation ()` | [`features/include/pcl/features/pfhrgb.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/pfhrgb.h#L65) | — | 仅更新 `feature_name_`，无逐项遍历。 |

## features/include/pcl/features/principal_curvatures.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::PrincipalCurvaturesEstimation::PrincipalCurvaturesEstimation (unsigned int nr_threads = 1, int chunk_size = 256)` | [`features/include/pcl/features/principal_curvatures.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/principal_curvatures.h#L82) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |

## features/include/pcl/features/range_image_border_extractor.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::RangeImageBorderExtractor::LocalSurface::LocalSurface () = default` | [`features/include/pcl/features/range_image_border_extractor.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/range_image_border_extractor.h#L67) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::RangeImageBorderExtractor::ShadowBorderIndices::ShadowBorderIndices () = default` | [`features/include/pcl/features/range_image_border_extractor.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/range_image_border_extractor.h#L81) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::RangeImageBorderExtractor::Parameters::Parameters () = default` | [`features/include/pcl/features/range_image_border_extractor.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/range_image_border_extractor.h#L88) | — | 显式默认定义，未提供自有计算体。 |
| `Parameters& pcl::RangeImageBorderExtractor::getParameters ()` | [`features/include/pcl/features/range_image_border_extractor.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/range_image_border_extractor.h#L138) | — | 仅返回 `parameters_` 的当前值。 |
| `bool pcl::RangeImageBorderExtractor::hasRangeImage () const` | [`features/include/pcl/features/range_image_border_extractor.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/range_image_border_extractor.h#L141) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `const RangeImage& pcl::RangeImageBorderExtractor::getRangeImage () const` | [`features/include/pcl/features/range_image_border_extractor.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/range_image_border_extractor.h#L144) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `float* pcl::RangeImageBorderExtractor::getBorderScoresLeft ()` | [`features/include/pcl/features/range_image_border_extractor.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/range_image_border_extractor.h#L147) | — | 本层调用 `extractBorderScoreImages`，没有独立的批量读写。 |
| `float* pcl::RangeImageBorderExtractor::getBorderScoresRight ()` | [`features/include/pcl/features/range_image_border_extractor.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/range_image_border_extractor.h#L150) | — | 本层调用 `extractBorderScoreImages`，没有独立的批量读写。 |
| `float* pcl::RangeImageBorderExtractor::getBorderScoresTop ()` | [`features/include/pcl/features/range_image_border_extractor.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/range_image_border_extractor.h#L153) | — | 本层调用 `extractBorderScoreImages`，没有独立的批量读写。 |
| `float* pcl::RangeImageBorderExtractor::getBorderScoresBottom ()` | [`features/include/pcl/features/range_image_border_extractor.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/range_image_border_extractor.h#L156) | — | 本层调用 `extractBorderScoreImages`，没有独立的批量读写。 |
| `LocalSurface** pcl::RangeImageBorderExtractor::getSurfaceStructure ()` | [`features/include/pcl/features/range_image_border_extractor.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/range_image_border_extractor.h#L159) | — | 本层调用 `extractLocalSurfaceStructure`，没有独立的批量读写。 |
| `PointCloudOut& pcl::RangeImageBorderExtractor::getBorderDescriptions ()` | [`features/include/pcl/features/range_image_border_extractor.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/range_image_border_extractor.h#L162) | — | 本层调用 `classifyBorders`，没有独立的批量读写。 |
| `ShadowBorderIndices** pcl::RangeImageBorderExtractor::getShadowBorderInformations ()` | [`features/include/pcl/features/range_image_border_extractor.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/range_image_border_extractor.h#L165) | — | 本层调用 `findAndEvaluateShadowBorders`，没有独立的批量读写。 |
| `Eigen::Vector3f** pcl::RangeImageBorderExtractor::getBorderDirections ()` | [`features/include/pcl/features/range_image_border_extractor.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/range_image_border_extractor.h#L168) | — | 本层调用 `calculateBorderDirections`，没有独立的批量读写。 |
| `float* pcl::RangeImageBorderExtractor::getSurfaceChangeScores ()` | [`features/include/pcl/features/range_image_border_extractor.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/range_image_border_extractor.h#L171) | — | 本层调用 `calculateSurfaceChanges`，没有独立的批量读写。 |
| `Eigen::Vector3f* pcl::RangeImageBorderExtractor::getSurfaceChangeDirections ()` | [`features/include/pcl/features/range_image_border_extractor.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/range_image_border_extractor.h#L174) | — | 本层调用 `calculateSurfaceChanges`，没有独立的批量读写。 |

## features/include/pcl/features/rift.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::RIFTEstimation::RIFTEstimation ()` | [`features/include/pcl/features/rift.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/rift.h#L83) | — | 仅更新 `feature_name_`，无逐项遍历。 |
| `inline void pcl::RIFTEstimation::setInputGradient (const PointCloudGradientConstPtr &gradient)` | [`features/include/pcl/features/rift.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/rift.h#L91) | — | 仅更新 `gradient_`，无逐项遍历。 |
| `inline PointCloudGradientConstPtr pcl::RIFTEstimation::getInputGradient () const` | [`features/include/pcl/features/rift.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/rift.h#L95) | — | 仅返回 `gradient_` 的当前值。 |
| `inline void pcl::RIFTEstimation::setNrDistanceBins (int nr_distance_bins)` | [`features/include/pcl/features/rift.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/rift.h#L101) | — | 仅更新 `nr_distance_bins_`，无逐项遍历。 |
| `inline int pcl::RIFTEstimation::getNrDistanceBins () const` | [`features/include/pcl/features/rift.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/rift.h#L105) | — | 仅返回 `nr_distance_bins_` 的当前值。 |
| `inline void pcl::RIFTEstimation::setNrGradientBins (int nr_gradient_bins)` | [`features/include/pcl/features/rift.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/rift.h#L111) | — | 仅更新 `nr_gradient_bins_`，无逐项遍历。 |
| `inline int pcl::RIFTEstimation::getNrGradientBins () const` | [`features/include/pcl/features/rift.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/rift.h#L115) | — | 仅返回 `nr_gradient_bins_` 的当前值。 |

## features/include/pcl/features/rsd.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <int N> void pcl::getFeaturePointCloud (const std::vector<Eigen::MatrixXf, Eigen::aligned_allocator<Eigen::MatrixXf> > &histograms2D, PointCloud<Histogram<N> > &histogramsPC)` | [`features/include/pcl/features/rsd.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/rsd.h#L57) | — | 按数据选择邻域或桶位置，同址更新和边界分支限制直接合批。 |
| `pcl::RSDEstimation::RSDEstimation ()` | [`features/include/pcl/features/rsd.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/rsd.h#L153) | — | 仅更新 `feature_name_`，无逐项遍历。 |
| `inline void pcl::RSDEstimation::setNrSubdivisions (int nr_subdiv)` | [`features/include/pcl/features/rsd.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/rsd.h#L161) | — | 仅更新 `nr_subdiv_`，无逐项遍历。 |
| `inline int pcl::RSDEstimation::getNrSubdivisions () const` | [`features/include/pcl/features/rsd.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/rsd.h#L167) | — | 仅返回 `nr_subdiv_` 的当前值。 |
| `inline void pcl::RSDEstimation::setPlaneRadius (double plane_radius)` | [`features/include/pcl/features/rsd.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/rsd.h#L175) | — | 仅更新 `plane_radius_`，无逐项遍历。 |
| `inline double pcl::RSDEstimation::getPlaneRadius () const` | [`features/include/pcl/features/rsd.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/rsd.h#L181) | — | 仅返回 `plane_radius_` 的当前值。 |
| `inline void pcl::RSDEstimation::setKSearch (int)` | [`features/include/pcl/features/rsd.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/rsd.h#L185) | — | 本层调用 `getClassName`，没有独立的批量读写。 |
| `inline void pcl::RSDEstimation::setSaveHistograms (bool save)` | [`features/include/pcl/features/rsd.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/rsd.h#L195) | — | 仅更新 `save_histograms_`，无逐项遍历。 |
| `inline bool pcl::RSDEstimation::getSaveHistograms () const` | [`features/include/pcl/features/rsd.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/rsd.h#L201) | — | 仅返回 `save_histograms_` 的当前值。 |
| `inline shared_ptr<std::vector<Eigen::MatrixXf, Eigen::aligned_allocator<Eigen::MatrixXf> > > pcl::RSDEstimation::getHistograms () const` | [`features/include/pcl/features/rsd.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/rsd.h#L207) | — | 仅返回 `histograms_` 的当前值。 |

## features/include/pcl/features/shot.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::SHOTEstimationBase::SHOTEstimationBase (int nr_shape_bins = 10)` | [`features/include/pcl/features/shot.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/shot.h#L93) | — | 仅更新 `feature_name_`，无逐项遍历。 |
| `pcl::SHOTEstimationBase::~SHOTEstimationBase () override = default` | [`features/include/pcl/features/shot.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/shot.h#L102) | — | 显式默认定义，未提供自有计算体。 |
| `virtual void pcl::SHOTEstimationBase::setLRFRadius (float radius)` | [`features/include/pcl/features/shot.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/shot.h#L117) | — | 仅更新 `lrf_radius_`，无逐项遍历。 |
| `virtual float pcl::SHOTEstimationBase::getLRFRadius () const` | [`features/include/pcl/features/shot.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/shot.h#L121) | — | 仅返回 `lrf_radius_` 的当前值。 |
| `pcl::SHOTEstimation::SHOTEstimation ()` | [`features/include/pcl/features/shot.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/shot.h#L240) | — | 仅更新 `feature_name_`，无逐项遍历。 |
| `pcl::SHOTEstimation::~SHOTEstimation () override = default` | [`features/include/pcl/features/shot.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/shot.h#L246) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::SHOTColorEstimation::SHOTColorEstimation (bool describe_shape = true, bool describe_color = true)` | [`features/include/pcl/features/shot.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/shot.h#L320) | — | 仅更新 `feature_name_`，无逐项遍历。 |
| `pcl::SHOTColorEstimation::~SHOTColorEstimation () override = default` | [`features/include/pcl/features/shot.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/shot.h#L330) | — | 显式默认定义，未提供自有计算体。 |

## features/include/pcl/features/shot_lrf.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::SHOTLocalReferenceFrameEstimation::SHOTLocalReferenceFrameEstimation ()` | [`features/include/pcl/features/shot_lrf.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/shot_lrf.h#L71) | — | 仅更新 `feature_name_`，无逐项遍历。 |
| `pcl::SHOTLocalReferenceFrameEstimation::~SHOTLocalReferenceFrameEstimation () override = default` | [`features/include/pcl/features/shot_lrf.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/shot_lrf.h#L77) | — | 显式默认定义，未提供自有计算体。 |

## features/include/pcl/features/shot_lrf_omp.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::SHOTLocalReferenceFrameEstimationOMP::SHOTLocalReferenceFrameEstimationOMP ()` | [`features/include/pcl/features/shot_lrf_omp.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/shot_lrf_omp.h#L72) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SHOTLocalReferenceFrameEstimationOMP::~SHOTLocalReferenceFrameEstimationOMP () override = default` | [`features/include/pcl/features/shot_lrf_omp.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/shot_lrf_omp.h#L80) | — | 显式默认定义，未提供自有计算体。 |

## features/include/pcl/features/shot_omp.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::SHOTEstimationOMP::SHOTEstimationOMP (unsigned int nr_threads = 0, int chunk_size = 256)` | [`features/include/pcl/features/shot_omp.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/shot_omp.h#L101) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SHOTColorEstimationOMP::SHOTColorEstimationOMP (bool describe_shape = true, bool describe_color = true, unsigned int nr_threads = 0, int chunk_size = 64)` | [`features/include/pcl/features/shot_omp.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/shot_omp.h#L190) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |

## features/include/pcl/features/spin_image.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::SpinImageEstimation::~SpinImageEstimation () override = default` | [`features/include/pcl/features/spin_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/spin_image.h#L127) | — | 显式默认定义，未提供自有计算体。 |
| `void pcl::SpinImageEstimation::setImageWidth (unsigned int bin_count)` | [`features/include/pcl/features/spin_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/spin_image.h#L133) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `void pcl::SpinImageEstimation::setSupportAngle (double support_angle_cos)` | [`features/include/pcl/features/spin_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/spin_image.h#L165) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::SpinImageEstimation::setMinPointCountInNeighbourhood (unsigned int min_pts_neighb)` | [`features/include/pcl/features/spin_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/spin_image.h#L182) | — | 仅更新 `min_pts_neighb_`，无逐项遍历。 |
| `inline void pcl::SpinImageEstimation::setInputNormals (const PointCloudNConstPtr &normals)` | [`features/include/pcl/features/spin_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/spin_image.h#L198) | — | 仅更新 `input_normals_`，无逐项遍历。 |
| `void pcl::SpinImageEstimation::setRotationAxis (const PointNT& axis)` | [`features/include/pcl/features/spin_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/spin_image.h#L209) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::SpinImageEstimation::setInputRotationAxes (const PointCloudNConstPtr& axes)` | [`features/include/pcl/features/spin_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/spin_image.h#L223) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::SpinImageEstimation::useNormalsAsRotationAxis ()` | [`features/include/pcl/features/spin_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/spin_image.h#L233) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::SpinImageEstimation::setAngularDomain (bool is_angular = true)` | [`features/include/pcl/features/spin_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/spin_image.h#L251) | — | 仅更新 `is_angular_`，无逐项遍历。 |
| `void pcl::SpinImageEstimation::setRadialStructure (bool is_radial = true)` | [`features/include/pcl/features/spin_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/spin_image.h#L261) | — | 仅更新 `is_radial_`，无逐项遍历。 |

## features/include/pcl/features/statistical_multiscale_interest_region_extraction.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::StatisticalMultiscaleInterestRegionExtraction::StatisticalMultiscaleInterestRegionExtraction () = default` | [`features/include/pcl/features/statistical_multiscale_interest_region_extraction.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/statistical_multiscale_interest_region_extraction.h#L73) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::StatisticalMultiscaleInterestRegionExtraction::setScalesVector (std::vector<float> &scale_values)` | [`features/include/pcl/features/statistical_multiscale_interest_region_extraction.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/statistical_multiscale_interest_region_extraction.h#L90) | — | 仅更新 `scale_values_`，无逐项遍历。 |
| `inline std::vector<float> pcl::StatisticalMultiscaleInterestRegionExtraction::getScalesVector ()` | [`features/include/pcl/features/statistical_multiscale_interest_region_extraction.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/statistical_multiscale_interest_region_extraction.h#L94) | — | 仅返回 `scale_values_` 的当前值。 |

## features/include/pcl/features/usc.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::UniqueShapeContext::UniqueShapeContext ()` | [`features/include/pcl/features/usc.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/usc.h#L85) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::UniqueShapeContext::~UniqueShapeContext() override = default` | [`features/include/pcl/features/usc.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/usc.h#L92) | — | 显式默认定义，未提供自有计算体。 |
| `inline std::size_t pcl::UniqueShapeContext::getAzimuthBins () const` | [`features/include/pcl/features/usc.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/usc.h#L95) | — | 仅返回 `azimuth_bins_` 的当前值。 |
| `inline std::size_t pcl::UniqueShapeContext::getElevationBins () const` | [`features/include/pcl/features/usc.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/usc.h#L99) | — | 仅返回 `elevation_bins_` 的当前值。 |
| `inline std::size_t pcl::UniqueShapeContext::getRadiusBins () const` | [`features/include/pcl/features/usc.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/usc.h#L103) | — | 仅返回 `radius_bins_` 的当前值。 |
| `inline void pcl::UniqueShapeContext::setMinimalRadius (double radius)` | [`features/include/pcl/features/usc.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/usc.h#L109) | — | 仅更新 `min_radius_`，无逐项遍历。 |
| `inline double pcl::UniqueShapeContext::getMinimalRadius () const` | [`features/include/pcl/features/usc.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/usc.h#L113) | — | 仅返回 `min_radius_` 的当前值。 |
| `inline void pcl::UniqueShapeContext::setPointDensityRadius (double radius)` | [`features/include/pcl/features/usc.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/usc.h#L120) | — | 仅更新 `point_density_radius_`，无逐项遍历。 |
| `inline double pcl::UniqueShapeContext::getPointDensityRadius () const` | [`features/include/pcl/features/usc.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/usc.h#L124) | — | 仅返回 `point_density_radius_` 的当前值。 |
| `inline void pcl::UniqueShapeContext::setLocalRadius (double radius)` | [`features/include/pcl/features/usc.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/usc.h#L130) | — | 仅更新 `local_radius_`，无逐项遍历。 |
| `inline double pcl::UniqueShapeContext::getLocalRadius () const` | [`features/include/pcl/features/usc.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/usc.h#L134) | — | 仅返回 `local_radius_` 的当前值。 |

## features/include/pcl/features/vfh.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::VFHEstimation::VFHEstimation ()` | [`features/include/pcl/features/vfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/vfh.h#L90) | — | 循环只覆盖固定少量元素，例如 `i < 4`，缺少可直接展开的长批次。 |
| `inline void pcl::VFHEstimation::setViewPoint (float vpx, float vpy, float vpz)` | [`features/include/pcl/features/vfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/vfh.h#L121) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::VFHEstimation::getViewPoint (float &vpx, float &vpy, float &vpz)` | [`features/include/pcl/features/vfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/vfh.h#L130) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::VFHEstimation::setUseGivenNormal (bool use)` | [`features/include/pcl/features/vfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/vfh.h#L141) | — | 仅更新 `use_given_normal_`，无逐项遍历。 |
| `inline void pcl::VFHEstimation::setNormalToUse (const Eigen::Vector3f &normal)` | [`features/include/pcl/features/vfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/vfh.h#L151) | — | 仅更新 `normal_to_use_`，无逐项遍历。 |
| `inline void pcl::VFHEstimation::setUseGivenCentroid (bool use)` | [`features/include/pcl/features/vfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/vfh.h#L160) | — | 仅更新 `use_given_centroid_`，无逐项遍历。 |
| `inline void pcl::VFHEstimation::setCentroidToUse (const Eigen::Vector3f &centroid)` | [`features/include/pcl/features/vfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/vfh.h#L170) | — | 仅更新 `centroid_to_use_`，无逐项遍历。 |
| `inline void pcl::VFHEstimation::setNormalizeBins (bool normalize)` | [`features/include/pcl/features/vfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/vfh.h#L179) | — | 仅更新 `normalize_bins_`，无逐项遍历。 |
| `inline void pcl::VFHEstimation::setNormalizeDistance (bool normalize)` | [`features/include/pcl/features/vfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/vfh.h#L189) | — | 仅更新 `normalize_distances_`，无逐项遍历。 |
| `inline void pcl::VFHEstimation::setFillSizeComponent (bool fill_size)` | [`features/include/pcl/features/vfh.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/vfh.h#L199) | — | 仅更新 `size_component_`，无逐项遍历。 |

## features/src/cppf.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline void RGBtoHSV (const Eigen::Vector4i &in, Eigen::Vector4f &out)` | [`features/src/cppf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/cppf.cpp#L44) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool pcl::computeCPPFPairFeature (const Eigen::Vector4f &p1, const Eigen::Vector4f &n1, const Eigen::Vector4i &c1, const Eigen::Vector4f &p2, const Eigen::Vector4f &n2, const Eigen::Vector4i &c2, float &f1, float &f2, float &f3, float &f4, float &f5, float &f6, float &f7, float &f8, float &f9, float &f10)` | [`features/src/cppf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/cppf.cpp#L76) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |

## features/src/narf.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::Narf::Narf()` | [`features/src/narf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L58) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::Narf::~Narf()` | [`features/src/narf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L64) | — | 释放对象资源，未承担逐元素数值变换。 |
| `pcl::Narf::Narf (const Narf& other)` | [`features/src/narf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L70) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `const Narf& pcl::Narf::operator= (const Narf& other)` | [`features/src/narf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L76) | — | 逐成员复制单个对象，容器成员沿用原赋值操作。 |
| `void pcl::Narf::reset ()` | [`features/src/narf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L86) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::Narf::deepCopy (const Narf& other)` | [`features/src/narf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L100) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `bool pcl::Narf::extractDescriptor (int descriptor_size)` | [`features/src/narf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L130) | — | 按 `descriptor_value_idx<descriptor_size_` 调用 `deg2rad`，暂未识别出可省去的独立数值操作或数据重排。 |
| `bool pcl::Narf::extractFromRangeImage (const RangeImage& range_image, const Eigen::Affine3f& pose, int descriptor_size, float support_size, int surface_patch_pixel_size)` | [`features/src/narf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L199) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `bool pcl::Narf::extractFromRangeImage (const RangeImage& range_image, float x, float y, int descriptor_size, float support_size)` | [`features/src/narf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L221) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `bool pcl::Narf::extractFromRangeImage (const RangeImage& range_image, const InterestPoint& interest_point, int descriptor_size, float support_size)` | [`features/src/narf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L233) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `bool pcl::Narf::extractFromRangeImage (const RangeImage& range_image, const Eigen::Vector3f& interest_point, int descriptor_size, float support_size)` | [`features/src/narf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L240) | — | 本层调用 `getNormalBasedUprightTransformation`，没有独立的批量读写。 |
| `void pcl::Narf::extractFromRangeImageAndAddToList (const RangeImage& range_image, const Eigen::Vector3f& interest_point, int descriptor_size, float support_size, bool rotation_invariant, std::vector<Narf*>& feature_list)` | [`features/src/narf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L331) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::Narf::extractFromRangeImageAndAddToList (const RangeImage& range_image, float image_x, float image_y, int descriptor_size, float support_size, bool rotation_invariant, std::vector<Narf*>& feature_list)` | [`features/src/narf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L353) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `void pcl::Narf::extractForInterestPoints (const RangeImage& range_image, const PointCloud<InterestPoint>& interest_points, int descriptor_size, float support_size, bool rotation_invariant, std::vector<Narf*>& feature_list)` | [`features/src/narf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L365) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `void pcl::Narf::extractForEveryRangeImagePointAndAddToList (const RangeImage& range_image, int descriptor_size, float support_size, bool rotation_invariant, std::vector<Narf*>& feature_list)` | [`features/src/narf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L423) | — | 按 `y<range_image.height` 调用 `extractFromRangeImageAndAddToList`，暂未识别出可省去的独立数值操作或数据重排。 |
| `void pcl::Narf::getRotations (std::vector<float>& rotations, std::vector<float>& strengths) const` | [`features/src/narf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L438) | — | 循环围绕 `insert` 的逐项结果组织，未识别出可单独合批的后处理。 |
| `void pcl::Narf::getRotatedVersions (const RangeImage&, const std::vector<float>& rotations, std::vector<Narf*>& features) const` | [`features/src/narf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L493) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `void pcl::Narf::saveHeader (std::ostream& file) const` | [`features/src/narf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L511) | — | 按流或文件接口处理单次输入输出，顺序由格式约定决定。 |
| `void pcl::Narf::saveBinary (std::ostream& file) const` | [`features/src/narf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L518) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `void pcl::Narf::saveBinary (const std::string& filename) const` | [`features/src/narf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L534) | — | 本层调用 `open`，没有独立的批量读写。 |
| `int pcl::Narf::loadHeader(std::istream& file) const` | [`features/src/narf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L544) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::Narf::loadBinary (std::istream& file)` | [`features/src/narf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L565) | — | 按流或文件接口处理单次输入输出，顺序由格式约定决定。 |
| `void pcl::Narf::loadBinary (const std::string& filename)` | [`features/src/narf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L591) | — | 本层调用 `open`，没有独立的批量读写。 |
| `pcl::NarfDescriptor::NarfDescriptor (const RangeImage* range_image, const pcl::Indices* indices)` | [`features/src/narf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L603) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::NarfDescriptor::~NarfDescriptor () = default` | [`features/src/narf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L609) | — | 显式默认定义，未提供自有计算体。 |
| `void pcl::NarfDescriptor::setRangeImage (const RangeImage* range_image, const pcl::Indices* indices)` | [`features/src/narf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L612) | — | 本层调用 `indicesptr`，没有独立的批量读写。 |
| `void pcl::NarfDescriptor::computeFeature(NarfDescriptor::PointCloudOut& output)` | [`features/src/narf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L624) | — | 按数据选择邻域或桶位置，同址更新和边界分支限制直接合批。 |
| `void pcl::NarfDescriptor::compute(NarfDescriptor::PointCloudOut& output)` | [`features/src/narf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L684) | — | 本层调用 `computeFeature`，没有独立的批量读写。 |

## features/src/ppf.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `bool pcl::computePPFPairFeature (const Eigen::Vector4f &p1, const Eigen::Vector4f &n1, const Eigen::Vector4f &p2, const Eigen::Vector4f &n2, float &f1, float &f2, float &f3, float &f4)` | [`features/src/ppf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/ppf.cpp#L43) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |

## features/src/range_image_border_extractor.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::RangeImageBorderExtractor::RangeImageBorderExtractor(const RangeImage* range_image)` | [`features/src/range_image_border_extractor.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/range_image_border_extractor.cpp#L52) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::RangeImageBorderExtractor::~RangeImageBorderExtractor()` | [`features/src/range_image_border_extractor.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/range_image_border_extractor.cpp#L57) | — | 释放对象资源，未承担逐元素数值变换。 |
| `void pcl::RangeImageBorderExtractor::setRangeImage (const RangeImage* range_image)` | [`features/src/range_image_border_extractor.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/range_image_border_extractor.cpp#L63) | — | 本层调用 `clearData`，没有独立的批量读写。 |
| `void pcl::RangeImageBorderExtractor::clearData ()` | [`features/src/range_image_border_extractor.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/range_image_border_extractor.cpp#L71) | — | 按 `i<range_image_size_during_extraction_` 逐项处理，暂未识别出可省去的独立数值操作或数据重排。 |
| `void pcl::RangeImageBorderExtractor::extractLocalSurfaceStructure ()` | [`features/src/range_image_border_extractor.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/range_image_border_extractor.cpp#L94) | — | 循环围绕 `getPoint` 的逐项结果组织，未识别出可单独合批的后处理。 |
| `void pcl::RangeImageBorderExtractor::extractBorderScoreImages ()` | [`features/src/range_image_border_extractor.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/range_image_border_extractor.cpp#L157) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `float* pcl::RangeImageBorderExtractor::updatedScoresAccordingToNeighborValues (const float* border_scores) const` | [`features/src/range_image_border_extractor.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/range_image_border_extractor.cpp#L201) | — | 逐项维护邻接或分组状态，下一次访问随已有结果变化。 |
| `std::vector<float> pcl::RangeImageBorderExtractor::updatedScoresAccordingToNeighborValues (const std::vector<float>& border_scores) const` | [`features/src/range_image_border_extractor.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/range_image_border_extractor.cpp#L212) | — | 逐项维护邻接或分组状态，下一次访问随已有结果变化。 |
| `void pcl::RangeImageBorderExtractor::updateScoresAccordingToNeighborValues ()` | [`features/src/range_image_border_extractor.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/range_image_border_extractor.cpp#L224) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::RangeImageBorderExtractor::findAndEvaluateShadowBorders ()` | [`features/src/range_image_border_extractor.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/range_image_border_extractor.cpp#L238) | — | 按 `y < static_cast<int>(height)` 调用 `changeScoreAccordingToShadowBorderValue`，暂未识别出可省去的独立数值操作或数据重排。 |
| `float* pcl::RangeImageBorderExtractor::getAnglesImageForBorderDirections ()` | [`features/src/range_image_border_extractor.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/range_image_border_extractor.cpp#L287) | — | 循环围绕 `getPoint` 的逐项结果组织，未识别出可单独合批的后处理。 |
| `float* pcl::RangeImageBorderExtractor::getAnglesImageForSurfaceChangeDirections ()` | [`features/src/range_image_border_extractor.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/range_image_border_extractor.cpp#L322) | — | 循环围绕 `getPoint` 的逐项结果组织，未识别出可单独合批的后处理。 |
| `void pcl::RangeImageBorderExtractor::classifyBorders ()` | [`features/src/range_image_border_extractor.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/range_image_border_extractor.cpp#L364) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `void pcl::RangeImageBorderExtractor::calculateBorderDirections ()` | [`features/src/range_image_border_extractor.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/range_image_border_extractor.cpp#L471) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `void pcl::RangeImageBorderExtractor::calculateSurfaceChanges ()` | [`features/src/range_image_border_extractor.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/range_image_border_extractor.cpp#L553) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `void pcl::RangeImageBorderExtractor::computeFeature (PointCloudOut& output)` | [`features/src/range_image_border_extractor.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/range_image_border_extractor.cpp#L667) | — | 按流或文件接口处理单次输入输出，顺序由格式约定决定。 |
| `void pcl::RangeImageBorderExtractor::compute (PointCloudOut& output)` | [`features/src/range_image_border_extractor.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/range_image_border_extractor.cpp#L694) | — | 本层调用 `computeFeature`，没有独立的批量读写。 |
