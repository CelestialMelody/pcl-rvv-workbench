# 有组织点云的法向与边缘

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

按图像坐标划分内区和边界，跨多列读取相同行偏移。

使用平面、深度阶跃、缺测条带和奇数宽度核对法向、曲率与标签。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `DifferenceOfNormalsEstimation::computeFeature`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/don.hpp#L84) · 推荐优化

同一下标的两组法向一一配对，能合并判断和开方。

源码中的遍历范围为 `point_id < input_->size()`。

**批量操作**　并行取两尺度法向差并求曲率。

**验收**　检查非有限分量归零以及差向量缩放。

## `IntegralImage2D<DataType, Dimension>::computeIntegralImages`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image2D.hpp#L156) · 暂缓优化

当前行依赖左邻且浮点加减次序敏感。

源码中的主要遍历范围为 `i <(width_ + 1)`、`rowIdx < height_`、`colIdx < width_`、`myIdx < Dimension`、`mxIdx < Dimension`。

**批量操作**　对多列生成有限标志及二阶积后做分块前缀。

**复筛**　对照原递推逐格检查累积误差和矩形差分，量出跨块进位与整理开销。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `IntegralImage2D<DataType, 1>::computeIntegralImages`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image2D.hpp#L327) · 暂缓优化

当前行依赖左邻且浮点加减次序敏感。

源码中的主要遍历范围为 `rowIdx < height_`、`colIdx < width_`。

**批量操作**　对多列生成有限标志及二阶积后做分块前缀。

**复筛**　对照原递推逐格检查累积误差和矩形差分，量出跨块进位与整理开销。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `IntegralImageNormalEstimation::initAverage3DGradientMethod`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image_normal.hpp#L140) · 推荐优化

相邻中心读四个固定偏移，差分数组每点四槽。

源码中的主要遍历范围为 `ri < input_->height - 1`、`ci < input_->width - 2`。

**批量操作**　同步生成水平与垂直三分量差分。

**验收**　保持边缘初始化，后续积分图仍分别构建。

## `IntegralImageNormalEstimation::computeFeature`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image_normal.hpp#L728) · 推荐优化

深度跳变判据在传播前可按行独立形成。

源码中的主要遍历范围为 `ri < input_->height-1`、`ci < input_->width-1`、`index < input_->size()`、`ri < input_->height`、`ci < input_->width`。

**批量操作**　批量检测右邻和下邻深度突变并初始化距离。

深度突变图先填 255，右向或下向差超过 2 × 系数 × (|深度| + 1) 或任一端非有限时，将边的两端置零。

相邻像素可能命中同一端，先合并各方向掩码再写。

随后整图映射为零或宽高之和。

正反两遍距离传播会读取已改写邻点，先保留原次序，核对行尾和最后一行。

**验收**　相邻标志写零以掩码合并，双向距离传播依赖前驱仍串行，末端保持全图与子集分流。

## `IntegralImageNormalEstimation::computeFeatureFull`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image_normal.hpp#L835) · 暂缓优化

窗口随有效深度或边界变化，活动列比例未知。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image_normal.hpp#L835)中的 `idx < count`、`ri < input_->height - border`、`ci < border`、`ci < input_->width - border` 核对批量边界。

**批量操作**　并行读取多列的邻域贡献并统计有效数量。

**复筛**　统计可共用偏移的列数，长内区占优则试，否则保留逐窗处理。

## `IntegralImageNormalEstimation::computeFeaturePart`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image_normal.hpp#L1024) · 暂缓优化

窗口随有效深度或边界变化，活动列比例未知。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image_normal.hpp#L1024)中的 `idx < indices_->size()` 核对批量边界。

**批量操作**　并行读取多列的邻域贡献并统计有效数量。

**复筛**　统计可共用偏移的列数，长内区占优则试，否则保留逐窗处理。

## `LinearLeastSquaresNormalEstimation::computeFeature`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/linear_least_squares_normal.hpp#L152) · 推荐优化

窗口相对位置相同，邻点差和系数可跨中心计算。

源码中的主要遍历范围为 `y < height`、`x < width`、`v <= y + smoothingSizeInt`、`u <= x + smoothingSizeInt`。

**批量操作**　对多个中心同步累加深度窗口方程并归一化。

**验收**　保持边界、长度判定和符号，不套用单点重载的 0.01 阈值。

## `OrganizedEdgeBase::assignLabelIndices`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/organized_edge_detection.hpp#L66) · 推荐优化

像素标签与通道均可按行取出，保留多标签同时命中和各类下标次序。

源码中的主要遍历范围为 `idx < input_->size()`、`edge_type < num_of_edgetype_`。

**批量操作**　按各边缘位分批压缩像素编号。

**验收**　一个标签多位命中分别写入，各列表保持原序。

## `OrganizedEdgeBase::extractEdges`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/organized_edge_detection.hpp#L85) · 暂缓优化

窗口随有效深度或边界变化，活动列比例未知。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/organized_edge_detection.hpp#L85)中的 `row < static_cast<int>(input_->height) - 1`、`col < static_cast<int>(input_->width) - 1`、`d_idx < num_of_ngbr`、`const auto &direction : directions` 核对批量边界。

**批量操作**　并行读取多列的邻域贡献并统计有效数量。

**复筛**　统计可共用偏移的列数，长内区占优则试，否则保留逐窗处理。

## `OrganizedEdgeFromRGB::extractEdges`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/organized_edge_detection.hpp#L241) · 推荐优化

像素标签与通道均可按行取出，保留多标签同时命中和各类下标次序。

源码中的主要遍历范围为 `i < input_->size()`、`row<labels.height`、`col<labels.width`。

**批量操作**　并行整理强度或法向输入并合并边缘标签。

**相关计算**　[`Edge::detectEdgeCanny`](../../2d/analysis/edge.md#edgedetectedgecanny)。

**验收**　沿用 Canny 跟踪，只对幅度等于 255 的像素置对应位。

## `OrganizedEdgeFromNormals::extractEdges`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/organized_edge_detection.hpp#L289) · 推荐优化

像素标签与通道均可按行取出，保留多标签同时命中和各类下标次序。

源码中的主要遍历范围为 `row<normals_->height`、`col<normals_->width`、`row<labels.height`、`col<labels.width`。

**批量操作**　并行整理强度或法向输入并合并边缘标签。

**相关计算**　[`Edge::canny`](../../2d/analysis/edge.md#edgecanny)。

**验收**　沿用 Canny 跟踪，只对幅度等于 255 的像素置对应位。

## `Narf::getBlurredSurfacePatch`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L269) · 推荐优化

搜索、投票或变换给定输入后，数值数组上的独立计算仍可分块，终值按普通次序核对。

源码中的主要遍历范围为 `y<new_pixel_size`、`x<new_pixel_size`。

**批量操作**　分批读取积分图矩形角点并缩放表面片。

**验收**　保留积分递推，检查边缘窗口和分母。

## `RangeImageBorderExtractor::blurSurfaceChanges`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/range_image_border_extractor.cpp#L606) · 暂缓优化

窗口随有效深度或边界变化，活动列比例未知。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/range_image_border_extractor.cpp#L606)中的 `y<static_cast<int>(range_image.height)`、`x<static_cast<int>(range_image.width)`、`y2<y+blur_radius`、`x2<x+blur_radius` 核对批量边界。

**批量操作**　并行读取多列的邻域贡献并统计有效数量。

**复筛**　统计可共用偏移的列数，长内区占优则试，否则保留逐窗处理。

## 本页定义

`features/include/pcl/features/impl/don.hpp`

- [`template <typename PointInT, typename PointNT, typename PointOutT> void pcl::DifferenceOfNormalsEstimation<PointInT, PointNT, PointOutT>::computeFeature (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/don.hpp#L84)，代表函数。

`features/include/pcl/features/impl/integral_image2D.hpp`

- [`template <typename DataType, unsigned Dimension> void pcl::IntegralImage2D<DataType, Dimension>::computeIntegralImages ( const DataType *data, unsigned row_stride, unsigned element_stride)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image2D.hpp#L156)，代表函数。
- [`template <typename DataType> void pcl::IntegralImage2D<DataType, 1>::computeIntegralImages ( const DataType *data, unsigned row_stride, unsigned element_stride)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image2D.hpp#L327)，代表函数。

`features/include/pcl/features/impl/integral_image_normal.hpp`

- [`template <typename PointInT, typename PointOutT> void pcl::IntegralImageNormalEstimation<PointInT, PointOutT>::initAverage3DGradientMethod ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image_normal.hpp#L140)，代表函数。
- [`template <typename PointInT, typename PointOutT> void pcl::IntegralImageNormalEstimation<PointInT, PointOutT>::computeFeature (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image_normal.hpp#L728)，代表函数。
- [`template <typename PointInT, typename PointOutT> void pcl::IntegralImageNormalEstimation<PointInT, PointOutT>::computeFeatureFull (const float *distanceMap, const float &bad_point, PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image_normal.hpp#L835)，代表函数。
- [`template <typename PointInT, typename PointOutT> void pcl::IntegralImageNormalEstimation<PointInT, PointOutT>::computeFeaturePart (const float *distanceMap, const float &bad_point, PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/integral_image_normal.hpp#L1024)，代表函数。

`features/include/pcl/features/impl/linear_least_squares_normal.hpp`

- [`template <typename PointInT, typename PointOutT> void pcl::LinearLeastSquaresNormalEstimation<PointInT, PointOutT>::computeFeature (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/linear_least_squares_normal.hpp#L152)，代表函数。

`features/include/pcl/features/impl/organized_edge_detection.hpp`

- [`template<typename PointT, typename PointLT> void pcl::OrganizedEdgeBase<PointT, PointLT>::assignLabelIndices (pcl::PointCloud<PointLT>& labels, std::vector<pcl::PointIndices>& label_indices) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/organized_edge_detection.hpp#L66)，代表函数。
- [`template<typename PointT, typename PointLT> void pcl::OrganizedEdgeBase<PointT, PointLT>::extractEdges (pcl::PointCloud<PointLT>& labels) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/organized_edge_detection.hpp#L85)，代表函数。
- [`template<typename PointT, typename PointLT> void pcl::OrganizedEdgeFromRGB<PointT, PointLT>::extractEdges (pcl::PointCloud<PointLT>& labels) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/organized_edge_detection.hpp#L241)，代表函数。
- [`template<typename PointT, typename PointNT, typename PointLT> void pcl::OrganizedEdgeFromNormals<PointT, PointNT, PointLT>::extractEdges (pcl::PointCloud<PointLT>& labels) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/organized_edge_detection.hpp#L289)，代表函数。

`features/src/narf.cpp`

- [`float* pcl::Narf::getBlurredSurfacePatch (int new_pixel_size, int blur_radius) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/narf.cpp#L269)，代表函数。

`features/src/range_image_border_extractor.cpp`

- [`void pcl::RangeImageBorderExtractor::blurSurfaceChanges ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/range_image_border_extractor.cpp#L606)，代表函数。
