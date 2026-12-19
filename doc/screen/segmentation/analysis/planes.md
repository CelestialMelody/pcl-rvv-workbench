# 平面分割与轮廓投影

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

平面、视点或多边形在整批查询中不变，连通区域扩张仍按原状态推进。

核对投影分母、平面朝向、边界点、孔洞和标签。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `ApproximateProgressiveMorphologicalFilter::extract`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/approximate_progressive_morphological_filter.hpp#L59) · 推荐优化

尺度间有反馈，本尺度的地面集合在 swap 前固定。

源码中的主要遍历范围为 `window_size < max_window_size_`、`i < static_cast<int>(input_->size())`、`*indices_`、`i < window_sizes.size()`、`row < rows`。

**批量操作**　同一尺度内批量判断高度差并压缩地面下标。

**验收**　保留窗口演化，近似版按原网格访问，核对阈值等号及多轮保留顺序。

## `isPointIn2DPolygon`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/extract_polygonal_prism_data.hpp#L47) · 推荐优化

平面估计后维度选择固定，可跨顶点重排。

源码中的遍历范围为 `i < polygon.size()`。

**批量操作**　投影整组轮廓到选定的两个分量。

**相关计算**　[`isXYPointIn2DXYPolygon`](planes.md#isxypointin2dxypolygon)。

**验收**　保持投影维与点内测试次序。

## `isXYPointIn2DXYPolygon`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/extract_polygonal_prism_data.hpp#L107) · 推荐优化

前一个端点就是错位读取的顶点，翻转状态可用异或归约。

源码中的遍历范围为 `i < nr_poly_points`。

**批量操作**　分块比较相邻边交叉判据并归约奇偶。

**验收**　保留首尾闭合与严格不等式，检查点落边和顶点。

## `ExtractPolygonalPrismData::segment`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/extract_polygonal_prism_data.hpp#L148) · 推荐优化

拟合平面后各输入点独立，可先按高度压缩再判轮廓。

源码中的主要遍历范围为 `i < planar_hull_->size()`、`i < polygons_.size()`、`polygon_i.vertices`、`i < projected_points.size()`、`polygons`。

**批量操作**　批量计算棱柱高度并筛选投影位置。

**相关计算**　[`isXYPointIn2DXYPolygon`](planes.md#isxypointin2dxypolygon)。

**验收**　保留多轮廓的组合逻辑与原下标。

## `projectToPlaneFromViewpoint`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/organized_multi_plane_segmentation.hpp#L49) · 推荐优化

各点共享法向和分子，点积和除法可并行。

源码中的遍历范围为 `i < cloud.size()`。

**批量操作**　同步计算多条视线与平面的交点。

**验收**　测试平行视线及位于视点的样本。

## `OrganizedMultiPlaneSegmentation::segment`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/organized_multi_plane_segmentation.hpp#L82) · 推荐优化

连通分割之前需要整云的 plane_d 数组。

源码中的主要遍历范围为 `i < input_->size()`、`label_indices`。

**批量操作**　成批计算输入点与对应法向的点积。

**验收**　保留连通标记、分簇协方差和曲率阈值。

## `OrganizedMultiPlaneSegmentation::segment(PlanarRegion)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/organized_multi_plane_segmentation.hpp#L195) · 推荐优化

找完区域边界后下标数组固定，批量聚集到连续边界云不影响此前的连通标记。

**批量操作**　按边界序列聚集点记录。

**相关计算**　[`OrganizedMultiPlaneSegmentation::segment`](planes.md#organizedmultiplanesegmentationsegment)。

**验收**　先保留区域查找和投影选项，对照空边界、重复顶点、轮廓次序及最终区域。

## `OrganizedMultiPlaneSegmentation::refine`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/organized_multi_plane_segmentation.hpp#L320) · 暂缓优化

相邻标签更新与区域增长可能改变后续输入。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/organized_multi_plane_segmentation.hpp#L320)中的 `i < model_coefficients.size()`、`rowIdx < labels->height - 1`、`colIdx < labels->width - 1`、`colIdx >= 0` 核对批量边界。

**批量操作**　分块计算候选平面距离和标签判定。

**复筛**　检查读图是否固定，独立的判定扫描才做，前项改写下个标签时停。

## `ProgressiveMorphologicalFilter::extract`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/progressive_morphological_filter.hpp#L58) · 推荐优化

尺度间有反馈，本尺度的地面集合在 swap 前固定。

源码中的主要遍历范围为 `window_size < max_window_size_`、`i < window_sizes.size()`、`p_idx < ground.size()`。

**批量操作**　同一尺度内批量判断高度差并压缩地面下标。

**验收**　保留窗口演化，近似版按原网格访问，核对阈值等号及多轮保留顺序。

## 本页定义

`segmentation/include/pcl/segmentation/impl/approximate_progressive_morphological_filter.hpp`

- [`template <typename PointT> void pcl::ApproximateProgressiveMorphologicalFilter<PointT>::extract (Indices& ground)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/approximate_progressive_morphological_filter.hpp#L59)，代表函数。

`segmentation/include/pcl/segmentation/impl/extract_polygonal_prism_data.hpp`

- [`template <typename PointT> bool pcl::isPointIn2DPolygon (const PointT &point, const pcl::PointCloud<PointT> &polygon)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/extract_polygonal_prism_data.hpp#L47)，代表函数。
- [`template <typename PointT> bool pcl::isXYPointIn2DXYPolygon (const PointT &point, const pcl::PointCloud<PointT> &polygon)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/extract_polygonal_prism_data.hpp#L107)，代表函数。
- [`template <typename PointT> void pcl::ExtractPolygonalPrismData<PointT>::segment (pcl::PointIndices &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/extract_polygonal_prism_data.hpp#L148)，代表函数。

`segmentation/include/pcl/segmentation/impl/organized_multi_plane_segmentation.hpp`

- [`template <typename PointT> pcl::PointCloud<PointT> projectToPlaneFromViewpoint (pcl::PointCloud<PointT>& cloud, Eigen::Vector4f& normal, Eigen::Vector3f& centroid, Eigen::Vector3f& vp)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/organized_multi_plane_segmentation.hpp#L49)，代表函数。
- [`template<typename PointT, typename PointNT, typename PointLT> void pcl::OrganizedMultiPlaneSegmentation<PointT, PointNT, PointLT>::segment (std::vector<ModelCoefficients>& model_coefficients, std::vector<PointIndices>& inlier_indices, std::vector<Eigen::Vector4f, Eigen::aligned_allocator<Eigen::Vector4f> >& centroids, std::vector <Eigen::Matrix3f, Eigen::aligned_allocator<Eigen::Matrix3f> >& covariances, pcl::PointCloud<PointLT>& labels, std::vector<pcl::PointIndices>& label_indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/organized_multi_plane_segmentation.hpp#L82)，代表函数。
- [`template<typename PointT, typename PointNT, typename PointLT> void pcl::OrganizedMultiPlaneSegmentation<PointT, PointNT, PointLT>::segment (std::vector<PlanarRegion<PointT>, Eigen::aligned_allocator<PlanarRegion<PointT> > >& regions)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/organized_multi_plane_segmentation.hpp#L195)，代表函数。
- [`template<typename PointT, typename PointNT, typename PointLT> void pcl::OrganizedMultiPlaneSegmentation<PointT, PointNT, PointLT>::refine (std::vector<ModelCoefficients>& model_coefficients, std::vector<PointIndices>& inlier_indices, PointCloudLPtr& labels, std::vector<pcl::PointIndices>& label_indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/organized_multi_plane_segmentation.hpp#L320)，代表函数。

`segmentation/include/pcl/segmentation/impl/progressive_morphological_filter.hpp`

- [`template <typename PointT> void pcl::ProgressiveMorphologicalFilter<PointT>::extract (Indices& ground)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/progressive_morphological_filter.hpp#L58)，代表函数。
