# 不做优化

本组共 520 个函数定义

[模块总览](report.md) · [逐文件覆盖](coverage.md)

## filters/include/pcl/filters/approximate_voxel_grid.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::xNdCopyEigenPointFunctor::xNdCopyEigenPointFunctor (const Eigen::VectorXf &p1, PointT &p2)` | [`filters/include/pcl/filters/approximate_voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/approximate_voxel_grid.h#L50) | — | 函数体为空，仅保留接口或初始化列表。 |
| `template<typename Key> inline void pcl::xNdCopyEigenPointFunctor::operator() ()` | [`filters/include/pcl/filters/approximate_voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/approximate_voxel_grid.h#L55) | — | 一次处理一组操作数，批次及访问次序由外层决定。 |
| `pcl::xNdCopyPointEigenFunctor::xNdCopyPointEigenFunctor (const PointT &p1, Eigen::VectorXf &p2)` | [`filters/include/pcl/filters/approximate_voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/approximate_voxel_grid.h#L75) | — | 函数体为空，仅保留接口或初始化列表。 |
| `template<typename Key> inline void pcl::xNdCopyPointEigenFunctor::operator() ()` | [`filters/include/pcl/filters/approximate_voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/approximate_voxel_grid.h#L78) | — | 一次处理一组操作数，批次及访问次序由外层决定。 |
| `pcl::ApproximateVoxelGrid::he::he () = default` | [`filters/include/pcl/filters/approximate_voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/approximate_voxel_grid.h#L114) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::ApproximateVoxelGrid::ApproximateVoxelGrid ()` | [`filters/include/pcl/filters/approximate_voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/approximate_voxel_grid.h#L127) | — | 仅更新 `filter_name_`，无逐项遍历。 |
| `ApproximateVoxelGrid (const pcl::ApproximateVoxelGrid::ApproximateVoxelGrid &src)` | [`filters/include/pcl/filters/approximate_voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/approximate_voxel_grid.h#L140) | — | 按数据选择邻域或桶位置，同址更新和边界分支限制直接合批。 |
| `pcl::ApproximateVoxelGrid::~ApproximateVoxelGrid () override` | [`filters/include/pcl/filters/approximate_voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/approximate_voxel_grid.h#L156) | — | 释放对象资源，未承担逐元素数值变换。 |
| `inline ApproximateVoxelGrid& pcl::ApproximateVoxelGrid::operator = (const ApproximateVoxelGrid &src)` | [`filters/include/pcl/filters/approximate_voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/approximate_voxel_grid.h#L165) | — | 复制对象和哈希槽成员，未发现独立滤波计算。 |
| `inline void pcl::ApproximateVoxelGrid::setLeafSize (const Eigen::Vector3f &leaf_size)` | [`filters/include/pcl/filters/approximate_voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/approximate_voxel_grid.h#L183) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `inline void pcl::ApproximateVoxelGrid::setLeafSize (float lx, float ly, float lz)` | [`filters/include/pcl/filters/approximate_voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/approximate_voxel_grid.h#L195) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `inline Eigen::Vector3f pcl::ApproximateVoxelGrid::getLeafSize () const` | [`filters/include/pcl/filters/approximate_voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/approximate_voxel_grid.h#L202) | — | 仅返回 `leaf_size_` 的当前值。 |
| `inline void pcl::ApproximateVoxelGrid::setDownsampleAllData (bool downsample)` | [`filters/include/pcl/filters/approximate_voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/approximate_voxel_grid.h#L208) | — | 仅更新 `downsample_all_data_`，无逐项遍历。 |
| `inline bool pcl::ApproximateVoxelGrid::getDownsampleAllData () const` | [`filters/include/pcl/filters/approximate_voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/approximate_voxel_grid.h#L214) | — | 仅返回 `downsample_all_data_` 的当前值。 |

## filters/include/pcl/filters/bilateral.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::BilateralFilter::BilateralFilter ()` | [`filters/include/pcl/filters/bilateral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/bilateral.h#L71) | — | 函数体为空，仅保留接口或初始化列表。 |
| `inline void pcl::BilateralFilter::setHalfSize (const double sigma_s)` | [`filters/include/pcl/filters/bilateral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/bilateral.h#L86) | — | 仅更新 `sigma_s_`，无逐项遍历。 |
| `inline double pcl::BilateralFilter::getHalfSize () const` | [`filters/include/pcl/filters/bilateral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/bilateral.h#L91) | — | 仅返回 `sigma_s_` 的当前值。 |
| `inline void pcl::BilateralFilter::setStdDev (const double sigma_r)` | [`filters/include/pcl/filters/bilateral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/bilateral.h#L98) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline double pcl::BilateralFilter::getStdDev () const` | [`filters/include/pcl/filters/bilateral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/bilateral.h#L103) | — | 仅返回 `sigma_r_` 的当前值。 |
| `inline void pcl::BilateralFilter::setSearchMethod (const KdTreePtr &tree)` | [`filters/include/pcl/filters/bilateral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/bilateral.h#L110) | — | 仅更新 `tree_`，无逐项遍历。 |
| `inline double pcl::BilateralFilter::kernel (double x, double sigma)` | [`filters/include/pcl/filters/bilateral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/bilateral.h#L126) | — | 本层调用 `exp`，没有独立的批量读写。 |

## filters/include/pcl/filters/clipper3D.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `virtual pcl::Clipper3D::~Clipper3D () noexcept = default` | [`filters/include/pcl/filters/clipper3D.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/clipper3D.h#L63) | — | 显式默认定义，未提供自有计算体。 |

## filters/include/pcl/filters/conditional_removal.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::PointDataAtOffset::PointDataAtOffset (std::uint8_t datatype, std::uint32_t offset)` | [`filters/include/pcl/filters/conditional_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/conditional_removal.h#L65) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::PointDataAtOffset::PointDataAtOffset ()` | [`filters/include/pcl/filters/conditional_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/conditional_removal.h#L83) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::ComparisonBase::ComparisonBase () = default` | [`filters/include/pcl/filters/conditional_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/conditional_removal.h#L96) | — | 显式默认定义，未提供自有计算体。 |
| `virtual pcl::ComparisonBase::~ComparisonBase () = default` | [`filters/include/pcl/filters/conditional_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/conditional_removal.h#L99) | — | 显式默认定义，未提供自有计算体。 |
| `inline bool pcl::ComparisonBase::isCapable () const` | [`filters/include/pcl/filters/conditional_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/conditional_removal.h#L102) | — | 仅返回 `capable_` 的当前值。 |
| `FieldComparison (const pcl::FieldComparison::FieldComparison &src)` | [`filters/include/pcl/filters/conditional_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/conditional_removal.h#L150) | — | 函数体为空，仅保留接口或初始化列表。 |
| `inline FieldComparison& pcl::FieldComparison::operator = (const FieldComparison &src)` | [`filters/include/pcl/filters/conditional_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/conditional_removal.h#L159) | — | 逐成员复制单个对象，容器成员沿用原赋值操作。 |
| `pcl::FieldComparison::FieldComparison ()` | [`filters/include/pcl/filters/conditional_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/conditional_removal.h#L187) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::PackedRGBComparison::~PackedRGBComparison () override = default` | [`filters/include/pcl/filters/conditional_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/conditional_removal.h#L213) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::PackedRGBComparison::PackedRGBComparison ()` | [`filters/include/pcl/filters/conditional_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/conditional_removal.h#L233) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::PackedHSIComparison::~PackedHSIComparison () override = default` | [`filters/include/pcl/filters/conditional_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/conditional_removal.h#L260) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::PackedHSIComparison::PackedHSIComparison ()` | [`filters/include/pcl/filters/conditional_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/conditional_removal.h#L290) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::TfQuadraticXYZComparison::~TfQuadraticXYZComparison () override = default` | [`filters/include/pcl/filters/conditional_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/conditional_removal.h#L326) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::TfQuadraticXYZComparison::setComparisonOperator (const pcl::ComparisonOps::CompareOp op)` | [`filters/include/pcl/filters/conditional_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/conditional_removal.h#L341) | — | 仅更新 `op_`，无逐项遍历。 |
| `inline void pcl::TfQuadraticXYZComparison::setComparisonMatrix (const Eigen::Matrix3f &matrix)` | [`filters/include/pcl/filters/conditional_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/conditional_removal.h#L349) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `inline void pcl::TfQuadraticXYZComparison::setComparisonMatrix (const Eigen::Matrix4f &homogeneousMatrix)` | [`filters/include/pcl/filters/conditional_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/conditional_removal.h#L361) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::TfQuadraticXYZComparison::setComparisonVector (const Eigen::Vector3f &vector)` | [`filters/include/pcl/filters/conditional_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/conditional_removal.h#L370) | — | 本层调用 `homogeneous`，没有独立的批量读写。 |
| `inline void pcl::TfQuadraticXYZComparison::setComparisonVector (const Eigen::Vector4f &homogeneousVector)` | [`filters/include/pcl/filters/conditional_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/conditional_removal.h#L379) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::TfQuadraticXYZComparison::setComparisonScalar (const float &scalar)` | [`filters/include/pcl/filters/conditional_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/conditional_removal.h#L388) | — | 仅更新 `comp_scalar_`，无逐项遍历。 |
| `inline void pcl::TfQuadraticXYZComparison::transformComparison (const Eigen::Matrix4f &transform)` | [`filters/include/pcl/filters/conditional_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/conditional_removal.h#L403) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `inline void pcl::TfQuadraticXYZComparison::transformComparison (const Eigen::Affine3f &transform)` | [`filters/include/pcl/filters/conditional_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/conditional_removal.h#L419) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `pcl::ConditionBase::ConditionBase ()` | [`filters/include/pcl/filters/conditional_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/conditional_removal.h#L460) | — | 函数体为空，仅保留接口或初始化列表。 |
| `virtual pcl::ConditionBase::~ConditionBase () = default` | [`filters/include/pcl/filters/conditional_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/conditional_removal.h#L465) | — | 显式默认定义，未提供自有计算体。 |
| `inline bool pcl::ConditionBase::isCapable () const` | [`filters/include/pcl/filters/conditional_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/conditional_removal.h#L480) | — | 仅返回 `capable_` 的当前值。 |
| `pcl::ConditionAnd::ConditionAnd ()` | [`filters/include/pcl/filters/conditional_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/conditional_removal.h#L516) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::ConditionOr::ConditionOr ()` | [`filters/include/pcl/filters/conditional_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/conditional_removal.h#L544) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::ConditionalRemoval::ConditionalRemoval (int extract_removed_indices = false)` | [`filters/include/pcl/filters/conditional_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/conditional_removal.h#L621) | — | 仅更新 `filter_name_`，无逐项遍历。 |
| `inline void pcl::ConditionalRemoval::setKeepOrganized (bool val)` | [`filters/include/pcl/filters/conditional_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/conditional_removal.h#L636) | — | 仅更新 `keep_organized_`，无逐项遍历。 |
| `inline bool pcl::ConditionalRemoval::getKeepOrganized () const` | [`filters/include/pcl/filters/conditional_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/conditional_removal.h#L642) | — | 仅返回 `keep_organized_` 的当前值。 |
| `inline void pcl::ConditionalRemoval::setUserFilterValue (float val)` | [`filters/include/pcl/filters/conditional_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/conditional_removal.h#L653) | — | 仅更新 `user_filter_value_`，无逐项遍历。 |

## filters/include/pcl/filters/convolution.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::filters::Convolution::~Convolution () = default` | [`filters/include/pcl/filters/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/convolution.h#L93) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::filters::Convolution::setInputCloud (const PointCloudInConstPtr& cloud)` | [`filters/include/pcl/filters/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/convolution.h#L98) | — | 仅更新 `input_`，无逐项遍历。 |
| `inline void pcl::filters::Convolution::setKernel (const Eigen::ArrayXf& kernel)` | [`filters/include/pcl/filters/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/convolution.h#L103) | — | 仅更新 `kernel_`，无逐项遍历。 |
| `void pcl::filters::Convolution::setBordersPolicy (int policy)` | [`filters/include/pcl/filters/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/convolution.h#L106) | — | 仅更新 `borders_policy_`，无逐项遍历。 |
| `int pcl::filters::Convolution::getBordersPolicy ()` | [`filters/include/pcl/filters/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/convolution.h#L109) | — | 仅返回 `borders_policy_` 的当前值。 |
| `inline void pcl::filters::Convolution::setDistanceThreshold (const float& threshold)` | [`filters/include/pcl/filters/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/convolution.h#L118) | — | 仅更新 `distance_threshold_`，无逐项遍历。 |
| `inline const float & pcl::filters::Convolution::getDistanceThreshold () const` | [`filters/include/pcl/filters/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/convolution.h#L121) | — | 仅返回 `distance_threshold_` 的当前值。 |
| `inline void pcl::filters::Convolution::setNumberOfThreads (unsigned int nr_threads = 0)` | [`filters/include/pcl/filters/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/convolution.h#L126) | — | 仅更新 `threads_`，无逐项遍历。 |
| `void pcl::filters::Convolution::makeInfinite (PointOut& p)` | [`filters/include/pcl/filters/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/convolution.h#L223) | — | 仅更新 `p.x`，无逐项遍历。 |

## filters/include/pcl/filters/convolution_3d.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::filters::ConvolvingKernel::ConvolvingKernel ()` | [`filters/include/pcl/filters/convolution_3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/convolution_3d.h#L64) | — | 函数体为空，仅保留接口或初始化列表。 |
| `virtual pcl::filters::ConvolvingKernel::~ConvolvingKernel() = default` | [`filters/include/pcl/filters/convolution_3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/convolution_3d.h#L67) | — | 显式默认定义，未提供自有计算体。 |
| `void pcl::filters::ConvolvingKernel::setInputCloud (const PointCloudInConstPtr& input)` | [`filters/include/pcl/filters/convolution_3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/convolution_3d.h#L72) | — | 仅更新 `input_`，无逐项遍历。 |
| `virtual bool pcl::filters::ConvolvingKernel::initCompute ()` | [`filters/include/pcl/filters/convolution_3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/convolution_3d.h#L93) | — | 仅返回 `false` 的当前值。 |
| `static void pcl::filters::ConvolvingKernel::makeInfinite (PointOutT& p)` | [`filters/include/pcl/filters/convolution_3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/convolution_3d.h#L99) | — | 仅更新 `p.x`，无逐项遍历。 |
| `pcl::filters::GaussianKernel::GaussianKernel ()` | [`filters/include/pcl/filters/convolution_3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/convolution_3d.h#L126) | — | 函数体为空，仅保留接口或初始化列表。 |
| `inline void pcl::filters::GaussianKernel::setSigma (float sigma)` | [`filters/include/pcl/filters/convolution_3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/convolution_3d.h#L135) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::filters::GaussianKernel::setThresholdRelativeToSigma (float sigma_coefficient)` | [`filters/include/pcl/filters/convolution_3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/convolution_3d.h#L141) | — | 本层调用 `reset`，没有独立的批量读写。 |
| `inline void pcl::filters::GaussianKernel::setThreshold (float threshold)` | [`filters/include/pcl/filters/convolution_3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/convolution_3d.h#L148) | — | 仅更新 `threshold_`，无逐项遍历。 |
| `pcl::filters::GaussianKernelRGB::GaussianKernelRGB ()` | [`filters/include/pcl/filters/convolution_3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/convolution_3d.h#L182) | — | 函数体为空，仅保留接口或初始化列表。 |
| `inline void pcl::filters::Convolution3D::setNumberOfThreads (unsigned int nr_threads = 0)` | [`filters/include/pcl/filters/convolution_3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/convolution_3d.h#L216) | — | 仅更新 `threads_`，无逐项遍历。 |
| `inline void pcl::filters::Convolution3D::setKernel (const KernelT& kernel)` | [`filters/include/pcl/filters/convolution_3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/convolution_3d.h#L222) | — | 仅更新 `kernel_`，无逐项遍历。 |
| `inline void pcl::filters::Convolution3D::setSearchSurface (const PointCloudInConstPtr &cloud)` | [`filters/include/pcl/filters/convolution_3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/convolution_3d.h#L228) | — | 仅更新 `surface_`，无逐项遍历。 |
| `inline PointCloudInConstPtr pcl::filters::Convolution3D::getSearchSurface ()` | [`filters/include/pcl/filters/convolution_3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/convolution_3d.h#L232) | — | 仅返回 `surface_` 的当前值。 |
| `inline void pcl::filters::Convolution3D::setSearchMethod (const KdTreePtr &tree)` | [`filters/include/pcl/filters/convolution_3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/convolution_3d.h#L238) | — | 仅更新 `tree_`，无逐项遍历。 |
| `inline KdTreePtr pcl::filters::Convolution3D::getSearchMethod ()` | [`filters/include/pcl/filters/convolution_3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/convolution_3d.h#L242) | — | 仅返回 `tree_` 的当前值。 |
| `inline void pcl::filters::Convolution3D::setRadiusSearch (double radius)` | [`filters/include/pcl/filters/convolution_3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/convolution_3d.h#L248) | — | 仅更新 `search_radius_`，无逐项遍历。 |
| `inline double pcl::filters::Convolution3D::getRadiusSearch ()` | [`filters/include/pcl/filters/convolution_3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/convolution_3d.h#L252) | — | 仅返回 `search_radius_` 的当前值。 |

## filters/include/pcl/filters/covariance_sampling.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::CovarianceSampling::CovarianceSampling ()` | [`filters/include/pcl/filters/covariance_sampling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/covariance_sampling.h#L81) | — | 仅更新 `filter_name_`，无逐项遍历。 |
| `inline void pcl::CovarianceSampling::setNumberOfSamples (unsigned int samples)` | [`filters/include/pcl/filters/covariance_sampling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/covariance_sampling.h#L87) | — | 仅更新 `num_samples_`，无逐项遍历。 |
| `inline unsigned int pcl::CovarianceSampling::getNumberOfSamples () const` | [`filters/include/pcl/filters/covariance_sampling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/covariance_sampling.h#L92) | — | 仅返回 `num_samples_` 的当前值。 |
| `inline void pcl::CovarianceSampling::setNormals (const NormalsConstPtr &normals)` | [`filters/include/pcl/filters/covariance_sampling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/covariance_sampling.h#L99) | — | 仅更新 `input_normals_`，无逐项遍历。 |
| `inline NormalsConstPtr pcl::CovarianceSampling::getNormals () const` | [`filters/include/pcl/filters/covariance_sampling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/covariance_sampling.h#L104) | — | 仅返回 `input_normals_` 的当前值。 |
| `static bool pcl::CovarianceSampling::sort_dot_list_function (std::pair<int, double> a, std::pair<int, double> b)` | [`filters/include/pcl/filters/covariance_sampling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/covariance_sampling.h#L158) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## filters/include/pcl/filters/crop_box.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::CropBox::CropBox (bool extract_removed_indices = false)` | [`filters/include/pcl/filters/crop_box.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/crop_box.h#L70) | — | 仅更新 `filter_name_`，无逐项遍历。 |
| `inline void pcl::CropBox::setMin (const Eigen::Vector4f &min_pt)` | [`filters/include/pcl/filters/crop_box.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/crop_box.h#L84) | — | 仅更新 `min_pt_`，无逐项遍历。 |
| `inline Eigen::Vector4f pcl::CropBox::getMin () const` | [`filters/include/pcl/filters/crop_box.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/crop_box.h#L93) | — | 仅返回 `min_pt_` 的当前值。 |
| `inline void pcl::CropBox::setMax (const Eigen::Vector4f &max_pt)` | [`filters/include/pcl/filters/crop_box.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/crop_box.h#L102) | — | 仅更新 `max_pt_`，无逐项遍历。 |
| `inline Eigen::Vector4f pcl::CropBox::getMax () const` | [`filters/include/pcl/filters/crop_box.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/crop_box.h#L111) | — | 仅返回 `max_pt_` 的当前值。 |
| `inline void pcl::CropBox::setTranslation (const Eigen::Vector3f &translation)` | [`filters/include/pcl/filters/crop_box.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/crop_box.h#L120) | — | 仅更新 `translation_`，无逐项遍历。 |
| `Eigen::Vector3f pcl::CropBox::getTranslation () const` | [`filters/include/pcl/filters/crop_box.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/crop_box.h#L127) | — | 仅返回 `translation_` 的当前值。 |
| `inline void pcl::CropBox::setRotation (const Eigen::Vector3f &rotation)` | [`filters/include/pcl/filters/crop_box.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/crop_box.h#L136) | — | 仅更新 `rotation_`，无逐项遍历。 |
| `inline Eigen::Vector3f pcl::CropBox::getRotation () const` | [`filters/include/pcl/filters/crop_box.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/crop_box.h#L143) | — | 仅返回 `rotation_` 的当前值。 |
| `inline void pcl::CropBox::setTransform (const Eigen::Affine3f &transform)` | [`filters/include/pcl/filters/crop_box.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/crop_box.h#L152) | — | 仅更新 `transform_`，无逐项遍历。 |
| `inline Eigen::Affine3f pcl::CropBox::getTransform () const` | [`filters/include/pcl/filters/crop_box.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/crop_box.h#L159) | — | 仅返回 `transform_` 的当前值。 |
| `pcl::CropBox<pcl::PCLPointCloud2>::CropBox (bool extract_removed_indices = false)` | [`filters/include/pcl/filters/crop_box.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/crop_box.h#L216) | — | 仅更新 `filter_name_`，无逐项遍历。 |
| `inline void pcl::CropBox<pcl::PCLPointCloud2>::setMin (const Eigen::Vector4f& min_pt)` | [`filters/include/pcl/filters/crop_box.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/crop_box.h#L230) | — | 仅更新 `min_pt_`，无逐项遍历。 |
| `inline Eigen::Vector4f pcl::CropBox<pcl::PCLPointCloud2>::getMin () const` | [`filters/include/pcl/filters/crop_box.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/crop_box.h#L239) | — | 仅返回 `min_pt_` 的当前值。 |
| `inline void pcl::CropBox<pcl::PCLPointCloud2>::setMax (const Eigen::Vector4f &max_pt)` | [`filters/include/pcl/filters/crop_box.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/crop_box.h#L248) | — | 仅更新 `max_pt_`，无逐项遍历。 |
| `inline Eigen::Vector4f pcl::CropBox<pcl::PCLPointCloud2>::getMax () const` | [`filters/include/pcl/filters/crop_box.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/crop_box.h#L257) | — | 仅返回 `max_pt_` 的当前值。 |
| `inline void pcl::CropBox<pcl::PCLPointCloud2>::setTranslation (const Eigen::Vector3f &translation)` | [`filters/include/pcl/filters/crop_box.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/crop_box.h#L266) | — | 仅更新 `translation_`，无逐项遍历。 |
| `inline Eigen::Vector3f pcl::CropBox<pcl::PCLPointCloud2>::getTranslation () const` | [`filters/include/pcl/filters/crop_box.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/crop_box.h#L273) | — | 仅返回 `translation_` 的当前值。 |
| `inline void pcl::CropBox<pcl::PCLPointCloud2>::setRotation (const Eigen::Vector3f &rotation)` | [`filters/include/pcl/filters/crop_box.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/crop_box.h#L282) | — | 仅更新 `rotation_`，无逐项遍历。 |
| `inline Eigen::Vector3f pcl::CropBox<pcl::PCLPointCloud2>::getRotation () const` | [`filters/include/pcl/filters/crop_box.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/crop_box.h#L289) | — | 仅返回 `rotation_` 的当前值。 |
| `inline void pcl::CropBox<pcl::PCLPointCloud2>::setTransform (const Eigen::Affine3f &transform)` | [`filters/include/pcl/filters/crop_box.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/crop_box.h#L298) | — | 仅更新 `transform_`，无逐项遍历。 |
| `inline Eigen::Affine3f pcl::CropBox<pcl::PCLPointCloud2>::getTransform () const` | [`filters/include/pcl/filters/crop_box.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/crop_box.h#L305) | — | 仅返回 `transform_` 的当前值。 |

## filters/include/pcl/filters/crop_hull.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::CropHull::CropHull ()` | [`filters/include/pcl/filters/crop_hull.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/crop_hull.h#L68) | — | 仅更新 `filter_name_`，无逐项遍历。 |
| `inline void pcl::CropHull::setHullIndices (const std::vector<Vertices>& polygons)` | [`filters/include/pcl/filters/crop_hull.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/crop_hull.h#L78) | — | 仅更新 `hull_polygons_`，无逐项遍历。 |
| `std::vector<Vertices> pcl::CropHull::getHullIndices () const` | [`filters/include/pcl/filters/crop_hull.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/crop_hull.h#L86) | — | 仅返回 `hull_polygons_` 的当前值。 |
| `inline void pcl::CropHull::setHullCloud (PointCloudPtr points)` | [`filters/include/pcl/filters/crop_hull.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/crop_hull.h#L95) | — | 仅更新 `hull_cloud_`，无逐项遍历。 |
| `PointCloudPtr pcl::CropHull::getHullCloud () const` | [`filters/include/pcl/filters/crop_hull.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/crop_hull.h#L102) | — | 仅返回 `hull_cloud_` 的当前值。 |
| `inline void pcl::CropHull::setDim (int dim)` | [`filters/include/pcl/filters/crop_hull.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/crop_hull.h#L114) | — | 仅更新 `dim_`，无逐项遍历。 |
| `inline void pcl::CropHull::setCropOutside(bool crop_outside)` | [`filters/include/pcl/filters/crop_hull.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/crop_hull.h#L124) | — | 仅更新 `crop_outside_`，无逐项遍历。 |

## filters/include/pcl/filters/experimental/functor_filter.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::experimental::advanced::FunctorFilter::FunctorFilter(FunctionObjectT function_object, bool extract_removed_indices = false)` | [`filters/include/pcl/filters/experimental/functor_filter.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/experimental/functor_filter.h#L65) | — | 仅更新 `filter_name_`，无逐项遍历。 |
| `const FunctionObjectT& pcl::experimental::advanced::FunctorFilter::getFunctionObject() const noexcept` | [`filters/include/pcl/filters/experimental/functor_filter.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/experimental/functor_filter.h#L71) | — | 仅返回 `functionObject_` 的当前值。 |
| `FunctionObjectT& pcl::experimental::advanced::FunctorFilter::getFunctionObject() noexcept` | [`filters/include/pcl/filters/experimental/functor_filter.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/experimental/functor_filter.h#L77) | — | 仅返回 `functionObject_` 的当前值。 |
| `pcl::experimental::advanced::FunctorFilter::FunctorFilter(bool extract_removed_indices = false)` | [`filters/include/pcl/filters/experimental/functor_filter.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/experimental/functor_filter.h#L116) | — | 仅更新 `filter_name_`，无逐项遍历。 |
| `void pcl::experimental::advanced::FunctorFilter::setFunctionObject(FunctionObjectT function_object) const noexcept` | [`filters/include/pcl/filters/experimental/functor_filter.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/experimental/functor_filter.h#L126) | — | 仅更新 `functionObject_`，无逐项遍历。 |

## filters/include/pcl/filters/extract_indices.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::ExtractIndices::ExtractIndices (bool extract_removed_indices = false)` | [`filters/include/pcl/filters/extract_indices.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/extract_indices.h#L85) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `void pcl::ExtractIndices::applyFilter (Indices &indices) override` | [`filters/include/pcl/filters/extract_indices.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/extract_indices.h#L124) | — | 本层调用 `applyFilterIndices`，没有独立的批量读写。 |
| `pcl::ExtractIndices<pcl::PCLPointCloud2>::ExtractIndices ()` | [`filters/include/pcl/filters/extract_indices.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/extract_indices.h#L168) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## filters/include/pcl/filters/farthest_point_sampling.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::FarthestPointSampling::FarthestPointSampling (bool extract_removed_indices = false)` | [`filters/include/pcl/filters/farthest_point_sampling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/farthest_point_sampling.h#L40) | — | 仅更新 `filter_name_`，无逐项遍历。 |
| `inline void pcl::FarthestPointSampling::setSample (std::size_t sample_size)` | [`filters/include/pcl/filters/farthest_point_sampling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/farthest_point_sampling.h#L51) | — | 仅更新 `sample_size_`，无逐项遍历。 |
| `inline std::size_t pcl::FarthestPointSampling::getSample () const` | [`filters/include/pcl/filters/farthest_point_sampling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/farthest_point_sampling.h#L59) | — | 仅返回 `sample_size_` 的当前值。 |
| `inline void pcl::FarthestPointSampling::setSeed (unsigned int seed)` | [`filters/include/pcl/filters/farthest_point_sampling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/farthest_point_sampling.h#L68) | — | 仅更新 `seed_`，无逐项遍历。 |
| `inline unsigned int pcl::FarthestPointSampling::getSeed () const` | [`filters/include/pcl/filters/farthest_point_sampling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/farthest_point_sampling.h#L76) | — | 仅返回 `seed_` 的当前值。 |
| `inline void pcl::FarthestPointSampling::setNumberOfThreads (unsigned int num_threads)` | [`filters/include/pcl/filters/farthest_point_sampling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/farthest_point_sampling.h#L85) | — | 本层调用 `omp_get_num_procs`，没有独立的批量读写。 |
| `inline unsigned int pcl::FarthestPointSampling::getNumberOfThreads () const` | [`filters/include/pcl/filters/farthest_point_sampling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/farthest_point_sampling.h#L98) | — | 仅返回 `num_threads_` 的当前值。 |

## filters/include/pcl/filters/fast_bilateral.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::FastBilateralFilter::FastBilateralFilter () = default` | [`filters/include/pcl/filters/fast_bilateral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/fast_bilateral.h#L68) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::FastBilateralFilter::~FastBilateralFilter () override = default` | [`filters/include/pcl/filters/fast_bilateral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/fast_bilateral.h#L71) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::FastBilateralFilter::setSigmaS (float sigma_s)` | [`filters/include/pcl/filters/fast_bilateral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/fast_bilateral.h#L77) | — | 仅更新 `sigma_s_`，无逐项遍历。 |
| `inline float pcl::FastBilateralFilter::getSigmaS () const` | [`filters/include/pcl/filters/fast_bilateral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/fast_bilateral.h#L82) | — | 仅返回 `sigma_s_` 的当前值。 |
| `inline void pcl::FastBilateralFilter::setSigmaR (float sigma_r)` | [`filters/include/pcl/filters/fast_bilateral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/fast_bilateral.h#L91) | — | 仅更新 `sigma_r_`，无逐项遍历。 |
| `inline float pcl::FastBilateralFilter::getSigmaR () const` | [`filters/include/pcl/filters/fast_bilateral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/fast_bilateral.h#L96) | — | 仅返回 `sigma_r_` 的当前值。 |
| `pcl::FastBilateralFilter::Array3D::Array3D (const std::size_t width, const std::size_t height, const std::size_t depth)` | [`filters/include/pcl/filters/fast_bilateral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/fast_bilateral.h#L114) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `inline Eigen::Vector2f& pcl::FastBilateralFilter::Array3D::operator () (const std::size_t x, const std::size_t y, const std::size_t z)` | [`filters/include/pcl/filters/fast_bilateral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/fast_bilateral.h#L122) | — | 一次处理一组操作数，批次及访问次序由外层决定。 |
| `inline const Eigen::Vector2f& pcl::FastBilateralFilter::Array3D::operator () (const std::size_t x, const std::size_t y, const std::size_t z) const` | [`filters/include/pcl/filters/fast_bilateral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/fast_bilateral.h#L126) | — | 一次处理一组操作数，批次及访问次序由外层决定。 |
| `inline void pcl::FastBilateralFilter::Array3D::resize (const std::size_t width, const std::size_t height, const std::size_t depth)` | [`filters/include/pcl/filters/fast_bilateral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/fast_bilateral.h#L130) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `inline std::size_t pcl::FastBilateralFilter::Array3D::x_size () const` | [`filters/include/pcl/filters/fast_bilateral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/fast_bilateral.h#L149) | — | 仅返回 `x_dim_` 的当前值。 |
| `inline std::size_t pcl::FastBilateralFilter::Array3D::y_size () const` | [`filters/include/pcl/filters/fast_bilateral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/fast_bilateral.h#L153) | — | 仅返回 `y_dim_` 的当前值。 |
| `inline std::size_t pcl::FastBilateralFilter::Array3D::z_size () const` | [`filters/include/pcl/filters/fast_bilateral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/fast_bilateral.h#L157) | — | 仅返回 `z_dim_` 的当前值。 |
| `inline std::vector<Eigen::Vector2f, Eigen::aligned_allocator<Eigen::Vector2f> >::iterator pcl::FastBilateralFilter::Array3D::begin ()` | [`filters/include/pcl/filters/fast_bilateral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/fast_bilateral.h#L161) | — | 本层调用 `begin`，没有独立的批量读写。 |
| `inline std::vector<Eigen::Vector2f, Eigen::aligned_allocator<Eigen::Vector2f> >::iterator pcl::FastBilateralFilter::Array3D::end ()` | [`filters/include/pcl/filters/fast_bilateral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/fast_bilateral.h#L165) | — | 本层调用 `end`，没有独立的批量读写。 |
| `inline std::vector<Eigen::Vector2f, Eigen::aligned_allocator<Eigen::Vector2f> >::const_iterator pcl::FastBilateralFilter::Array3D::begin () const` | [`filters/include/pcl/filters/fast_bilateral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/fast_bilateral.h#L169) | — | 本层调用 `begin`，没有独立的批量读写。 |
| `inline std::vector<Eigen::Vector2f, Eigen::aligned_allocator<Eigen::Vector2f> >::const_iterator pcl::FastBilateralFilter::Array3D::end () const` | [`filters/include/pcl/filters/fast_bilateral.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/fast_bilateral.h#L173) | — | 本层调用 `end`，没有独立的批量读写。 |

## filters/include/pcl/filters/fast_bilateral_omp.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::FastBilateralFilterOMP::FastBilateralFilterOMP (unsigned int nr_threads = 0)` | [`filters/include/pcl/filters/fast_bilateral_omp.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/fast_bilateral_omp.h#L74) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |

## filters/include/pcl/filters/filter.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::Filter::Filter (bool extract_removed_indices = false)` | [`filters/include/pcl/filters/filter.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/filter.h#L95) | — | 函数体为空，仅保留接口或初始化列表。 |
| `inline IndicesConstPtr const pcl::Filter::getRemovedIndices () const` | [`filters/include/pcl/filters/filter.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/filter.h#L102) | — | 仅返回 `removed_indices_` 的当前值。 |
| `inline void pcl::Filter::getRemovedIndices (PointIndices &pi)` | [`filters/include/pcl/filters/filter.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/filter.h#L111) | — | 仅更新 `pi.indices`，无逐项遍历。 |
| `inline void pcl::Filter::filter (PointCloud &output)` | [`filters/include/pcl/filters/filter.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/filter.h#L120) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `inline const std::string& pcl::Filter::getClassName () const` | [`filters/include/pcl/filters/filter.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/filter.h#L173) | — | 仅返回 `filter_name_` 的当前值。 |
| `pcl::Filter<pcl::PCLPointCloud2>::Filter (bool extract_removed_indices = false)` | [`filters/include/pcl/filters/filter.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/filter.h#L200) | — | 函数体为空，仅保留接口或初始化列表。 |
| `inline IndicesConstPtr const pcl::Filter<pcl::PCLPointCloud2>::getRemovedIndices () const` | [`filters/include/pcl/filters/filter.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/filter.h#L207) | — | 仅返回 `removed_indices_` 的当前值。 |
| `inline void pcl::Filter<pcl::PCLPointCloud2>::getRemovedIndices (PointIndices &pi)` | [`filters/include/pcl/filters/filter.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/filter.h#L216) | — | 仅更新 `pi.indices`，无逐项遍历。 |
| `inline const std::string& pcl::Filter<pcl::PCLPointCloud2>::getClassName () const` | [`filters/include/pcl/filters/filter.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/filter.h#L249) | — | 仅返回 `filter_name_` 的当前值。 |

## filters/include/pcl/filters/filter_indices.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::FilterIndices::FilterIndices (bool extract_removed_indices = false)` | [`filters/include/pcl/filters/filter_indices.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/filter_indices.h#L87) | — | 函数体为空，仅保留接口或初始化列表。 |
| `void pcl::FilterIndices::filter (Indices &indices)` | [`filters/include/pcl/filters/filter_indices.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/filter_indices.h#L99) | — | 本层调用 `initCompute`，没有独立的批量读写。 |
| `inline void pcl::FilterIndices::setNegative (bool negative)` | [`filters/include/pcl/filters/filter_indices.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/filter_indices.h#L114) | — | 仅更新 `negative_`，无逐项遍历。 |
| `inline bool pcl::FilterIndices::getNegative () const` | [`filters/include/pcl/filters/filter_indices.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/filter_indices.h#L123) | — | 仅返回 `negative_` 的当前值。 |
| `inline void pcl::FilterIndices::setKeepOrganized (bool keep_organized)` | [`filters/include/pcl/filters/filter_indices.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/filter_indices.h#L133) | — | 仅更新 `keep_organized_`，无逐项遍历。 |
| `inline bool pcl::FilterIndices::getKeepOrganized () const` | [`filters/include/pcl/filters/filter_indices.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/filter_indices.h#L143) | — | 仅返回 `keep_organized_` 的当前值。 |
| `inline void pcl::FilterIndices::setUserFilterValue (float value)` | [`filters/include/pcl/filters/filter_indices.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/filter_indices.h#L153) | — | 仅更新 `user_filter_value_`，无逐项遍历。 |
| `pcl::FilterIndices<pcl::PCLPointCloud2>::FilterIndices (bool extract_removed_indices = false)` | [`filters/include/pcl/filters/filter_indices.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/filter_indices.h#L203) | — | 函数体为空，仅保留接口或初始化列表。 |
| `inline void pcl::FilterIndices<pcl::PCLPointCloud2>::setNegative (bool negative)` | [`filters/include/pcl/filters/filter_indices.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/filter_indices.h#L221) | — | 仅更新 `negative_`，无逐项遍历。 |
| `inline bool pcl::FilterIndices<pcl::PCLPointCloud2>::getNegative () const` | [`filters/include/pcl/filters/filter_indices.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/filter_indices.h#L230) | — | 仅返回 `negative_` 的当前值。 |
| `inline void pcl::FilterIndices<pcl::PCLPointCloud2>::setKeepOrganized (bool keep_organized)` | [`filters/include/pcl/filters/filter_indices.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/filter_indices.h#L240) | — | 仅更新 `keep_organized_`，无逐项遍历。 |
| `inline bool pcl::FilterIndices<pcl::PCLPointCloud2>::getKeepOrganized () const` | [`filters/include/pcl/filters/filter_indices.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/filter_indices.h#L250) | — | 仅返回 `keep_organized_` 的当前值。 |
| `inline void pcl::FilterIndices<pcl::PCLPointCloud2>::setUserFilterValue (float value)` | [`filters/include/pcl/filters/filter_indices.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/filter_indices.h#L260) | — | 仅更新 `user_filter_value_`，无逐项遍历。 |

## filters/include/pcl/filters/frustum_culling.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::FrustumCulling::FrustumCulling (bool extract_removed_indices = false)` | [`filters/include/pcl/filters/frustum_culling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/frustum_culling.h#L90) | — | 仅更新 `filter_name_`，无逐项遍历。 |
| `void pcl::FrustumCulling::setCameraPose (const Eigen::Matrix4f& camera_pose)` | [`filters/include/pcl/filters/frustum_culling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/frustum_culling.h#L115) | — | 仅更新 `camera_pose_`，无逐项遍历。 |
| `Eigen::Matrix4f pcl::FrustumCulling::getCameraPose () const` | [`filters/include/pcl/filters/frustum_culling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/frustum_culling.h#L122) | — | 仅返回 `camera_pose_` 的当前值。 |
| `void pcl::FrustumCulling::setHorizontalFOV (float hfov)` | [`filters/include/pcl/filters/frustum_culling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/frustum_culling.h#L132) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::FrustumCulling::setHorizontalFOV (float fov_left_bound, float fov_right_bound)` | [`filters/include/pcl/filters/frustum_culling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/frustum_culling.h#L154) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `float pcl::FrustumCulling::getHorizontalFOV() const` | [`filters/include/pcl/filters/frustum_culling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/frustum_culling.h#L168) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::FrustumCulling::getHorizontalFOV (float& fov_left_bound, float& fov_right_bound) const` | [`filters/include/pcl/filters/frustum_culling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/frustum_culling.h#L181) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::FrustumCulling::setVerticalFOV (float vfov)` | [`filters/include/pcl/filters/frustum_culling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/frustum_culling.h#L192) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::FrustumCulling::setVerticalFOV (float fov_lower_bound, float fov_upper_bound)` | [`filters/include/pcl/filters/frustum_culling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/frustum_culling.h#L214) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `float pcl::FrustumCulling::getVerticalFOV() const` | [`filters/include/pcl/filters/frustum_culling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/frustum_culling.h#L228) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::FrustumCulling::getVerticalFOV (float& fov_lower_bound, float& fov_upper_bound) const` | [`filters/include/pcl/filters/frustum_culling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/frustum_culling.h#L241) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::FrustumCulling::setNearPlaneDistance (float np_dist)` | [`filters/include/pcl/filters/frustum_culling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/frustum_culling.h#L251) | — | 本层调用 `PCLException`，没有独立的批量读写。 |
| `float pcl::FrustumCulling::getNearPlaneDistance () const` | [`filters/include/pcl/filters/frustum_culling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/frustum_culling.h#L263) | — | 仅返回 `np_dist_` 的当前值。 |
| `void pcl::FrustumCulling::setFarPlaneDistance (float fp_dist)` | [`filters/include/pcl/filters/frustum_culling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/frustum_culling.h#L273) | — | 本层调用 `PCLException`，没有独立的批量读写。 |
| `float pcl::FrustumCulling::getFarPlaneDistance () const` | [`filters/include/pcl/filters/frustum_culling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/frustum_culling.h#L285) | — | 仅返回 `fp_dist_` 的当前值。 |
| `void pcl::FrustumCulling::setRegionOfInterest (float roi_x, float roi_y, float roi_w, float roi_h)` | [`filters/include/pcl/filters/frustum_culling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/frustum_culling.h#L302) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::FrustumCulling::getRegionOfInterest (float &roi_x, float &roi_y, float &roi_w, float &roi_h) const` | [`filters/include/pcl/filters/frustum_culling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/frustum_culling.h#L326) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |

## filters/include/pcl/filters/grid_minimum.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::GridMinimum::GridMinimum (const float resolution)` | [`filters/include/pcl/filters/grid_minimum.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/grid_minimum.h#L73) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::GridMinimum::~GridMinimum () override = default` | [`filters/include/pcl/filters/grid_minimum.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/grid_minimum.h#L80) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::GridMinimum::setResolution (const float resolution)` | [`filters/include/pcl/filters/grid_minimum.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/grid_minimum.h#L85) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline float pcl::GridMinimum::getResolution ()` | [`filters/include/pcl/filters/grid_minimum.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/grid_minimum.h#L94) | — | 仅返回 `resolution_` 的当前值。 |
| `void pcl::GridMinimum::applyFilter (Indices &indices) override` | [`filters/include/pcl/filters/grid_minimum.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/grid_minimum.h#L113) | — | 本层调用 `applyFilterIndices`，没有独立的批量读写。 |

## filters/include/pcl/filters/impl/approximate_voxel_grid.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> void pcl::ApproximateVoxelGrid<PointT>::flush (PointCloud &output, std::size_t op, he *hhe, int rgba_index, int centroid_size)` | [`filters/include/pcl/filters/impl/approximate_voxel_grid.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/approximate_voxel_grid.hpp#L47) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |

## filters/include/pcl/filters/impl/bilateral.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> void pcl::BilateralFilter<PointT>::applyFilter (PointCloud &output)` | [`filters/include/pcl/filters/impl/bilateral.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/bilateral.hpp#L74) | — | 循环围绕 `radiusSearch` 的逐项结果组织，未识别出可单独合批的后处理。 |

## filters/include/pcl/filters/impl/box_clipper3D.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template<typename PointT> pcl::BoxClipper3D<PointT>::BoxClipper3D (const Eigen::Affine3f& transformation)` | [`filters/include/pcl/filters/impl/box_clipper3D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/box_clipper3D.hpp#L41) | — | 函数体为空，仅保留接口或初始化列表。 |
| `template<typename PointT> pcl::BoxClipper3D<PointT>::BoxClipper3D (const Eigen::Vector3f& rodrigues, const Eigen::Vector3f& translation, const Eigen::Vector3f& box_size)` | [`filters/include/pcl/filters/impl/box_clipper3D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/box_clipper3D.hpp#L48) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `template<typename PointT> pcl::BoxClipper3D<PointT>::~BoxClipper3D () noexcept = default` | [`filters/include/pcl/filters/impl/box_clipper3D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/box_clipper3D.hpp#L55) | — | 显式默认定义，未提供自有计算体。 |
| `template<typename PointT> void pcl::BoxClipper3D<PointT>::setTransformation (const Eigen::Affine3f& transformation)` | [`filters/include/pcl/filters/impl/box_clipper3D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/box_clipper3D.hpp#L59) | — | 仅更新 `transformation_`，无逐项遍历。 |
| `template<typename PointT> void pcl::BoxClipper3D<PointT>::setTransformation (const Eigen::Vector3f& rodrigues, const Eigen::Vector3f& translation, const Eigen::Vector3f& box_size)` | [`filters/include/pcl/filters/impl/box_clipper3D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/box_clipper3D.hpp#L66) | — | 仅更新 `transformation_`，无逐项遍历。 |
| `template<typename PointT> pcl::Clipper3D<PointT>* pcl::BoxClipper3D<PointT>::clone () const` | [`filters/include/pcl/filters/impl/box_clipper3D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/box_clipper3D.hpp#L73) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template<typename PointT> void pcl::BoxClipper3D<PointT>::transformPoint (const PointT& pointIn, PointT& pointOut) const` | [`filters/include/pcl/filters/impl/box_clipper3D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/box_clipper3D.hpp#L80) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template<typename PointT> bool pcl::BoxClipper3D<PointT>::clipLineSegment3D (PointT&, PointT&) const` | [`filters/include/pcl/filters/impl/box_clipper3D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/box_clipper3D.hpp#L118) | — | 本层调用 `logic_error`，没有独立的批量读写。 |
| `template<typename PointT> void pcl::BoxClipper3D<PointT>::clipPlanarPolygon3D (const std::vector<PointT, Eigen::aligned_allocator<PointT> >&, std::vector<PointT, Eigen::aligned_allocator<PointT> >& clipped_polygon) const` | [`filters/include/pcl/filters/impl/box_clipper3D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/box_clipper3D.hpp#L172) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template<typename PointT> void pcl::BoxClipper3D<PointT>::clipPlanarPolygon3D (std::vector<PointT, Eigen::aligned_allocator<PointT> >& polygon) const` | [`filters/include/pcl/filters/impl/box_clipper3D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/box_clipper3D.hpp#L184) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |

## filters/include/pcl/filters/impl/conditional_removal.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> pcl::FieldComparison<PointT>::FieldComparison ( const std::string &field_name, ComparisonOps::CompareOp op, double compare_val)` | [`filters/include/pcl/filters/impl/conditional_removal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/conditional_removal.hpp#L49) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `template <typename PointT> pcl::FieldComparison<PointT>::~FieldComparison ()` | [`filters/include/pcl/filters/impl/conditional_removal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/conditional_removal.hpp#L91) | — | 释放对象资源，未承担逐元素数值变换。 |
| `template <typename PointT> bool pcl::FieldComparison<PointT>::evaluate (const PointT &point) const` | [`filters/include/pcl/filters/impl/conditional_removal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/conditional_removal.hpp#L97) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <typename PointT> pcl::PackedRGBComparison<PointT>::PackedRGBComparison ( const std::string &component_name, ComparisonOps::CompareOp op, double compare_val)` | [`filters/include/pcl/filters/impl/conditional_removal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/conditional_removal.hpp#L133) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `template <typename PointT> bool pcl::PackedRGBComparison<PointT>::evaluate (const PointT &point) const` | [`filters/include/pcl/filters/impl/conditional_removal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/conditional_removal.hpp#L192) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <typename PointT> pcl::PackedHSIComparison<PointT>::PackedHSIComparison ( const std::string &component_name, ComparisonOps::CompareOp op, double compare_val)` | [`filters/include/pcl/filters/impl/conditional_removal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/conditional_removal.hpp#L222) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `template <typename PointT> bool pcl::PackedHSIComparison<PointT>::evaluate (const PointT &point) const` | [`filters/include/pcl/filters/impl/conditional_removal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/conditional_removal.hpp#L288) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template<typename PointT> pcl::TfQuadraticXYZComparison<PointT>::TfQuadraticXYZComparison ()` | [`filters/include/pcl/filters/impl/conditional_removal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/conditional_removal.hpp#L369) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `template<typename PointT> pcl::TfQuadraticXYZComparison<PointT>::TfQuadraticXYZComparison (const pcl::ComparisonOps::CompareOp op, const Eigen::Matrix3f &comparison_matrix, const Eigen::Vector3f &comparison_vector, const float &comparison_scalar, const Eigen::Affine3f &comparison_transform)` | [`filters/include/pcl/filters/impl/conditional_removal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/conditional_removal.hpp#L427) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `template<typename PointT> bool pcl::TfQuadraticXYZComparison<PointT>::evaluate (const PointT &point) const` | [`filters/include/pcl/filters/impl/conditional_removal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/conditional_removal.hpp#L489) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template <typename PointT> int pcl::PointDataAtOffset<PointT>::compare (const PointT& p, const double& val)` | [`filters/include/pcl/filters/impl/conditional_removal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/conditional_removal.hpp#L519) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <typename PointT> void pcl::ConditionBase<PointT>::addComparison (ComparisonBaseConstPtr comparison)` | [`filters/include/pcl/filters/impl/conditional_removal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/conditional_removal.hpp#L560) | — | 本层调用 `isCapable`，没有独立的批量读写。 |
| `template <typename PointT> void pcl::ConditionBase<PointT>::addCondition (Ptr condition)` | [`filters/include/pcl/filters/impl/conditional_removal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/conditional_removal.hpp#L569) | — | 本层调用 `isCapable`，没有独立的批量读写。 |
| `template <typename PointT> bool pcl::ConditionAnd<PointT>::evaluate (const PointT &point) const` | [`filters/include/pcl/filters/impl/conditional_removal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/conditional_removal.hpp#L580) | — | 谓词可能有状态，按逻辑组合短路求值。 |
| `template <typename PointT> bool pcl::ConditionOr<PointT>::evaluate (const PointT &point) const` | [`filters/include/pcl/filters/impl/conditional_removal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/conditional_removal.hpp#L597) | — | 谓词可被替换，必须保留组合判断的短路顺序。 |
| `template <typename PointT> void pcl::ConditionalRemoval<PointT>::setCondition (ConditionBasePtr condition)` | [`filters/include/pcl/filters/impl/conditional_removal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/conditional_removal.hpp#L616) | — | 本层调用 `isCapable`，没有独立的批量读写。 |

## filters/include/pcl/filters/impl/convolution.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointIn, typename PointOut> pcl::filters::Convolution<PointIn, PointOut>::Convolution ()` | [`filters/include/pcl/filters/impl/convolution.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L54) | — | 函数体为空，仅保留接口或初始化列表。 |
| `template <typename PointIn, typename PointOut> void pcl::filters::Convolution<PointIn, PointOut>::initCompute (PointCloud<PointOut>& output)` | [`filters/include/pcl/filters/impl/convolution.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L60) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename PointIn, typename PointOut> inline void pcl::filters::Convolution<PointIn, PointOut>::convolve (const Eigen::ArrayXf& h_kernel, const Eigen::ArrayXf& v_kernel, PointCloud<PointOut>& output)` | [`filters/include/pcl/filters/impl/convolution.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L131) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <typename PointIn, typename PointOut> inline void pcl::filters::Convolution<PointIn, PointOut>::convolve (PointCloud<PointOut>& output)` | [`filters/include/pcl/filters/impl/convolution.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L152) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template<> inline void pcl::filters::Convolution<pcl::RGB, pcl::RGB>::makeInfinite (pcl::RGB& p)` | [`filters/include/pcl/filters/impl/convolution.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L271) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## filters/include/pcl/filters/impl/convolution_3d.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `void pcl::filters::ConvolvingKernel<PointT, pcl::Normal>::makeInfinite (pcl::Normal& n)` | [`filters/include/pcl/filters/impl/convolution_3d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution_3d.hpp#L62) | — | 仅更新 `n.normal_x`，无逐项遍历。 |
| `void pcl::filters::ConvolvingKernel<PointT, pcl::PointXY>::makeInfinite (pcl::PointXY& p)` | [`filters/include/pcl/filters/impl/convolution_3d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution_3d.hpp#L72) | — | 仅更新 `p.x`，无逐项遍历。 |
| `template<typename PointInT, typename PointOutT> bool pcl::filters::GaussianKernel<PointInT, PointOutT>::initCompute ()` | [`filters/include/pcl/filters/impl/convolution_3d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution_3d.hpp#L82) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <typename PointInT, typename PointOutT, typename KernelT> pcl::filters::Convolution3D<PointInT, PointOutT, KernelT>::Convolution3D ()` | [`filters/include/pcl/filters/impl/convolution_3d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution_3d.hpp#L178) | — | 函数体为空，仅保留接口或初始化列表。 |
| `template <typename PointInT, typename PointOutT, typename KernelT> bool pcl::filters::Convolution3D<PointInT, PointOutT, KernelT>::initCompute ()` | [`filters/include/pcl/filters/impl/convolution_3d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution_3d.hpp#L186) | — | 本层调用 `initCompute`，没有独立的批量读写。 |
| `template <typename PointInT, typename PointOutT, typename KernelT> void pcl::filters::Convolution3D<PointInT, PointOutT, KernelT>::convolve (PointCloudOut& output)` | [`filters/include/pcl/filters/impl/convolution_3d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution_3d.hpp#L232) | — | 循环围绕 `radiusSearch` 的逐项结果组织，未识别出可单独合批的后处理。 |

## filters/include/pcl/filters/impl/covariance_sampling.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template<typename PointT, typename PointNT> double pcl::CovarianceSampling<PointT, PointNT>::computeConditionNumber ()` | [`filters/include/pcl/filters/impl/covariance_sampling.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/covariance_sampling.hpp#L85) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template<typename PointT, typename PointNT> double pcl::CovarianceSampling<PointT, PointNT>::computeConditionNumber (const Eigen::Matrix<double, 6, 6> &covariance_matrix)` | [`filters/include/pcl/filters/impl/covariance_sampling.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/covariance_sampling.hpp#L97) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template<typename PointT, typename PointNT> void pcl::CovarianceSampling<PointT, PointNT>::applyFilter (Cloud &output)` | [`filters/include/pcl/filters/impl/covariance_sampling.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/covariance_sampling.hpp#L212) | — | 循环围绕 `applyFilter` 的逐项结果组织，未识别出可单独合批的后处理。 |

## filters/include/pcl/filters/impl/crop_hull.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template<typename PointT> void pcl::CropHull<PointT>::applyFilter (Indices &indices)` | [`filters/include/pcl/filters/impl/crop_hull.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/crop_hull.hpp#L45) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template<typename PointT> template<unsigned PlaneDim1, unsigned PlaneDim2> void pcl::CropHull<PointT>::applyFilter2D (Indices &indices)` | [`filters/include/pcl/filters/impl/crop_hull.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/crop_hull.hpp#L101) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `template<typename PointT> bool pcl::CropHull<PointT>::rayTriangleIntersect (const PointT& point, const Eigen::Vector3f& ray, const Vertices& verts, const PointCloud& cloud)` | [`filters/include/pcl/filters/impl/crop_hull.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/crop_hull.hpp#L212) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |

## filters/include/pcl/filters/impl/extract_indices.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> void pcl::ExtractIndices<PointT>::filterDirectly (PointCloudPtr &cloud)` | [`filters/include/pcl/filters/impl/extract_indices.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/extract_indices.hpp#L47) | — | 已有库级复制或填充，剩余部分主要安排区间和容器。 |
| `template <typename PointT> void pcl::ExtractIndices<PointT>::applyFilter (PointCloud &output)` | [`filters/include/pcl/filters/impl/extract_indices.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/extract_indices.hpp#L78) | — | 已有库级复制或填充，剩余部分主要安排区间和容器。 |

## filters/include/pcl/filters/impl/fast_bilateral.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> std::size_t pcl::FastBilateralFilter<PointT>::Array3D::clamp (const std::size_t min_value, const std::size_t max_value, const std::size_t x)` | [`filters/include/pcl/filters/impl/fast_bilateral.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/fast_bilateral.hpp#L169) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <typename PointT> Eigen::Vector2f pcl::FastBilateralFilter<PointT>::Array3D::trilinear_interpolation (const float x, const float y, const float z)` | [`filters/include/pcl/filters/impl/fast_bilateral.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/fast_bilateral.hpp#L186) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## filters/include/pcl/filters/impl/fast_bilateral_omp.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> void pcl::FastBilateralFilterOMP<PointT>::setNumberOfThreads (unsigned int nr_threads)` | [`filters/include/pcl/filters/impl/fast_bilateral_omp.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/fast_bilateral_omp.hpp#L47) | — | 本层调用 `omp_get_num_procs`，没有独立的批量读写。 |

## filters/include/pcl/filters/impl/filter_indices.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template<typename PointT> void pcl::FilterIndices<PointT>::applyFilter (PointCloud &output)` | [`filters/include/pcl/filters/impl/filter_indices.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/filter_indices.hpp#L77) | — | 循环围绕 `applyFilter` 的逐项结果组织，未识别出可单独合批的后处理。 |

## filters/include/pcl/filters/impl/grid_minimum.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `point_index_idx::point_index_idx (unsigned int idx_, unsigned int cloud_point_index_)` | [`filters/include/pcl/filters/impl/grid_minimum.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/grid_minimum.hpp#L55) | — | 函数体为空，仅保留接口或初始化列表。 |
| `bool point_index_idx::operator < (const point_index_idx &p) const` | [`filters/include/pcl/filters/impl/grid_minimum.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/grid_minimum.hpp#L56) | — | 一次处理一组操作数，批次及访问次序由外层决定。 |
| `template <typename PointT> void pcl::GridMinimum<PointT>::applyFilter (PointCloud &output)` | [`filters/include/pcl/filters/impl/grid_minimum.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/grid_minimum.hpp#L60) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |

## filters/include/pcl/filters/impl/local_maximum.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> void pcl::LocalMaximum<PointT>::applyFilter (PointCloud &output)` | [`filters/include/pcl/filters/impl/local_maximum.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/local_maximum.hpp#L52) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename PointT> void pcl::LocalMaximum<PointT>::applyFilterIndices (Indices &indices)` | [`filters/include/pcl/filters/impl/local_maximum.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/local_maximum.hpp#L72) | — | 循环围绕 `radiusSearch` 的逐项结果组织，未识别出可单独合批的后处理。 |

## filters/include/pcl/filters/impl/model_outlier_removal.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> bool pcl::ModelOutlierRemoval<PointT>::initSACModel (pcl::SacModel model_type)` | [`filters/include/pcl/filters/impl/model_outlier_removal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/model_outlier_removal.hpp#L56) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## filters/include/pcl/filters/impl/morphological_filter.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> void pcl::applyMorphologicalOperator (const typename pcl::PointCloud<PointT>::ConstPtr &cloud_in, float resolution, const int morphological_operator, pcl::PointCloud<PointT> &cloud_out)` | [`filters/include/pcl/filters/impl/morphological_filter.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/morphological_filter.hpp#L56) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |

## filters/include/pcl/filters/impl/normal_space.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template<typename PointT, typename NormalT> bool pcl::NormalSpaceSampling<PointT, NormalT>::initCompute ()` | [`filters/include/pcl/filters/impl/normal_space.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/normal_space.hpp#L47) | — | 本层调用 `initCompute`，没有独立的批量读写。 |
| `template<typename PointT, typename NormalT> bool pcl::NormalSpaceSampling<PointT, NormalT>::isEntireBinSampled (boost::dynamic_bitset<> &array, unsigned int start_index, unsigned int length)` | [`filters/include/pcl/filters/impl/normal_space.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/normal_space.hpp#L66) | — | 抽样次序及状态影响下一次选择，未分离出另一个规整扫描。 |
| `template<typename PointT, typename NormalT> unsigned int pcl::NormalSpaceSampling<PointT, NormalT>::findBin (const float *normal)` | [`filters/include/pcl/filters/impl/normal_space.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/normal_space.hpp#L80) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template<typename PointT, typename NormalT> void pcl::NormalSpaceSampling<PointT, NormalT>::applyFilter (Indices &indices)` | [`filters/include/pcl/filters/impl/normal_space.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/normal_space.hpp#L92) | — | 循环围绕 `sort` 的逐项结果组织，未识别出可单独合批的后处理。 |

## filters/include/pcl/filters/impl/plane_clipper3D.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template<typename PointT> pcl::PlaneClipper3D<PointT>::PlaneClipper3D (const Eigen::Vector4f& plane_params)` | [`filters/include/pcl/filters/impl/plane_clipper3D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/plane_clipper3D.hpp#L41) | — | 函数体为空，仅保留接口或初始化列表。 |
| `template<typename PointT> void pcl::PlaneClipper3D<PointT>::setPlaneParameters (const Eigen::Vector4f& plane_params)` | [`filters/include/pcl/filters/impl/plane_clipper3D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/plane_clipper3D.hpp#L46) | — | 仅更新 `plane_params_`，无逐项遍历。 |
| `template<typename PointT> const Eigen::Vector4f& pcl::PlaneClipper3D<PointT>::getPlaneParameters () const` | [`filters/include/pcl/filters/impl/plane_clipper3D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/plane_clipper3D.hpp#L52) | — | 仅返回 `plane_params_` 的当前值。 |
| `template<typename PointT> pcl::Clipper3D<PointT>* pcl::PlaneClipper3D<PointT>::clone () const` | [`filters/include/pcl/filters/impl/plane_clipper3D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/plane_clipper3D.hpp#L58) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template<typename PointT> float pcl::PlaneClipper3D<PointT>::getDistance (const PointT& point) const` | [`filters/include/pcl/filters/impl/plane_clipper3D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/plane_clipper3D.hpp#L64) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template<typename PointT> bool pcl::PlaneClipper3D<PointT>::clipLineSegment3D (PointT& point1, PointT& point2) const` | [`filters/include/pcl/filters/impl/plane_clipper3D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/plane_clipper3D.hpp#L79) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template<typename PointT> void pcl::PlaneClipper3D<PointT>::clipPlanarPolygon3D (const std::vector<PointT, Eigen::aligned_allocator<PointT> >& polygon, std::vector<PointT, Eigen::aligned_allocator<PointT> >& clipped_polygon) const` | [`filters/include/pcl/filters/impl/plane_clipper3D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/plane_clipper3D.hpp#L108) | — | 多边形裁剪使用前一端点与当前端点的状态并可变长插点。 |
| `template<typename PointT> void pcl::PlaneClipper3D<PointT>::clipPlanarPolygon3D (std::vector<PointT, Eigen::aligned_allocator<PointT> > &polygon) const` | [`filters/include/pcl/filters/impl/plane_clipper3D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/plane_clipper3D.hpp#L165) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |

## filters/include/pcl/filters/impl/project_inliers.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> void pcl::ProjectInliers<PointT>::applyFilter (PointCloud &output)` | [`filters/include/pcl/filters/impl/project_inliers.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/project_inliers.hpp#L56) | — | 入口先配置模型，真正批量计算交给模型的 projectPoints。 |
| `template <typename PointT> bool pcl::ProjectInliers<PointT>::initSACModel (int model_type)` | [`filters/include/pcl/filters/impl/project_inliers.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/project_inliers.hpp#L88) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## filters/include/pcl/filters/impl/pyramid.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> bool pcl::filters::Pyramid<PointT>::initCompute ()` | [`filters/include/pcl/filters/impl/pyramid.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/pyramid.hpp#L53) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template<> void pcl::filters::Pyramid<pcl::RGB>::nullify (pcl::RGB& p)` | [`filters/include/pcl/filters/impl/pyramid.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/pyramid.hpp#L210) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## filters/include/pcl/filters/impl/sampling_surface_normal.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template<typename PointT> void pcl::SamplingSurfaceNormal<PointT>::applyFilter (PointCloud &output)` | [`filters/include/pcl/filters/impl/sampling_surface_normal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/sampling_surface_normal.hpp#L48) | — | 按 `i < npts` 调用 `partition`，暂未识别出可省去的独立数值操作或数据重排。 |
| `template<typename PointT> void pcl::SamplingSurfaceNormal<PointT>::partition ( const PointCloud& cloud, const int first, const int last, const Vector min_values, const Vector max_values, Indices& indices, PointCloud& output)` | [`filters/include/pcl/filters/impl/sampling_surface_normal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/sampling_surface_normal.hpp#L97) | — | 循环仅组织当前对象的局部处理，未找到可独立验收的批量变换。 |
| `template<typename PointT> void pcl::SamplingSurfaceNormal<PointT>::samplePartition ( const PointCloud& data, const int first, const int last, Indices& indices, PointCloud& output)` | [`filters/include/pcl/filters/impl/sampling_surface_normal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/sampling_surface_normal.hpp#L136) | — | 抽样次序及状态影响下一次选择，未分离出另一个规整扫描。 |
| `template<typename PointT> void pcl::SamplingSurfaceNormal<PointT>::computeNormal (const PointCloud& cloud, Eigen::Vector4f &normal, float& curvature)` | [`filters/include/pcl/filters/impl/sampling_surface_normal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/sampling_surface_normal.hpp#L179) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template <typename PointT> void pcl::SamplingSurfaceNormal<PointT>::solvePlaneParameters (const Eigen::Matrix3f &covariance_matrix, float &nx, float &ny, float &nz, float &curvature)` | [`filters/include/pcl/filters/impl/sampling_surface_normal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/sampling_surface_normal.hpp#L250) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template <typename PointT> float pcl::SamplingSurfaceNormal<PointT>::findCutVal ( const PointCloud& cloud, const int cut_dim, const int cut_index)` | [`filters/include/pcl/filters/impl/sampling_surface_normal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/sampling_surface_normal.hpp#L272) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## filters/include/pcl/filters/impl/voxel_grid_covariance.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template<typename PointT> int pcl::VoxelGridCovariance<PointT>::getNeighborhoodAtPoint (const Eigen::Matrix<int, 3, Eigen::Dynamic>& relative_coordinates, const PointT& reference_point, std::vector<LeafConstPtr> &neighbors) const` | [`filters/include/pcl/filters/impl/voxel_grid_covariance.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid_covariance.hpp#L384) | — | 逐项维护邻接或分组状态，下一次访问随已有结果变化。 |
| `template<typename PointT> int pcl::VoxelGridCovariance<PointT>::getNeighborhoodAtPoint (const PointT& reference_point, std::vector<LeafConstPtr> &neighbors) const` | [`filters/include/pcl/filters/impl/voxel_grid_covariance.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid_covariance.hpp#L416) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template<typename PointT> int pcl::VoxelGridCovariance<PointT>::getVoxelAtPoint(const PointT& reference_point, std::vector<LeafConstPtr> &neighbors) const` | [`filters/include/pcl/filters/impl/voxel_grid_covariance.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid_covariance.hpp#L424) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template<typename PointT> int pcl::VoxelGridCovariance<PointT>::getFaceNeighborsAtPoint(const PointT& reference_point, std::vector<LeafConstPtr> &neighbors) const` | [`filters/include/pcl/filters/impl/voxel_grid_covariance.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid_covariance.hpp#L431) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template<typename PointT> int pcl::VoxelGridCovariance<PointT>::getAllNeighborsAtPoint(const PointT& reference_point, std::vector<LeafConstPtr> &neighbors) const` | [`filters/include/pcl/filters/impl/voxel_grid_covariance.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid_covariance.hpp#L447) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template<typename PointT> void pcl::VoxelGridCovariance<PointT>::getDisplayCloud (pcl::PointCloud<PointXYZ>& cell_cloud, int pnt_per_cell) const` | [`filters/include/pcl/filters/impl/voxel_grid_covariance.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid_covariance.hpp#L458) | — | 按 `it != leaves_.end()` 调用 `dist_point`，暂未识别出可省去的独立数值操作或数据重排。 |

## filters/include/pcl/filters/impl/voxel_grid_occlusion_estimation.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> void pcl::VoxelGridOcclusionEstimation<PointT>::initializeVoxelGrid ()` | [`filters/include/pcl/filters/impl/voxel_grid_occlusion_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid_occlusion_estimation.hpp#L45) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template <typename PointT> int pcl::VoxelGridOcclusionEstimation<PointT>::occlusionEstimation (int& out_state, const Eigen::Vector3i& in_target_voxel)` | [`filters/include/pcl/filters/impl/voxel_grid_occlusion_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid_occlusion_estimation.hpp#L75) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template <typename PointT> int pcl::VoxelGridOcclusionEstimation<PointT>::occlusionEstimation (int& out_state, std::vector<Eigen::Vector3i, Eigen::aligned_allocator<Eigen::Vector3i> >& out_ray, const Eigen::Vector3i& in_target_voxel)` | [`filters/include/pcl/filters/impl/voxel_grid_occlusion_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid_occlusion_estimation.hpp#L106) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template <typename PointT> int pcl::VoxelGridOcclusionEstimation<PointT>::occlusionEstimationAll (std::vector<Eigen::Vector3i, Eigen::aligned_allocator<Eigen::Vector3i> >& occluded_voxels)` | [`filters/include/pcl/filters/impl/voxel_grid_occlusion_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid_occlusion_estimation.hpp#L138) | — | 按 `kk <= max_b_.z()` 调用 `rayTraversal`，暂未识别出可省去的独立数值操作或数据重排。 |
| `template <typename PointT> float pcl::VoxelGridOcclusionEstimation<PointT>::rayBoxIntersection (const Eigen::Vector4f& origin, const Eigen::Vector4f& direction)` | [`filters/include/pcl/filters/impl/voxel_grid_occlusion_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid_occlusion_estimation.hpp#L181) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <typename PointT> int pcl::VoxelGridOcclusionEstimation<PointT>::rayTraversal (const Eigen::Vector3i& target_voxel, const Eigen::Vector4f& origin, const Eigen::Vector4f& direction, const float t_min)` | [`filters/include/pcl/filters/impl/voxel_grid_occlusion_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid_occlusion_estimation.hpp#L247) | — | 逐项维护邻接或分组状态，下一次访问随已有结果变化。 |
| `template <typename PointT> int pcl::VoxelGridOcclusionEstimation<PointT>::rayTraversal (std::vector<Eigen::Vector3i, Eigen::aligned_allocator<Eigen::Vector3i> >& out_ray, const Eigen::Vector3i& target_voxel, const Eigen::Vector4f& origin, const Eigen::Vector4f& direction, const float t_min)` | [`filters/include/pcl/filters/impl/voxel_grid_occlusion_estimation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid_occlusion_estimation.hpp#L340) | — | 逐项维护邻接或分组状态，下一次访问随已有结果变化。 |

## filters/include/pcl/filters/local_maximum.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::LocalMaximum::LocalMaximum (bool extract_removed_indices = false)` | [`filters/include/pcl/filters/local_maximum.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/local_maximum.h#L68) | — | 仅更新 `filter_name_`，无逐项遍历。 |
| `inline void pcl::LocalMaximum::setRadius (float radius)` | [`filters/include/pcl/filters/local_maximum.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/local_maximum.h#L78) | — | 仅更新 `radius_`，无逐项遍历。 |
| `inline float pcl::LocalMaximum::getRadius () const` | [`filters/include/pcl/filters/local_maximum.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/local_maximum.h#L84) | — | 仅返回 `radius_` 的当前值。 |
| `inline void pcl::LocalMaximum::setSearchMethod (const SearcherPtr &searcher)` | [`filters/include/pcl/filters/local_maximum.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/local_maximum.h#L91) | — | 仅更新 `searcher_`，无逐项遍历。 |
| `void pcl::LocalMaximum::applyFilter (Indices &indices) override` | [`filters/include/pcl/filters/local_maximum.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/local_maximum.h#L111) | — | 本层调用 `applyFilterIndices`，没有独立的批量读写。 |

## filters/include/pcl/filters/median_filter.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::MedianFilter::MedianFilter () = default` | [`filters/include/pcl/filters/median_filter.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/median_filter.h#L67) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::MedianFilter::setWindowSize (int window_size)` | [`filters/include/pcl/filters/median_filter.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/median_filter.h#L72) | — | 仅更新 `window_size_`，无逐项遍历。 |
| `inline int pcl::MedianFilter::getWindowSize () const` | [`filters/include/pcl/filters/median_filter.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/median_filter.h#L79) | — | 仅返回 `window_size_` 的当前值。 |
| `inline void pcl::MedianFilter::setMaxAllowedMovement (float max_allowed_movement)` | [`filters/include/pcl/filters/median_filter.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/median_filter.h#L86) | — | 仅更新 `max_allowed_movement_`，无逐项遍历。 |
| `inline float pcl::MedianFilter::getMaxAllowedMovement () const` | [`filters/include/pcl/filters/median_filter.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/median_filter.h#L93) | — | 仅返回 `max_allowed_movement_` 的当前值。 |

## filters/include/pcl/filters/model_outlier_removal.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline pcl::ModelOutlierRemoval::ModelOutlierRemoval (bool extract_removed_indices = false)` | [`filters/include/pcl/filters/model_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/model_outlier_removal.h#L89) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `inline void pcl::ModelOutlierRemoval::setModelCoefficients (const pcl::ModelCoefficients& model_coefficients)` | [`filters/include/pcl/filters/model_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/model_outlier_removal.h#L100) | — | 只从模型参数向量复制数据，不遍历点云。 |
| `inline pcl::ModelCoefficients pcl::ModelOutlierRemoval::getModelCoefficients () const` | [`filters/include/pcl/filters/model_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/model_outlier_removal.h#L112) | — | 只将模型系数拷出，等价于短向量复制。 |
| `inline void pcl::ModelOutlierRemoval::setModelType (pcl::SacModel model)` | [`filters/include/pcl/filters/model_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/model_outlier_removal.h#L123) | — | 仅更新 `model_type_`，无逐项遍历。 |
| `inline pcl::SacModel pcl::ModelOutlierRemoval::getModelType () const` | [`filters/include/pcl/filters/model_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/model_outlier_removal.h#L130) | — | 仅返回 `model_type_` 的当前值。 |
| `inline void pcl::ModelOutlierRemoval::setThreshold (float thresh)` | [`filters/include/pcl/filters/model_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/model_outlier_removal.h#L137) | — | 仅更新 `thresh_`，无逐项遍历。 |
| `inline float pcl::ModelOutlierRemoval::getThreshold () const` | [`filters/include/pcl/filters/model_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/model_outlier_removal.h#L144) | — | 仅返回 `thresh_` 的当前值。 |
| `inline void pcl::ModelOutlierRemoval::setInputNormals (const PointCloudNConstPtr normals_ptr)` | [`filters/include/pcl/filters/model_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/model_outlier_removal.h#L151) | — | 仅更新 `cloud_normals_`，无逐项遍历。 |
| `inline PointCloudNConstPtr pcl::ModelOutlierRemoval::getInputNormals () const` | [`filters/include/pcl/filters/model_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/model_outlier_removal.h#L158) | — | 仅返回 `cloud_normals_` 的当前值。 |
| `inline void pcl::ModelOutlierRemoval::setNormalDistanceWeight (const double weight)` | [`filters/include/pcl/filters/model_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/model_outlier_removal.h#L165) | — | 仅更新 `normals_distance_weight_`，无逐项遍历。 |
| `inline double pcl::ModelOutlierRemoval::getNormalDistanceWeight () const` | [`filters/include/pcl/filters/model_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/model_outlier_removal.h#L172) | — | 仅返回 `normals_distance_weight_` 的当前值。 |
| `void pcl::ModelOutlierRemoval::setThresholdFunction (std::function<bool (double)> thresh)` | [`filters/include/pcl/filters/model_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/model_outlier_removal.h#L181) | — | 仅更新 `threshold_function_`，无逐项遍历。 |
| `template <typename T> void pcl::ModelOutlierRemoval::setThresholdFunction (bool (T::*thresh_function) (double), T& instance)` | [`filters/include/pcl/filters/model_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/model_outlier_removal.h#L191) | — | 本层调用 `setThresholdFunction`，没有独立的批量读写。 |
| `inline bool pcl::ModelOutlierRemoval::checkSingleThreshold (double value)` | [`filters/include/pcl/filters/model_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/model_outlier_removal.h#L240) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## filters/include/pcl/filters/normal_refinement.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename NormalT> inline std::vector<float> pcl::assignNormalWeights (const PointCloud<NormalT>& cloud, index_t index, const Indices& k_indices, const std::vector<float>& k_sqr_distances)` | [`filters/include/pcl/filters/normal_refinement.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/normal_refinement.h#L55) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `pcl::NormalRefinement::NormalRefinement ()` | [`filters/include/pcl/filters/normal_refinement.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/normal_refinement.h#L207) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::NormalRefinement::NormalRefinement (const std::vector< Indices >& k_indices, const std::vector< std::vector<float> >& k_sqr_distances)` | [`filters/include/pcl/filters/normal_refinement.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/normal_refinement.h#L219) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `inline void pcl::NormalRefinement::setCorrespondences (const std::vector< Indices >& k_indices, const std::vector< std::vector<float> >& k_sqr_distances)` | [`filters/include/pcl/filters/normal_refinement.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/normal_refinement.h#L232) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::NormalRefinement::getCorrespondences (std::vector< Indices >& k_indices, std::vector< std::vector<float> >& k_sqr_distances)` | [`filters/include/pcl/filters/normal_refinement.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/normal_refinement.h#L243) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `inline void pcl::NormalRefinement::setMaxIterations (unsigned int max_iterations)` | [`filters/include/pcl/filters/normal_refinement.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/normal_refinement.h#L253) | — | 仅更新 `max_iterations_`，无逐项遍历。 |
| `inline unsigned int pcl::NormalRefinement::getMaxIterations ()` | [`filters/include/pcl/filters/normal_refinement.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/normal_refinement.h#L262) | — | 仅返回 `max_iterations_` 的当前值。 |
| `inline void pcl::NormalRefinement::setConvergenceThreshold (float convergence_threshold)` | [`filters/include/pcl/filters/normal_refinement.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/normal_refinement.h#L271) | — | 仅更新 `convergence_threshold_`，无逐项遍历。 |
| `inline float pcl::NormalRefinement::getConvergenceThreshold ()` | [`filters/include/pcl/filters/normal_refinement.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/normal_refinement.h#L280) | — | 仅返回 `convergence_threshold_` 的当前值。 |

## filters/include/pcl/filters/normal_space.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::NormalSpaceSampling::NormalSpaceSampling ()` | [`filters/include/pcl/filters/normal_space.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/normal_space.h#L73) | — | 函数体为空，仅保留接口或初始化列表。 |
| `explicit pcl::NormalSpaceSampling::NormalSpaceSampling (bool extract_removed_indices)` | [`filters/include/pcl/filters/normal_space.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/normal_space.h#L78) | — | 仅更新 `filter_name_`，无逐项遍历。 |
| `inline void pcl::NormalSpaceSampling::setSample (unsigned int sample)` | [`filters/include/pcl/filters/normal_space.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/normal_space.h#L93) | — | 仅更新 `sample_`，无逐项遍历。 |
| `inline unsigned int pcl::NormalSpaceSampling::getSample () const` | [`filters/include/pcl/filters/normal_space.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/normal_space.h#L98) | — | 仅返回 `sample_` 的当前值。 |
| `inline void pcl::NormalSpaceSampling::setSeed (unsigned int seed)` | [`filters/include/pcl/filters/normal_space.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/normal_space.h#L105) | — | 仅更新 `seed_`，无逐项遍历。 |
| `inline unsigned int pcl::NormalSpaceSampling::getSeed () const` | [`filters/include/pcl/filters/normal_space.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/normal_space.h#L110) | — | 仅返回 `seed_` 的当前值。 |
| `inline void pcl::NormalSpaceSampling::setBins (unsigned int binsx, unsigned int binsy, unsigned int binsz)` | [`filters/include/pcl/filters/normal_space.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/normal_space.h#L119) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::NormalSpaceSampling::getBins (unsigned int& binsx, unsigned int& binsy, unsigned int& binsz) const` | [`filters/include/pcl/filters/normal_space.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/normal_space.h#L132) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::NormalSpaceSampling::setNormals (const NormalsConstPtr &normals)` | [`filters/include/pcl/filters/normal_space.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/normal_space.h#L143) | — | 仅更新 `input_normals_`，无逐项遍历。 |
| `inline NormalsConstPtr pcl::NormalSpaceSampling::getNormals () const` | [`filters/include/pcl/filters/normal_space.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/normal_space.h#L147) | — | 仅返回 `input_normals_` 的当前值。 |

## filters/include/pcl/filters/passthrough.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::PassThrough::PassThrough (bool extract_removed_indices = false)` | [`filters/include/pcl/filters/passthrough.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/passthrough.h#L98) | — | 仅更新 `filter_name_`，无逐项遍历。 |
| `inline void pcl::PassThrough::setFilterFieldName (const std::string &field_name)` | [`filters/include/pcl/filters/passthrough.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/passthrough.h#L111) | — | 仅更新 `filter_field_name_`，无逐项遍历。 |
| `inline std::string const pcl::PassThrough::getFilterFieldName () const` | [`filters/include/pcl/filters/passthrough.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/passthrough.h#L120) | — | 仅返回 `filter_field_name_` 的当前值。 |
| `inline void pcl::PassThrough::setFilterLimits (const float &limit_min, const float &limit_max)` | [`filters/include/pcl/filters/passthrough.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/passthrough.h#L131) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::PassThrough::getFilterLimits (float &limit_min, float &limit_max) const` | [`filters/include/pcl/filters/passthrough.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/passthrough.h#L142) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline bool pcl::PassThrough::getFilterLimitsNegative () const` | [`filters/include/pcl/filters/passthrough.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/passthrough.h#L153) | — | 仅返回 `negative_` 的当前值。 |
| `pcl::PassThrough<pcl::PCLPointCloud2>::PassThrough (bool extract_removed_indices = false)` | [`filters/include/pcl/filters/passthrough.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/passthrough.h#L214) | — | 仅更新 `filter_name_`，无逐项遍历。 |
| `inline void pcl::PassThrough<pcl::PCLPointCloud2>::setFilterFieldName (const std::string &field_name)` | [`filters/include/pcl/filters/passthrough.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/passthrough.h#L226) | — | 仅更新 `filter_field_name_`，无逐项遍历。 |
| `inline std::string const pcl::PassThrough<pcl::PCLPointCloud2>::getFilterFieldName () const` | [`filters/include/pcl/filters/passthrough.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/passthrough.h#L233) | — | 仅返回 `filter_field_name_` 的当前值。 |
| `inline void pcl::PassThrough<pcl::PCLPointCloud2>::setFilterLimits (const double &limit_min, const double &limit_max)` | [`filters/include/pcl/filters/passthrough.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/passthrough.h#L243) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::PassThrough<pcl::PCLPointCloud2>::getFilterLimits (double &limit_min, double &limit_max) const` | [`filters/include/pcl/filters/passthrough.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/passthrough.h#L255) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |

## filters/include/pcl/filters/plane_clipper3D.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `virtual pcl::PlaneClipper3D::~PlaneClipper3D () noexcept = default` | [`filters/include/pcl/filters/plane_clipper3D.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/plane_clipper3D.h#L66) | — | 显式默认定义，未提供自有计算体。 |

## filters/include/pcl/filters/project_inliers.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::ProjectInliers::ProjectInliers ()` | [`filters/include/pcl/filters/project_inliers.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/project_inliers.h#L74) | — | 仅更新 `filter_name_`，无逐项遍历。 |
| `pcl::ProjectInliers::~ProjectInliers () override = default` | [`filters/include/pcl/filters/project_inliers.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/project_inliers.h#L80) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::ProjectInliers::setModelType (int model)` | [`filters/include/pcl/filters/project_inliers.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/project_inliers.h#L85) | — | 仅更新 `model_type_`，无逐项遍历。 |
| `inline int pcl::ProjectInliers::getModelType ()` | [`filters/include/pcl/filters/project_inliers.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/project_inliers.h#L92) | — | 仅返回 `model_type_` 的当前值。 |
| `inline void pcl::ProjectInliers::setModelCoefficients (const ModelCoefficientsConstPtr &model)` | [`filters/include/pcl/filters/project_inliers.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/project_inliers.h#L101) | — | 仅更新 `model_`，无逐项遍历。 |
| `inline ModelCoefficientsConstPtr pcl::ProjectInliers::getModelCoefficients ()` | [`filters/include/pcl/filters/project_inliers.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/project_inliers.h#L108) | — | 仅返回 `model_` 的当前值。 |
| `inline void pcl::ProjectInliers::setCopyAllData (bool val)` | [`filters/include/pcl/filters/project_inliers.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/project_inliers.h#L117) | — | 仅更新 `copy_all_data_`，无逐项遍历。 |
| `inline bool pcl::ProjectInliers::getCopyAllData ()` | [`filters/include/pcl/filters/project_inliers.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/project_inliers.h#L124) | — | 仅返回 `copy_all_data_` 的当前值。 |
| `pcl::ProjectInliers<pcl::PCLPointCloud2>::ProjectInliers ()` | [`filters/include/pcl/filters/project_inliers.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/project_inliers.h#L177) | — | 仅更新 `filter_name_`，无逐项遍历。 |
| `pcl::ProjectInliers<pcl::PCLPointCloud2>::~ProjectInliers () override = default` | [`filters/include/pcl/filters/project_inliers.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/project_inliers.h#L183) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::ProjectInliers<pcl::PCLPointCloud2>::setModelType (int model)` | [`filters/include/pcl/filters/project_inliers.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/project_inliers.h#L188) | — | 仅更新 `model_type_`，无逐项遍历。 |
| `inline int pcl::ProjectInliers<pcl::PCLPointCloud2>::getModelType () const` | [`filters/include/pcl/filters/project_inliers.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/project_inliers.h#L195) | — | 仅返回 `model_type_` 的当前值。 |
| `inline void pcl::ProjectInliers<pcl::PCLPointCloud2>::setModelCoefficients (const ModelCoefficientsConstPtr &model)` | [`filters/include/pcl/filters/project_inliers.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/project_inliers.h#L204) | — | 仅更新 `model_`，无逐项遍历。 |
| `inline ModelCoefficientsConstPtr pcl::ProjectInliers<pcl::PCLPointCloud2>::getModelCoefficients () const` | [`filters/include/pcl/filters/project_inliers.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/project_inliers.h#L211) | — | 仅返回 `model_` 的当前值。 |
| `inline void pcl::ProjectInliers<pcl::PCLPointCloud2>::setCopyAllFields (bool val)` | [`filters/include/pcl/filters/project_inliers.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/project_inliers.h#L220) | — | 仅更新 `copy_all_fields_`，无逐项遍历。 |
| `inline bool pcl::ProjectInliers<pcl::PCLPointCloud2>::getCopyAllFields () const` | [`filters/include/pcl/filters/project_inliers.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/project_inliers.h#L227) | — | 仅返回 `copy_all_fields_` 的当前值。 |
| `inline void pcl::ProjectInliers<pcl::PCLPointCloud2>::setCopyAllData (bool val)` | [`filters/include/pcl/filters/project_inliers.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/project_inliers.h#L236) | — | 仅更新 `copy_all_data_`，无逐项遍历。 |
| `inline bool pcl::ProjectInliers<pcl::PCLPointCloud2>::getCopyAllData () const` | [`filters/include/pcl/filters/project_inliers.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/project_inliers.h#L243) | — | 仅返回 `copy_all_data_` 的当前值。 |

## filters/include/pcl/filters/pyramid.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::filters::Pyramid::Pyramid (int levels = 4)` | [`filters/include/pcl/filters/pyramid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/pyramid.h#L70) | — | 函数体为空，仅保留接口或初始化列表。 |
| `inline void pcl::filters::Pyramid::setInputCloud (const PointCloudConstPtr &cloud)` | [`filters/include/pcl/filters/pyramid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/pyramid.h#L79) | — | 仅更新 `input_`，无逐项遍历。 |
| `inline PointCloudConstPtr const pcl::filters::Pyramid::getInputCloud ()` | [`filters/include/pcl/filters/pyramid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/pyramid.h#L83) | — | 仅返回 `input_` 的当前值。 |
| `inline void pcl::filters::Pyramid::setNumberOfLevels (int levels)` | [`filters/include/pcl/filters/pyramid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/pyramid.h#L89) | — | 仅更新 `levels_`，无逐项遍历。 |
| `inline int pcl::filters::Pyramid::getNumberOfLevels () const` | [`filters/include/pcl/filters/pyramid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/pyramid.h#L93) | — | 仅返回 `levels_` 的当前值。 |
| `inline void pcl::filters::Pyramid::setNumberOfThreads (unsigned int nr_threads = 0)` | [`filters/include/pcl/filters/pyramid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/pyramid.h#L99) | — | 仅更新 `threads_`，无逐项遍历。 |
| `inline void pcl::filters::Pyramid::setLargeSmoothingKernel (bool large)` | [`filters/include/pcl/filters/pyramid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/pyramid.h#L105) | — | 仅更新 `large_`，无逐项遍历。 |
| `inline void pcl::filters::Pyramid::setDistanceThreshold (float threshold)` | [`filters/include/pcl/filters/pyramid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/pyramid.h#L113) | — | 仅更新 `threshold_`，无逐项遍历。 |
| `inline float pcl::filters::Pyramid::getDistanceThreshold () const` | [`filters/include/pcl/filters/pyramid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/pyramid.h#L117) | — | 仅返回 `threshold_` 的当前值。 |
| `inline const std::string& pcl::filters::Pyramid::getClassName () const` | [`filters/include/pcl/filters/pyramid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/pyramid.h#L127) | — | 仅返回 `name_` 的当前值。 |
| `inline void pcl::filters::Pyramid::nullify (PointT& p) const` | [`filters/include/pcl/filters/pyramid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/pyramid.h#L139) | — | 仅更新 `p.x`，无逐项遍历。 |

## filters/include/pcl/filters/radius_outlier_removal.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::RadiusOutlierRemoval::RadiusOutlierRemoval (bool extract_removed_indices = false)` | [`filters/include/pcl/filters/radius_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/radius_outlier_removal.h#L90) | — | 仅更新 `filter_name_`，无逐项遍历。 |
| `inline void pcl::RadiusOutlierRemoval::setRadiusSearch (double radius)` | [`filters/include/pcl/filters/radius_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/radius_outlier_removal.h#L102) | — | 仅更新 `search_radius_`，无逐项遍历。 |
| `inline double pcl::RadiusOutlierRemoval::getRadiusSearch () const` | [`filters/include/pcl/filters/radius_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/radius_outlier_removal.h#L113) | — | 仅返回 `search_radius_` 的当前值。 |
| `inline void pcl::RadiusOutlierRemoval::setMinNeighborsInRadius (int min_pts)` | [`filters/include/pcl/filters/radius_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/radius_outlier_removal.h#L124) | — | 仅更新 `min_pts_radius_`，无逐项遍历。 |
| `inline int pcl::RadiusOutlierRemoval::getMinNeighborsInRadius () const` | [`filters/include/pcl/filters/radius_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/radius_outlier_removal.h#L135) | — | 仅返回 `min_pts_radius_` 的当前值。 |
| `inline void pcl::RadiusOutlierRemoval::setSearchMethod (const SearcherPtr &searcher)` | [`filters/include/pcl/filters/radius_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/radius_outlier_removal.h#L145) | — | 仅更新 `searcher_`，无逐项遍历。 |
| `void pcl::RadiusOutlierRemoval::setNumberOfThreads(unsigned int nr_threads = 0)` | [`filters/include/pcl/filters/radius_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/radius_outlier_removal.h#L152) | — | 本层调用 `omp_get_num_procs`，没有独立的批量读写。 |
| `pcl::RadiusOutlierRemoval<pcl::PCLPointCloud2>::RadiusOutlierRemoval (bool extract_removed_indices = false)` | [`filters/include/pcl/filters/radius_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/radius_outlier_removal.h#L231) | — | 仅更新 `filter_name_`，无逐项遍历。 |
| `inline void pcl::RadiusOutlierRemoval<pcl::PCLPointCloud2>::setRadiusSearch (double radius)` | [`filters/include/pcl/filters/radius_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/radius_outlier_removal.h#L240) | — | 仅更新 `search_radius_`，无逐项遍历。 |
| `inline double pcl::RadiusOutlierRemoval<pcl::PCLPointCloud2>::getRadiusSearch () const` | [`filters/include/pcl/filters/radius_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/radius_outlier_removal.h#L247) | — | 仅返回 `search_radius_` 的当前值。 |
| `inline void pcl::RadiusOutlierRemoval<pcl::PCLPointCloud2>::setMinNeighborsInRadius (int min_pts)` | [`filters/include/pcl/filters/radius_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/radius_outlier_removal.h#L257) | — | 仅更新 `min_pts_radius_`，无逐项遍历。 |
| `inline double pcl::RadiusOutlierRemoval<pcl::PCLPointCloud2>::getMinNeighborsInRadius () const` | [`filters/include/pcl/filters/radius_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/radius_outlier_removal.h#L266) | — | 仅返回 `min_pts_radius_` 的当前值。 |

## filters/include/pcl/filters/random_sample.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::RandomSample::RandomSample (bool extract_removed_indices = false)` | [`filters/include/pcl/filters/random_sample.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/random_sample.h#L77) | — | 仅更新 `filter_name_`，无逐项遍历。 |
| `inline void pcl::RandomSample::setSample (unsigned int sample)` | [`filters/include/pcl/filters/random_sample.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/random_sample.h#L88) | — | 仅更新 `sample_`，无逐项遍历。 |
| `inline unsigned int pcl::RandomSample::getSample () const` | [`filters/include/pcl/filters/random_sample.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/random_sample.h#L96) | — | 仅返回 `sample_` 的当前值。 |
| `inline void pcl::RandomSample::setSeed (unsigned int seed)` | [`filters/include/pcl/filters/random_sample.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/random_sample.h#L105) | — | 仅更新 `seed_`，无逐项遍历。 |
| `inline unsigned int pcl::RandomSample::getSeed () const` | [`filters/include/pcl/filters/random_sample.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/random_sample.h#L113) | — | 仅返回 `seed_` 的当前值。 |
| `inline float pcl::RandomSample::unifRand ()` | [`filters/include/pcl/filters/random_sample.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/random_sample.h#L135) | — | 本层调用 `rand`，没有独立的批量读写。 |
| `pcl::RandomSample<pcl::PCLPointCloud2>::RandomSample ()` | [`filters/include/pcl/filters/random_sample.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/random_sample.h#L163) | — | 仅更新 `filter_name_`，无逐项遍历。 |
| `inline void pcl::RandomSample<pcl::PCLPointCloud2>::setSample (unsigned int sample)` | [`filters/include/pcl/filters/random_sample.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/random_sample.h#L173) | — | 仅更新 `sample_`，无逐项遍历。 |
| `inline unsigned int pcl::RandomSample<pcl::PCLPointCloud2>::getSample () const` | [`filters/include/pcl/filters/random_sample.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/random_sample.h#L181) | — | 仅返回 `sample_` 的当前值。 |
| `inline void pcl::RandomSample<pcl::PCLPointCloud2>::setSeed (unsigned int seed)` | [`filters/include/pcl/filters/random_sample.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/random_sample.h#L190) | — | 仅更新 `seed_`，无逐项遍历。 |
| `inline unsigned int pcl::RandomSample<pcl::PCLPointCloud2>::getSeed () const` | [`filters/include/pcl/filters/random_sample.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/random_sample.h#L198) | — | 仅返回 `seed_` 的当前值。 |
| `inline float pcl::RandomSample<pcl::PCLPointCloud2>::unifRand ()` | [`filters/include/pcl/filters/random_sample.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/random_sample.h#L226) | — | 本层调用 `rand`，没有独立的批量读写。 |

## filters/include/pcl/filters/sampling_surface_normal.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::SamplingSurfaceNormal::SamplingSurfaceNormal ()` | [`filters/include/pcl/filters/sampling_surface_normal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/sampling_surface_normal.h#L72) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `inline void pcl::SamplingSurfaceNormal::setSample (unsigned int sample)` | [`filters/include/pcl/filters/sampling_surface_normal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/sampling_surface_normal.h#L81) | — | 仅更新 `sample_`，无逐项遍历。 |
| `inline unsigned int pcl::SamplingSurfaceNormal::getSample () const` | [`filters/include/pcl/filters/sampling_surface_normal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/sampling_surface_normal.h#L88) | — | 仅返回 `sample_` 的当前值。 |
| `inline void pcl::SamplingSurfaceNormal::setSeed (unsigned int seed)` | [`filters/include/pcl/filters/sampling_surface_normal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/sampling_surface_normal.h#L97) | — | 本层调用 `srand`，没有独立的批量读写。 |
| `inline unsigned int pcl::SamplingSurfaceNormal::getSeed () const` | [`filters/include/pcl/filters/sampling_surface_normal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/sampling_surface_normal.h#L105) | — | 仅返回 `seed_` 的当前值。 |
| `inline void pcl::SamplingSurfaceNormal::setRatio (float ratio)` | [`filters/include/pcl/filters/sampling_surface_normal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/sampling_surface_normal.h#L114) | — | 仅更新 `ratio_`，无逐项遍历。 |
| `inline float pcl::SamplingSurfaceNormal::getRatio () const` | [`filters/include/pcl/filters/sampling_surface_normal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/sampling_surface_normal.h#L121) | — | 仅返回 `ratio_` 的当前值。 |
| `pcl::SamplingSurfaceNormal::CompareDim::CompareDim (const int dim, const pcl::PointCloud <PointT>& cloud)` | [`filters/include/pcl/filters/sampling_surface_normal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/sampling_surface_normal.h#L154) | — | 函数体为空，仅保留接口或初始化列表。 |
| `bool pcl::SamplingSurfaceNormal::CompareDim::operator () (const int& p0, const int& p1)` | [`filters/include/pcl/filters/sampling_surface_normal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/sampling_surface_normal.h#L159) | — | 一次处理一组操作数，批次及访问次序由外层决定。 |

## filters/include/pcl/filters/shadowpoints.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::ShadowPoints::ShadowPoints (bool extract_removed_indices = false)` | [`filters/include/pcl/filters/shadowpoints.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/shadowpoints.h#L73) | — | 仅更新 `filter_name_`，无逐项遍历。 |
| `inline void pcl::ShadowPoints::setNormals (const NormalsPtr &normals)` | [`filters/include/pcl/filters/shadowpoints.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/shadowpoints.h#L83) | — | 仅更新 `input_normals_`，无逐项遍历。 |
| `inline NormalsPtr pcl::ShadowPoints::getNormals () const` | [`filters/include/pcl/filters/shadowpoints.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/shadowpoints.h#L87) | — | 仅返回 `input_normals_` 的当前值。 |
| `inline void pcl::ShadowPoints::setThreshold (float threshold)` | [`filters/include/pcl/filters/shadowpoints.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/shadowpoints.h#L93) | — | 仅更新 `threshold_`，无逐项遍历。 |
| `inline float pcl::ShadowPoints::getThreshold () const` | [`filters/include/pcl/filters/shadowpoints.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/shadowpoints.h#L97) | — | 仅返回 `threshold_` 的当前值。 |

## filters/include/pcl/filters/statistical_outlier_removal.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::StatisticalOutlierRemoval::StatisticalOutlierRemoval (bool extract_removed_indices = false)` | [`filters/include/pcl/filters/statistical_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/statistical_outlier_removal.h#L99) | — | 仅更新 `filter_name_`，无逐项遍历。 |
| `inline void pcl::StatisticalOutlierRemoval::setMeanK (int nr_k)` | [`filters/include/pcl/filters/statistical_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/statistical_outlier_removal.h#L109) | — | 仅更新 `mean_k_`，无逐项遍历。 |
| `inline int pcl::StatisticalOutlierRemoval::getMeanK ()` | [`filters/include/pcl/filters/statistical_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/statistical_outlier_removal.h#L118) | — | 仅返回 `mean_k_` 的当前值。 |
| `inline void pcl::StatisticalOutlierRemoval::setStddevMulThresh (double stddev_mult)` | [`filters/include/pcl/filters/statistical_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/statistical_outlier_removal.h#L129) | — | 仅更新 `std_mul_`，无逐项遍历。 |
| `inline double pcl::StatisticalOutlierRemoval::getStddevMulThresh () const` | [`filters/include/pcl/filters/statistical_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/statistical_outlier_removal.h#L139) | — | 仅返回 `std_mul_` 的当前值。 |
| `inline void pcl::StatisticalOutlierRemoval::setSearchMethod (const SearcherPtr &searcher)` | [`filters/include/pcl/filters/statistical_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/statistical_outlier_removal.h#L149) | — | 仅更新 `searcher_`，无逐项遍历。 |
| `pcl::StatisticalOutlierRemoval<pcl::PCLPointCloud2>::StatisticalOutlierRemoval (bool extract_removed_indices = false)` | [`filters/include/pcl/filters/statistical_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/statistical_outlier_removal.h#L216) | — | 仅更新 `filter_name_`，无逐项遍历。 |
| `inline void pcl::StatisticalOutlierRemoval<pcl::PCLPointCloud2>::setMeanK (int nr_k)` | [`filters/include/pcl/filters/statistical_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/statistical_outlier_removal.h#L225) | — | 仅更新 `mean_k_`，无逐项遍历。 |
| `inline int pcl::StatisticalOutlierRemoval<pcl::PCLPointCloud2>::getMeanK () const` | [`filters/include/pcl/filters/statistical_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/statistical_outlier_removal.h#L232) | — | 仅返回 `mean_k_` 的当前值。 |
| `inline void pcl::StatisticalOutlierRemoval<pcl::PCLPointCloud2>::setStddevMulThresh (double std_mul)` | [`filters/include/pcl/filters/statistical_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/statistical_outlier_removal.h#L244) | — | 仅更新 `std_mul_`，无逐项遍历。 |
| `inline double pcl::StatisticalOutlierRemoval<pcl::PCLPointCloud2>::getStddevMulThresh () const` | [`filters/include/pcl/filters/statistical_outlier_removal.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/statistical_outlier_removal.h#L251) | — | 仅返回 `std_mul_` 的当前值。 |

## filters/include/pcl/filters/uniform_sampling.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::UniformSampling::UniformSampling (bool extract_removed_indices = false)` | [`filters/include/pcl/filters/uniform_sampling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/uniform_sampling.h#L80) | — | 仅更新 `filter_name_`，无逐项遍历。 |
| `pcl::UniformSampling::~UniformSampling () override` | [`filters/include/pcl/filters/uniform_sampling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/uniform_sampling.h#L94) | — | 释放对象资源，未承担逐元素数值变换。 |
| `virtual inline void pcl::UniformSampling::setRadiusSearch (double radius)` | [`filters/include/pcl/filters/uniform_sampling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/uniform_sampling.h#L102) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `inline void pcl::UniformSampling::setMinimumPointsNumberPerVoxel (unsigned int min_points_per_voxel)` | [`filters/include/pcl/filters/uniform_sampling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/uniform_sampling.h#L117) | — | 仅更新 `min_points_per_voxel_`，无逐项遍历。 |
| `inline unsigned int pcl::UniformSampling::getMinimumPointsNumberPerVoxel () const` | [`filters/include/pcl/filters/uniform_sampling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/uniform_sampling.h#L122) | — | 仅返回 `min_points_per_voxel_` 的当前值。 |
| `pcl::UniformSampling::Leaf::Leaf () = default` | [`filters/include/pcl/filters/uniform_sampling.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/uniform_sampling.h#L130) | — | 显式默认定义，未提供自有计算体。 |

## filters/include/pcl/filters/voxel_grid.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline Eigen::MatrixXi pcl::getHalfNeighborCellIndices ()` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L51) | — | 循环只覆盖固定少量元素，例如 `i < 2`，缺少可直接展开的长批次。 |
| `inline Eigen::MatrixXi pcl::getAllNeighborCellIndices ()` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L88) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `pcl::VoxelGrid::VoxelGrid ()` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L241) | — | 仅更新 `filter_name_`，无逐项遍历。 |
| `pcl::VoxelGrid::~VoxelGrid () override = default` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L253) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::VoxelGrid::setLeafSize (const Eigen::Vector4f &leaf_size)` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L258) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `inline void pcl::VoxelGrid::setLeafSize (float lx, float ly, float lz)` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L274) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `inline Eigen::Vector3f pcl::VoxelGrid::getLeafSize () const` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L286) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::VoxelGrid::setDownsampleAllData (bool downsample)` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L292) | — | 仅更新 `downsample_all_data_`，无逐项遍历。 |
| `inline bool pcl::VoxelGrid::getDownsampleAllData () const` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L298) | — | 仅返回 `downsample_all_data_` 的当前值。 |
| `inline void pcl::VoxelGrid::setMinimumPointsNumberPerVoxel (unsigned int min_points_per_voxel)` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L304) | — | 仅更新 `min_points_per_voxel_`，无逐项遍历。 |
| `inline unsigned int pcl::VoxelGrid::getMinimumPointsNumberPerVoxel () const` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L309) | — | 仅返回 `min_points_per_voxel_` 的当前值。 |
| `inline void pcl::VoxelGrid::setSaveLeafLayout (bool save_leaf_layout)` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L315) | — | 仅更新 `save_leaf_layout_`，无逐项遍历。 |
| `inline bool pcl::VoxelGrid::getSaveLeafLayout () const` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L319) | — | 仅返回 `save_leaf_layout_` 的当前值。 |
| `inline Eigen::Vector3i pcl::VoxelGrid::getMinBoxCoordinates () const` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L325) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline Eigen::Vector3i pcl::VoxelGrid::getMaxBoxCoordinates () const` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L331) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline Eigen::Vector3i pcl::VoxelGrid::getNrDivisions () const` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L337) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline Eigen::Vector3i pcl::VoxelGrid::getDivisionMultiplier () const` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L343) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline int pcl::VoxelGrid::getCentroidIndex (const PointT &p) const` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L354) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `inline std::vector<int> pcl::VoxelGrid::getNeighborCentroidIndices (const PointT &reference_point, const Eigen::MatrixXi &relative_coordinates) const` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L368) | — | 逐项维护邻接或分组状态，下一次访问随已有结果变化。 |
| `inline std::vector<int> pcl::VoxelGrid::getLeafLayout () const` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L392) | — | 仅返回 `leaf_layout_` 的当前值。 |
| `inline Eigen::Vector3i pcl::VoxelGrid::getGridCoordinates (float x, float y, float z) const` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L400) | — | 本层调用 `floor`，没有独立的批量读写。 |
| `inline int pcl::VoxelGrid::getCentroidIndexAt (const Eigen::Vector3i &ijk) const` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L414) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `inline void pcl::VoxelGrid::setFilterFieldName (const std::string &field_name)` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L435) | — | 仅更新 `filter_field_name_`，无逐项遍历。 |
| `inline std::string const pcl::VoxelGrid::getFilterFieldName () const` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L442) | — | 仅返回 `filter_field_name_` 的当前值。 |
| `inline void pcl::VoxelGrid::setFilterLimits (const double &limit_min, const double &limit_max)` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L452) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::VoxelGrid::getFilterLimits (double &limit_min, double &limit_max) const` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L464) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::VoxelGrid::setFilterLimitsNegative (const bool limit_negative)` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L475) | — | 仅更新 `filter_limit_negative_`，无逐项遍历。 |
| `inline bool pcl::VoxelGrid::getFilterLimitsNegative () const` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L484) | — | 仅返回 `filter_limit_negative_` 的当前值。 |
| `pcl::VoxelGrid<pcl::PCLPointCloud2>::VoxelGrid ()` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L557) | — | 仅更新 `filter_name_`，无逐项遍历。 |
| `pcl::VoxelGrid<pcl::PCLPointCloud2>::~VoxelGrid () override = default` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L570) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::VoxelGrid<pcl::PCLPointCloud2>::setLeafSize (const Eigen::Vector4f &leaf_size)` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L575) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `inline void pcl::VoxelGrid<pcl::PCLPointCloud2>::setLeafSize (float lx, float ly, float lz)` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L591) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `inline Eigen::Vector3f pcl::VoxelGrid<pcl::PCLPointCloud2>::getLeafSize () const` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L603) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::VoxelGrid<pcl::PCLPointCloud2>::setDownsampleAllData (bool downsample)` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L609) | — | 仅更新 `downsample_all_data_`，无逐项遍历。 |
| `inline bool pcl::VoxelGrid<pcl::PCLPointCloud2>::getDownsampleAllData () const` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L615) | — | 仅返回 `downsample_all_data_` 的当前值。 |
| `inline void pcl::VoxelGrid<pcl::PCLPointCloud2>::setMinimumPointsNumberPerVoxel (unsigned int min_points_per_voxel)` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L621) | — | 仅更新 `min_points_per_voxel_`，无逐项遍历。 |
| `inline unsigned int pcl::VoxelGrid<pcl::PCLPointCloud2>::getMinimumPointsNumberPerVoxel () const` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L626) | — | 仅返回 `min_points_per_voxel_` 的当前值。 |
| `inline void pcl::VoxelGrid<pcl::PCLPointCloud2>::setSaveLeafLayout (bool save_leaf_layout)` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L632) | — | 仅更新 `save_leaf_layout_`，无逐项遍历。 |
| `inline bool pcl::VoxelGrid<pcl::PCLPointCloud2>::getSaveLeafLayout () const` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L636) | — | 仅返回 `save_leaf_layout_` 的当前值。 |
| `inline Eigen::Vector3i pcl::VoxelGrid<pcl::PCLPointCloud2>::getMinBoxCoordinates () const` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L642) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline Eigen::Vector3i pcl::VoxelGrid<pcl::PCLPointCloud2>::getMaxBoxCoordinates () const` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L648) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline Eigen::Vector3i pcl::VoxelGrid<pcl::PCLPointCloud2>::getNrDivisions () const` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L654) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline Eigen::Vector3i pcl::VoxelGrid<pcl::PCLPointCloud2>::getDivisionMultiplier () const` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L660) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline int pcl::VoxelGrid<pcl::PCLPointCloud2>::getCentroidIndex (float x, float y, float z) const` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L670) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `inline std::vector<int> pcl::VoxelGrid<pcl::PCLPointCloud2>::getNeighborCentroidIndices (float x, float y, float z, const Eigen::MatrixXi &relative_coordinates) const` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L688) | — | 逐项维护邻接或分组状态，下一次访问随已有结果变化。 |
| `inline std::vector<int> pcl::VoxelGrid<pcl::PCLPointCloud2>::getNeighborCentroidIndices (float x, float y, float z, const std::vector<Eigen::Vector3i, Eigen::aligned_allocator<Eigen::Vector3i> > &relative_coordinates) const` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L717) | — | 逐项维护邻接或分组状态，下一次访问随已有结果变化。 |
| `inline std::vector<int> pcl::VoxelGrid<pcl::PCLPointCloud2>::getLeafLayout () const` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L731) | — | 仅返回 `leaf_layout_` 的当前值。 |
| `inline Eigen::Vector3i pcl::VoxelGrid<pcl::PCLPointCloud2>::getGridCoordinates (float x, float y, float z) const` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L739) | — | 本层调用 `floor`，没有独立的批量读写。 |
| `inline int pcl::VoxelGrid<pcl::PCLPointCloud2>::getCentroidIndexAt (const Eigen::Vector3i &ijk) const` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L753) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `inline void pcl::VoxelGrid<pcl::PCLPointCloud2>::setFilterFieldName (const std::string &field_name)` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L774) | — | 仅更新 `filter_field_name_`，无逐项遍历。 |
| `inline std::string const pcl::VoxelGrid<pcl::PCLPointCloud2>::getFilterFieldName () const` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L781) | — | 仅返回 `filter_field_name_` 的当前值。 |
| `inline void pcl::VoxelGrid<pcl::PCLPointCloud2>::setFilterLimits (const double &limit_min, const double &limit_max)` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L791) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::VoxelGrid<pcl::PCLPointCloud2>::getFilterLimits (double &limit_min, double &limit_max) const` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L803) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::VoxelGrid<pcl::PCLPointCloud2>::setFilterLimitsNegative (const bool limit_negative)` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L814) | — | 仅更新 `filter_limit_negative_`，无逐项遍历。 |
| `inline bool pcl::VoxelGrid<pcl::PCLPointCloud2>::getFilterLimitsNegative () const` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L823) | — | 仅返回 `filter_limit_negative_` 的当前值。 |
| `pcl::internal::cloud_point_index_idx::cloud_point_index_idx() = default` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L885) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::internal::cloud_point_index_idx::cloud_point_index_idx (unsigned int idx_, unsigned int cloud_point_index_)` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L886) | — | 函数体为空，仅保留接口或初始化列表。 |
| `bool pcl::internal::cloud_point_index_idx::operator < (const cloud_point_index_idx &p) const` | [`filters/include/pcl/filters/voxel_grid.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid.h#L887) | — | 一次处理一组操作数，批次及访问次序由外层决定。 |

## filters/include/pcl/filters/voxel_grid_covariance.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::VoxelGridCovariance::Leaf::Leaf ()` | [`filters/include/pcl/filters/voxel_grid_covariance.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid_covariance.h#L97) | — | 函数体为空，仅保留接口或初始化列表。 |
| `Eigen::Matrix3d pcl::VoxelGridCovariance::Leaf::getCov () const` | [`filters/include/pcl/filters/voxel_grid_covariance.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid_covariance.h#L109) | — | 仅返回 `cov_` 的当前值。 |
| `Eigen::Matrix3d pcl::VoxelGridCovariance::Leaf::getInverseCov () const` | [`filters/include/pcl/filters/voxel_grid_covariance.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid_covariance.h#L118) | — | 仅返回 `icov_` 的当前值。 |
| `Eigen::Vector3d pcl::VoxelGridCovariance::Leaf::getMean () const` | [`filters/include/pcl/filters/voxel_grid_covariance.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid_covariance.h#L127) | — | 仅返回 `mean_` 的当前值。 |
| `Eigen::Matrix3d pcl::VoxelGridCovariance::Leaf::getEvecs () const` | [`filters/include/pcl/filters/voxel_grid_covariance.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid_covariance.h#L137) | — | 仅返回 `evecs_` 的当前值。 |
| `Eigen::Vector3d pcl::VoxelGridCovariance::Leaf::getEvals () const` | [`filters/include/pcl/filters/voxel_grid_covariance.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid_covariance.h#L147) | — | 仅返回 `evals_` 的当前值。 |
| `int pcl::VoxelGridCovariance::Leaf::getPointCount () const` | [`filters/include/pcl/filters/voxel_grid_covariance.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid_covariance.h#L156) | — | 仅返回 `nr_points` 的当前值。 |
| `pcl::VoxelGridCovariance::VoxelGridCovariance ()` | [`filters/include/pcl/filters/voxel_grid_covariance.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid_covariance.h#L198) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `inline void pcl::VoxelGridCovariance::setMinPointPerVoxel (int min_points_per_voxel)` | [`filters/include/pcl/filters/voxel_grid_covariance.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid_covariance.h#L213) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline int pcl::VoxelGridCovariance::getMinPointPerVoxel ()` | [`filters/include/pcl/filters/voxel_grid_covariance.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid_covariance.h#L230) | — | 仅返回 `min_points_per_voxel_` 的当前值。 |
| `inline void pcl::VoxelGridCovariance::setCovEigValueInflationRatio (double min_covar_eigvalue_mult)` | [`filters/include/pcl/filters/voxel_grid_covariance.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid_covariance.h#L239) | — | 仅更新 `min_covar_eigvalue_mult_`，无逐项遍历。 |
| `inline double pcl::VoxelGridCovariance::getCovEigValueInflationRatio ()` | [`filters/include/pcl/filters/voxel_grid_covariance.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid_covariance.h#L248) | — | 仅返回 `min_covar_eigvalue_mult_` 的当前值。 |
| `inline void pcl::VoxelGridCovariance::filter (PointCloud &output, bool searchable = false)` | [`filters/include/pcl/filters/voxel_grid_covariance.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid_covariance.h#L258) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `inline void pcl::VoxelGridCovariance::filter (bool searchable = false)` | [`filters/include/pcl/filters/voxel_grid_covariance.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid_covariance.h#L281) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `inline LeafConstPtr pcl::VoxelGridCovariance::getLeaf (int index)` | [`filters/include/pcl/filters/voxel_grid_covariance.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid_covariance.h#L304) | — | 本层调用 `find`，没有独立的批量读写。 |
| `inline LeafConstPtr pcl::VoxelGridCovariance::getLeaf (PointT &p)` | [`filters/include/pcl/filters/voxel_grid_covariance.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid_covariance.h#L320) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline LeafConstPtr pcl::VoxelGridCovariance::getLeaf (Eigen::Vector3f &p)` | [`filters/include/pcl/filters/voxel_grid_covariance.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid_covariance.h#L346) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline const std::map<std::size_t, Leaf>& pcl::VoxelGridCovariance::getLeaves ()` | [`filters/include/pcl/filters/voxel_grid_covariance.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid_covariance.h#L418) | — | 仅返回 `leaves_` 的当前值。 |
| `inline PointCloudPtr pcl::VoxelGridCovariance::getCentroids ()` | [`filters/include/pcl/filters/voxel_grid_covariance.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid_covariance.h#L428) | — | 仅返回 `voxel_centroids_` 的当前值。 |
| `int pcl::VoxelGridCovariance::nearestKSearch (const PointT &point, int k, std::vector<LeafConstPtr> &k_leaves, std::vector<float> &k_sqr_distances) const` | [`filters/include/pcl/filters/voxel_grid_covariance.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid_covariance.h#L450) | — | 循环围绕 `nearestKSearch` 的逐项结果组织，未识别出可单独合批的后处理。 |
| `inline int pcl::VoxelGridCovariance::nearestKSearch (const PointCloud &cloud, int index, int k, std::vector<LeafConstPtr> &k_leaves, std::vector<float> &k_sqr_distances) const` | [`filters/include/pcl/filters/voxel_grid_covariance.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid_covariance.h#L490) | — | 本层调用 `size`，没有独立的批量读写。 |
| `int pcl::VoxelGridCovariance::radiusSearch (const PointT &point, double radius, std::vector<LeafConstPtr> &k_leaves, std::vector<float> &k_sqr_distances, unsigned int max_nn = 0) const` | [`filters/include/pcl/filters/voxel_grid_covariance.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid_covariance.h#L509) | — | 循环围绕 `radiusSearch` 的逐项结果组织，未识别出可单独合批的后处理。 |
| `inline int pcl::VoxelGridCovariance::radiusSearch (const PointCloud &cloud, int index, double radius, std::vector<LeafConstPtr> &k_leaves, std::vector<float> &k_sqr_distances, unsigned int max_nn = 0) const` | [`filters/include/pcl/filters/voxel_grid_covariance.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid_covariance.h#L550) | — | 本层调用 `size`，没有独立的批量读写。 |

## filters/include/pcl/filters/voxel_grid_label.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::VoxelGridLabel::VoxelGridLabel () = default` | [`filters/include/pcl/filters/voxel_grid_label.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid_label.h#L61) | — | 显式默认定义，未提供自有计算体。 |

## filters/include/pcl/filters/voxel_grid_occlusion_estimation.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::VoxelGridOcclusionEstimation::VoxelGridOcclusionEstimation ()` | [`filters/include/pcl/filters/voxel_grid_occlusion_estimation.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid_occlusion_estimation.h#L81) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::VoxelGridOcclusionEstimation::~VoxelGridOcclusionEstimation () override = default` | [`filters/include/pcl/filters/voxel_grid_occlusion_estimation.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid_occlusion_estimation.h#L88) | — | 显式默认定义，未提供自有计算体。 |
| `inline PointCloud pcl::VoxelGridOcclusionEstimation::getFilteredPointCloud ()` | [`filters/include/pcl/filters/voxel_grid_occlusion_estimation.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid_occlusion_estimation.h#L134) | — | 仅返回 `filtered_cloud_` 的当前值。 |
| `inline Eigen::Vector3f pcl::VoxelGridOcclusionEstimation::getMinBoundCoordinates ()` | [`filters/include/pcl/filters/voxel_grid_occlusion_estimation.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid_occlusion_estimation.h#L141) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline Eigen::Vector3f pcl::VoxelGridOcclusionEstimation::getMaxBoundCoordinates ()` | [`filters/include/pcl/filters/voxel_grid_occlusion_estimation.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid_occlusion_estimation.h#L147) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline Eigen::Vector4f pcl::VoxelGridOcclusionEstimation::getCentroidCoordinate (const Eigen::Vector3i& ijk)` | [`filters/include/pcl/filters/voxel_grid_occlusion_estimation.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid_occlusion_estimation.h#L155) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `inline float pcl::VoxelGridOcclusionEstimation::round (float d)` | [`filters/include/pcl/filters/voxel_grid_occlusion_estimation.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid_occlusion_estimation.h#L223) | — | 本层调用 `floor`，没有独立的批量读写。 |
| `inline Eigen::Vector3i pcl::VoxelGridOcclusionEstimation::getGridCoordinatesRound (float x, float y, float z)` | [`filters/include/pcl/filters/voxel_grid_occlusion_estimation.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/voxel_grid_occlusion_estimation.h#L234) | — | 本层调用 `round`，没有独立的批量读写。 |

## filters/src/crop_box.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `void pcl::CropBox<pcl::PCLPointCloud2>::applyFilter (PCLPointCloud2 &output)` | [`filters/src/crop_box.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/crop_box.cpp#L43) | — | 循环围绕 `applyFilter` 的逐项结果组织，未识别出可单独合批的后处理。 |

## filters/src/filter.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `void pcl::Filter<pcl::PCLPointCloud2>::filter (PCLPointCloud2 &output)` | [`filters/src/filter.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/filter.cpp#L49) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## filters/src/filter_indices.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `void pcl::FilterIndices<pcl::PCLPointCloud2>::filter (Indices &indices)` | [`filters/src/filter_indices.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/filter_indices.cpp#L47) | — | 本层调用 `initCompute`，没有独立的批量读写。 |

## filters/src/project_inliers.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `void pcl::ProjectInliers<pcl::PCLPointCloud2>::applyFilter (PCLPointCloud2 &output)` | [`filters/src/project_inliers.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/project_inliers.cpp#L44) | — | 已有库级复制或填充，剩余部分主要安排区间和容器。 |
| `bool pcl::ProjectInliers<pcl::PCLPointCloud2>::initSACModel (int model_type)` | [`filters/src/project_inliers.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/project_inliers.cpp#L158) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## filters/src/pyramid.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <> inline void pcl::filters::Pyramid<pcl::RGB>::nullify(pcl::RGB& p) const` | [`filters/src/pyramid.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/pyramid.cpp#L298) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## filters/src/random_sample.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `void pcl::RandomSample<pcl::PCLPointCloud2>::applyFilter (PCLPointCloud2 &output)` | [`filters/src/random_sample.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/random_sample.cpp#L44) | — | 循环围绕 `applyFilter` 的逐项结果组织，未识别出可单独合批的后处理。 |
