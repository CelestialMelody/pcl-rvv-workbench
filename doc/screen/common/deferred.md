# 暂缓优化

本组共 19 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 暂缓原因 |
| --- | --- | --- | --- |
| [`compute3DCentroid(ConstCloudIterator)`](analysis/statistics.md#compute3dcentroidconstclouditerator) | [`common/include/pcl/common/impl/centroid.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L56) | 分块累积迭代器提供的 XYZ | 引用传入的迭代器有可观察的当前位置，能否廉价取得连续块待查。 |
| [`demeanPointCloud(ConstCloudIterator, PointCloud)`](analysis/coordinates.md#demeanpointcloudconstclouditerator-pointcloud) | [`common/include/pcl/common/impl/centroid.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L932) | 分段读取迭代器并减去质心 | 未知长度要先遍历再复位，逐项虚调用可能抵消算术节省。 |
| [`demeanPointCloud(ConstCloudIterator, Matrix)`](analysis/coordinates.md#demeanpointcloudconstclouditerator-matrix) | [`common/include/pcl/common/impl/centroid.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L1022) | 分段读取迭代器并减去质心 | 未知长度要先遍历再复位，逐项虚调用可能抵消算术节省。 |
| [`GaussianKernel::convolveRows(PointT, field_accessor)`](analysis/convolution.md#gaussiankernelconvolverowspointt-field_accessor) | [`common/include/pcl/common/impl/gaussian.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/gaussian.hpp#L48) | 对固定只读访问器按列并行卷积 | std::function 可能有状态或依赖调用次序。 |
| [`GaussianKernel::convolveCols(PointT, field_accessor)`](analysis/convolution.md#gaussiankernelconvolvecolspointt-field_accessor) | [`common/include/pcl/common/impl/gaussian.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/gaussian.hpp#L81) | 对固定只读访问器按列并行卷积 | std::function 可能有状态或依赖调用次序。 |
| [`Div_Norm`](analysis/norms.md#div_norm) | [`common/include/pcl/common/impl/norms.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L182) | 掩码计算正比值并对数加权 | 逐维 log 可能主导时间且未发现目标向量映射。 |
| [`KL_Norm`](analysis/norms.md#kl_norm) | [`common/include/pcl/common/impl/norms.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L218) | 掩码计算正比值并对数加权 | 逐维 log 可能主导时间且未发现目标向量映射。 |
| [`PCA::update`](analysis/coordinates.md#pcaupdate) | [`common/include/pcl/common/impl/pca.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/pca.hpp#L95) | 对旧系数列批量左乘同一旋转并平移 | 关闭 basis_only 时调整了动态矩阵尺寸，旧列是否仍有可对照的有效输入尚待确认。 |
| [`DefaultFeatureRepresentation::NdCopyPointFunctor::Helper（数组）::copyPoint`](analysis/representation.md#defaultfeaturerepresentationndcopypointfunctorhelper数组copypoint) | [`common/include/pcl/point_representation.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_representation.h#L292) | 按维批检或搬运特征字段 | 实际实例可能是短维度或编译器已转成整块复制。 |
| [`RangeImage::get1dPointAverage`](analysis/range.md#rangeimageget1dpointaverage) | [`common/include/pcl/range_image/impl/range_image.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/range_image/impl/range_image.hpp#L808) | 按同一射线成批计算平均值所需分量 | 失效样本或中断会缩短实际扫描。 |
| [`RangeImage::getAverageEuclideanDistance`](analysis/range.md#rangeimagegetaverageeuclideandistance) | [`common/include/pcl/range_image/impl/range_image.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/range_image/impl/range_image.hpp#L863) | 按同一射线成批计算平均值所需分量 | 失效样本或中断会缩短实际扫描。 |
| [`RangeImage::getCurvature`](analysis/range.md#rangeimagegetcurvature) | [`common/include/pcl/range_image/impl/range_image.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/range_image/impl/range_image.hpp#L1107) | 批量判断窗口位置有效性并按原序送入累计器 | 仅窗口判界和有限性可直接分块，VectorAverage::add 逐点更新均值和协方差。 |
| [`GaussianKernel::compute(float sigma, Eigen::VectorXf &kernel, unsigned kernel_width) const`](analysis/convolution.md#gaussiankernelcomputefloat-sigma-eigenvectorxf-kernel-unsigned-kernel_width-const) | [`common/src/gaussian.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/gaussian.cpp#L41) | 批算高斯样本及归一化 | 生成长度和提前截断决定可利用批量。 |
| [`GaussianKernel::compute(derivative)`](analysis/convolution.md#gaussiankernelcomputederivative) | [`common/src/gaussian.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/gaussian.cpp#L76) | 批算高斯样本及归一化 | 生成长度和提前截断决定可利用批量。 |
| [`RangeImage::recalculate3DPointPositions`](analysis/range.md#rangeimagerecalculate3dpointpositions) | [`common/src/range_image.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L264) | 对相邻像素批算射线方向或角度输入 | 具体投影、局部邻域和逐点角度开销决定可合批比例。 |
| [`RangeImage::getIntegralImage`](analysis/range.md#rangeimagegetintegralimage) | [`common/src/range_image.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L291) | 成批构造距离与有效计数的行前缀 | 左侧积分值存在递推且浮点重排影响后续窗口差分。 |
| [`RangeImage::getSurfaceAngleChangeImages`](analysis/range.md#rangeimagegetsurfaceanglechangeimages) | [`common/src/range_image.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L715) | 对相邻像素批算射线方向或角度输入 | 具体投影、局部邻域和逐点角度开销决定可合批比例。 |
| [`RangeImage::getAcutenessValueImages`](analysis/range.md#rangeimagegetacutenessvalueimages) | [`common/src/range_image.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L733) | 对相邻像素批算射线方向或角度输入 | 具体投影、局部邻域和逐点角度开销决定可合批比例。 |
| [`RangeImage::getImpactAngleImageBasedOnLocalNormals`](analysis/range.md#rangeimagegetimpactangleimagebasedonlocalnormals) | [`common/src/range_image.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L753) | 对相邻像素批算射线方向或角度输入 | 具体投影、局部邻域和逐点角度开销决定可合批比例。 |

## 定义归属

### `compute3DCentroid(ConstCloudIterator)`

`common/include/pcl/common/centroid.h`

- 参数适配或转发入口　[`template <typename PointT> inline unsigned int pcl::compute3DCentroid (ConstCloudIterator<PointT> &cloud_iterator, Eigen::Vector4f &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L69)
- 参数适配或转发入口　[`template <typename PointT> inline unsigned int pcl::compute3DCentroid (ConstCloudIterator<PointT> &cloud_iterator, Eigen::Vector4d &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L76)

`common/include/pcl/common/impl/centroid.hpp`

- 代表函数　[`template <typename PointT, typename Scalar> inline unsigned int pcl::compute3DCentroid (ConstCloudIterator<PointT> &cloud_iterator, Eigen::Matrix<Scalar, 4, 1> &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L56)

### `demeanPointCloud(ConstCloudIterator, PointCloud)`

`common/include/pcl/common/centroid.h`

- 参数适配或转发入口　[`template <typename PointT> void pcl::demeanPointCloud (ConstCloudIterator<PointT> &cloud_iterator, const Eigen::Vector4f &centroid, pcl::PointCloud<PointT> &cloud_out, int npts = 0)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L660)
- 参数适配或转发入口　[`template <typename PointT> void pcl::demeanPointCloud (ConstCloudIterator<PointT> &cloud_iterator, const Eigen::Vector4d &centroid, pcl::PointCloud<PointT> &cloud_out, int npts = 0)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L669)
- 参数适配或转发入口　[`template <typename PointT> void pcl::demeanPointCloud (ConstCloudIterator<PointT> &cloud_iterator, const Eigen::Vector4f &centroid, pcl::PointCloud<PointT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L689)
- 参数适配或转发入口　[`template <typename PointT> void pcl::demeanPointCloud (ConstCloudIterator<PointT> &cloud_iterator, const Eigen::Vector4d &centroid, pcl::PointCloud<PointT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L697)

`common/include/pcl/common/impl/centroid.hpp`

- 代表函数　[`template <typename PointT, typename Scalar> void pcl::demeanPointCloud (ConstCloudIterator<PointT> &cloud_iterator, const Eigen::Matrix<Scalar, 4, 1> &centroid, pcl::PointCloud<PointT> &cloud_out, int npts)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L932)

### `demeanPointCloud(ConstCloudIterator, Matrix)`

`common/include/pcl/common/centroid.h`

- 参数适配或转发入口　[`template <typename PointT> void pcl::demeanPointCloud (ConstCloudIterator<PointT> &cloud_iterator, const Eigen::Vector4f &centroid, Eigen::MatrixXf &cloud_out, int npts = 0)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L782)
- 参数适配或转发入口　[`template <typename PointT> void pcl::demeanPointCloud (ConstCloudIterator<PointT> &cloud_iterator, const Eigen::Vector4d &centroid, Eigen::MatrixXd &cloud_out, int npts = 0)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/centroid.h#L791)

`common/include/pcl/common/impl/centroid.hpp`

- 代表函数　[`template <typename PointT, typename Scalar> void pcl::demeanPointCloud (ConstCloudIterator<PointT> &cloud_iterator, const Eigen::Matrix<Scalar, 4, 1> &centroid, Eigen::Matrix<Scalar, Eigen::Dynamic, Eigen::Dynamic> &cloud_out, int npts)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/centroid.hpp#L1022)

### `GaussianKernel::convolveRows(PointT, field_accessor)`

`common/include/pcl/common/impl/gaussian.hpp`

- 代表函数　[`template <typename PointT> void pcl::GaussianKernel::convolveRows(const pcl::PointCloud<PointT> &input, std::function <float (const PointT& p)> field_accessor, const Eigen::VectorXf& kernel, pcl::PointCloud<float> &output) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/gaussian.hpp#L48)

### `GaussianKernel::convolveCols(PointT, field_accessor)`

`common/include/pcl/common/impl/gaussian.hpp`

- 代表函数　[`template <typename PointT> void pcl::GaussianKernel::convolveCols(const pcl::PointCloud<PointT> &input, std::function <float (const PointT& p)> field_accessor, const Eigen::VectorXf& kernel, pcl::PointCloud<float> &output) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/gaussian.hpp#L81)

### `Div_Norm`

`common/include/pcl/common/impl/norms.hpp`

- 代表函数　[`template <typename FloatVectorT> inline float pcl::Div_Norm (FloatVectorT a, FloatVectorT b, int dim)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L182)

### `KL_Norm`

`common/include/pcl/common/impl/norms.hpp`

- 代表函数　[`template <typename FloatVectorT> inline float pcl::KL_Norm (FloatVectorT a, FloatVectorT b, int dim)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/norms.hpp#L218)

### `PCA::update`

`common/include/pcl/common/impl/pca.hpp`

- 代表函数　[`template<typename PointT> inline void pcl::PCA<PointT>::update (const PointT& input_point, FLAG flag)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/pca.hpp#L95)

### `DefaultFeatureRepresentation::NdCopyPointFunctor::Helper（数组）::copyPoint`

`common/include/pcl/point_representation.h`

- 代表函数　[`static void pcl::DefaultFeatureRepresentation::NdCopyPointFunctor::Helper<Key, FieldT[NrDims], NrDims>::copyPoint (const Pod &p1, float * p2, int &f_idx)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_representation.h#L292)

### `RangeImage::get1dPointAverage`

`common/include/pcl/range_image/impl/range_image.hpp`

- 代表函数　[`void pcl::RangeImage::get1dPointAverage (int x, int y, int delta_x, int delta_y, int no_of_points, PointWithRange& average_point) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/range_image/impl/range_image.hpp#L808)

### `RangeImage::getAverageEuclideanDistance`

`common/include/pcl/range_image/impl/range_image.hpp`

- 代表函数　[`float pcl::RangeImage::getAverageEuclideanDistance (int x, int y, int offset_x, int offset_y, int max_steps) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/range_image/impl/range_image.hpp#L863)

### `RangeImage::getCurvature`

`common/include/pcl/range_image/impl/range_image.hpp`

- 代表函数　[`float pcl::RangeImage::getCurvature (int x, int y, int radius, int step_size) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/range_image/impl/range_image.hpp#L1107)

### `GaussianKernel::compute(float sigma, Eigen::VectorXf &kernel, unsigned kernel_width) const`

`common/src/gaussian.cpp`

- 代表函数　[`void pcl::GaussianKernel::compute (float sigma, Eigen::VectorXf &kernel, unsigned kernel_width) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/gaussian.cpp#L41)

### `GaussianKernel::compute(derivative)`

`common/src/gaussian.cpp`

- 代表函数　[`void pcl::GaussianKernel::compute (float sigma, Eigen::VectorXf &kernel, Eigen::VectorXf &derivative, unsigned kernel_width) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/gaussian.cpp#L76)

### `RangeImage::recalculate3DPointPositions`

`common/src/range_image.cpp`

- 代表函数　[`void pcl::RangeImage::recalculate3DPointPositions ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L264)

### `RangeImage::getIntegralImage`

`common/src/range_image.cpp`

- 代表函数　[`void pcl::RangeImage::getIntegralImage (float*& integral_image, int*& valid_points_num_image) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L291)

### `RangeImage::getSurfaceAngleChangeImages`

`common/src/range_image.cpp`

- 代表函数　[`void pcl::RangeImage::getSurfaceAngleChangeImages (int radius, float*& angle_change_image_x, float*& angle_change_image_y) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L715)

### `RangeImage::getAcutenessValueImages`

`common/src/range_image.cpp`

- 代表函数　[`void pcl::RangeImage::getAcutenessValueImages (int pixel_distance, float*& acuteness_value_image_x, float*& acuteness_value_image_y) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L733)

### `RangeImage::getImpactAngleImageBasedOnLocalNormals`

`common/src/range_image.cpp`

- 代表函数　[`float* pcl::RangeImage::getImpactAngleImageBasedOnLocalNormals (int radius) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L753)
