# 暂缓优化

本组共 18 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 暂缓原因 |
| --- | --- | --- | --- |
| [`ShapeContext3DEstimation::initCompute`](analysis/volume.md#shapecontext3destimationinitcompute) | [`features/include/pcl/features/impl/3dsc.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/3dsc.hpp#L52) | 按半径批算相邻立方差与体积 | 半径边界完成后同一仰角下各径向区间独立，沿最内存储维写表，方位方向复用相同体积。 |
| [`BRISK2DEstimation::smoothedIntensity`](analysis/brisk.md#brisk2destimationsmoothedintensity) | [`features/include/pcl/features/impl/brisk_2d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/brisk_2d.hpp#L211) | 按行批量累计强度矩形和 | 窗口内部可扩宽像素后求和，但端点和固定权重项占比受尺度影响 |
| [`ESFEstimation::voxelize9`](analysis/esf.md#esfestimationvoxelize9) | [`features/include/pcl/features/impl/esf.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/esf.hpp#L424) | 跨点计算格坐标和邻格有效掩码 | 分正负执行向上或向下取整，后续 27 个邻格的离散写可能主导 |
| [`ESFEstimation::cleanup9`](analysis/esf.md#esfestimationcleanup9) | [`features/include/pcl/features/impl/esf.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/esf.hpp#L452) | 跨点计算格坐标和邻格有效掩码 | 分正负执行向上或向下取整，后续 27 个邻格的离散写可能主导 |
| [`FPFHEstimation::computeFeature`](analysis/histogram.md#fpfhestimationcomputefeature) | [`features/include/pcl/features/impl/fpfh.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/fpfh.hpp#L237) | 批量重映射搜索返回的邻居编号 | 查询成本之外能省多少取决于邻接表长度与查表局部性。 |
| [`FPFHEstimationOMP::computeFeature`](analysis/histogram.md#fpfhestimationompcomputefeature) | [`features/include/pcl/features/impl/fpfh_omp.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/fpfh_omp.hpp#L65) | 批量重映射搜索返回的邻居编号 | 查询成本之外能省多少取决于邻接表长度与查表局部性。 |
| [`IntegralImage2D<DataType, Dimension>::computeIntegralImages`](analysis/organized.md#integralimage2ddatatype-dimensioncomputeintegralimages) | [`features/include/pcl/features/impl/integral_image2D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image2D.hpp#L156) | 对多列生成有限标志及二阶积后做分块前缀 | 当前行依赖左邻且浮点加减次序敏感。 |
| [`IntegralImage2D<DataType, 1>::computeIntegralImages`](analysis/organized.md#integralimage2ddatatype-1computeintegralimages) | [`features/include/pcl/features/impl/integral_image2D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image2D.hpp#L327) | 对多列生成有限标志及二阶积后做分块前缀 | 当前行依赖左邻且浮点加减次序敏感。 |
| [`IntegralImageNormalEstimation::computeFeatureFull`](analysis/organized.md#integralimagenormalestimationcomputefeaturefull) | [`features/include/pcl/features/impl/integral_image_normal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image_normal.hpp#L835) | 并行读取多列的邻域贡献并统计有效数量 | 窗口随有效深度或边界变化，活动列比例未知。 |
| [`IntegralImageNormalEstimation::computeFeaturePart`](analysis/organized.md#integralimagenormalestimationcomputefeaturepart) | [`features/include/pcl/features/impl/integral_image_normal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image_normal.hpp#L1024) | 并行读取多列的邻域贡献并统计有效数量 | 窗口随有效深度或边界变化，活动列比例未知。 |
| [`OrganizedEdgeBase::extractEdges`](analysis/organized.md#organizededgebaseextractedges) | [`features/include/pcl/features/impl/organized_edge_detection.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/organized_edge_detection.hpp#L85) | 并行读取多列的邻域贡献并统计有效数量 | 窗口随有效深度或边界变化，活动列比例未知。 |
| [`PPFRGBRegionEstimation::computeFeature`](analysis/regional.md#ppfrgbregionestimationcomputefeature) | [`features/include/pcl/features/impl/ppfrgb.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/ppfrgb.hpp#L122) | 按有效点对掩码累计七个特征分量 | 半径搜索后同一中心的邻居已固定，区别于全点对输出，这里只累加非自身且成功的点对。 |
| [`RIFTEstimation::computeRIFT`](analysis/neighborhood.md#riftestimationcomputerift) | [`features/include/pcl/features/impl/rift.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rift.hpp#L49) | 同时计算邻点的距离和投票权重 | 平滑数学调用或同桶更新可能主导。 |
| [`computeRSD(PointInT)`](analysis/neighborhood.md#computersdpointint) | [`features/include/pcl/features/impl/rsd.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rsd.hpp#L48) | 同时计算邻点的距离和投票权重 | 平滑数学调用或同桶更新可能主导。 |
| [`computeRSD(vector)`](analysis/neighborhood.md#computersdvector) | [`features/include/pcl/features/impl/rsd.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rsd.hpp#L148) | 同时计算邻点的距离和投票权重 | 平滑数学调用或同桶更新可能主导。 |
| [`UniqueShapeContext::initCompute`](analysis/volume.md#uniqueshapecontextinitcompute) | [`features/include/pcl/features/impl/usc.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/usc.hpp#L53) | 按半径批算相邻立方差与体积 | 半径边界完成后同一仰角下各径向区间独立，沿最内存储维写表，方位方向复用相同体积。 |
| [`Narf::extractFromRangeImageWithBestRotation`](analysis/histogram.md#narfextractfromrangeimagewithbestrotation) | [`features/src/narf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L249) | 从方向强度中分块选首个最大值 | 方向抑制后可能只剩一两项。 |
| [`RangeImageBorderExtractor::blurSurfaceChanges`](analysis/organized.md#rangeimageborderextractorblursurfacechanges) | [`features/src/range_image_border_extractor.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/range_image_border_extractor.cpp#L606) | 并行读取多列的邻域贡献并统计有效数量 | 窗口随有效深度或边界变化，活动列比例未知。 |

## 定义归属

### `ShapeContext3DEstimation::initCompute`

`features/include/pcl/features/impl/3dsc.hpp`

- 代表函数　[`template <typename PointInT, typename PointNT, typename PointOutT> bool pcl::ShapeContext3DEstimation<PointInT, PointNT, PointOutT>::initCompute ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/3dsc.hpp#L52)

### `BRISK2DEstimation::smoothedIntensity`

`features/include/pcl/features/impl/brisk_2d.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT, typename KeypointT, typename IntensityT> inline int pcl::BRISK2DEstimation<PointInT, PointOutT, KeypointT, IntensityT>::smoothedIntensity ( const std::vector<unsigned char> &image, int image_width, int, const std::vector<int> &integral_image, const float key_x, const float key_y, const unsigned int scale, const unsigned int rot, const unsigned int point) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/brisk_2d.hpp#L211)

### `ESFEstimation::voxelize9`

`features/include/pcl/features/impl/esf.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT> void pcl::ESFEstimation<PointInT, PointOutT>::voxelize9 (PointCloudIn &cluster)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/esf.hpp#L424)

### `ESFEstimation::cleanup9`

`features/include/pcl/features/impl/esf.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT> void pcl::ESFEstimation<PointInT, PointOutT>::cleanup9 (PointCloudIn &cluster)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/esf.hpp#L452)

### `FPFHEstimation::computeFeature`

`features/include/pcl/features/impl/fpfh.hpp`

- 代表函数　[`template <typename PointInT, typename PointNT, typename PointOutT> void pcl::FPFHEstimation<PointInT, PointNT, PointOutT>::computeFeature (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/fpfh.hpp#L237)

### `FPFHEstimationOMP::computeFeature`

`features/include/pcl/features/impl/fpfh_omp.hpp`

- 代表函数　[`template <typename PointInT, typename PointNT, typename PointOutT> void pcl::FPFHEstimationOMP<PointInT, PointNT, PointOutT>::computeFeature (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/fpfh_omp.hpp#L65)

### `IntegralImage2D<DataType, Dimension>::computeIntegralImages`

`features/include/pcl/features/impl/integral_image2D.hpp`

- 代表函数　[`template <typename DataType, unsigned Dimension> void pcl::IntegralImage2D<DataType, Dimension>::computeIntegralImages ( const DataType *data, unsigned row_stride, unsigned element_stride)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image2D.hpp#L156)

### `IntegralImage2D<DataType, 1>::computeIntegralImages`

`features/include/pcl/features/impl/integral_image2D.hpp`

- 代表函数　[`template <typename DataType> void pcl::IntegralImage2D<DataType, 1>::computeIntegralImages ( const DataType *data, unsigned row_stride, unsigned element_stride)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image2D.hpp#L327)

### `IntegralImageNormalEstimation::computeFeatureFull`

`features/include/pcl/features/impl/integral_image_normal.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT> void pcl::IntegralImageNormalEstimation<PointInT, PointOutT>::computeFeatureFull (const float *distanceMap, const float &bad_point, PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image_normal.hpp#L835)

### `IntegralImageNormalEstimation::computeFeaturePart`

`features/include/pcl/features/impl/integral_image_normal.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT> void pcl::IntegralImageNormalEstimation<PointInT, PointOutT>::computeFeaturePart (const float *distanceMap, const float &bad_point, PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image_normal.hpp#L1024)

### `OrganizedEdgeBase::extractEdges`

`features/include/pcl/features/impl/organized_edge_detection.hpp`

- 代表函数　[`template<typename PointT, typename PointLT> void pcl::OrganizedEdgeBase<PointT, PointLT>::extractEdges (pcl::PointCloud<PointLT>& labels) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/organized_edge_detection.hpp#L85)

### `PPFRGBRegionEstimation::computeFeature`

`features/include/pcl/features/impl/ppfrgb.hpp`

- 代表函数　[`template <typename PointInT, typename PointNT, typename PointOutT> void pcl::PPFRGBRegionEstimation<PointInT, PointNT, PointOutT>::computeFeature (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/ppfrgb.hpp#L122)

### `RIFTEstimation::computeRIFT`

`features/include/pcl/features/impl/rift.hpp`

- 代表函数　[`template <typename PointInT, typename GradientT, typename PointOutT> void pcl::RIFTEstimation<PointInT, GradientT, PointOutT>::computeRIFT ( const PointCloudIn &cloud, const PointCloudGradient &gradient, int p_idx, float radius, const pcl::Indices &indices, const std::vector<float> &sqr_distances, Eigen::MatrixXf &rift_descriptor)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rift.hpp#L49)

### `computeRSD(PointInT)`

`features/include/pcl/features/impl/rsd.hpp`

- 代表函数　[`template <typename PointInT, typename PointNT, typename PointOutT> Eigen::MatrixXf pcl::computeRSD (const pcl::PointCloud<PointInT> &surface, const pcl::PointCloud<PointNT> &normals, const pcl::Indices &indices, double max_dist, int nr_subdiv, double plane_radius, PointOutT &radii, bool compute_histogram)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rsd.hpp#L48)

### `computeRSD(vector)`

`features/include/pcl/features/impl/rsd.hpp`

- 代表函数　[`template <typename PointNT, typename PointOutT> Eigen::MatrixXf pcl::computeRSD (const pcl::PointCloud<PointNT> &normals, const pcl::Indices &indices, const std::vector<float> &sqr_dists, double max_dist, int nr_subdiv, double plane_radius, PointOutT &radii, bool compute_histogram)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/rsd.hpp#L148)

### `UniqueShapeContext::initCompute`

`features/include/pcl/features/impl/usc.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT, typename PointRFT> bool pcl::UniqueShapeContext<PointInT, PointOutT, PointRFT>::initCompute ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/usc.hpp#L53)

### `Narf::extractFromRangeImageWithBestRotation`

`features/src/narf.cpp`

- 代表函数　[`bool pcl::Narf::extractFromRangeImageWithBestRotation (const RangeImage& range_image, const Eigen::Vector3f& interest_point, int descriptor_size, float support_size)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L249)

### `RangeImageBorderExtractor::blurSurfaceChanges`

`features/src/range_image_border_extractor.cpp`

- 代表函数　[`void pcl::RangeImageBorderExtractor::blurSurfaceChanges ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/range_image_border_extractor.cpp#L606)
