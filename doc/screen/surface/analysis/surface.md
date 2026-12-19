# 曲面采样与局部拟合

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

先固定查询点、邻域或网格参数，保留非线性迭代、邻域发现和线性求解顺序。

比较无效邻点、退化窗口、局部系数和最终曲面点。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `BilateralUpsampling::performProcessing`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/bilateral_upsampling.hpp#L87) · 推荐优化

邻域相对偏移固定，权重表可按颜色差聚集。

源码中的主要遍历范围为 `x < static_cast<int>(input_->width)`、`y < static_cast<int>(input_->height)`、`x_w < end_window_x`、`y_w < end_window_y`。

**批量操作**　并行读取窗口颜色距离并加权深度。

**验收**　检查无效输入、边缘与权重和，保持输出组织结构。

## `GridProjection::scaleInputDataPoint`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/grid_projection.hpp#L73) · 推荐优化

全云共用同一尺度，逐点读改写可跨点做。

源码中的遍历范围为 `*data_`。

**批量操作**　同步缩放点的三坐标。

**验收**　核对包围盒同步缩放及非坐标字段。

## `GridProjection::getVectorAtPoint`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/grid_projection.hpp#L350) · 暂缓优化

间接读和逐点 pow 的成本可能覆盖乘加收益。

源码中的主要遍历范围为 `i < pt_union_indices.size()`、`i < pt_union_weight.size()`。

**批量操作**　批算邻点距离及高斯权重。

**复筛**　记录实际邻域长度及指数范围，检查向量数学映射和权重误差对方向的影响。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `GridProjection::getVectorAtPointKNN`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/grid_projection.hpp#L395) · 暂缓优化

间接读和逐点 pow 的成本可能覆盖乘加收益。

源码中的遍历范围为 `i < k_`。

**批量操作**　批算邻点距离及高斯权重。

**复筛**　记录实际邻域长度及指数范围，检查向量数学映射和权重误差对方向的影响。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `GridProjection::getMagAtPoint`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/grid_projection.hpp#L429) · 暂缓优化

间接读和逐点 pow 的成本可能覆盖乘加收益。

源码中的遍历范围为 `i < pt_union_indices.size()`。

**批量操作**　批算邻点距离及高斯权重。

**复筛**　记录实际邻域长度及指数范围，检查向量数学映射和权重误差对方向的影响。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `MarchingCubesRBF::voxelizeData`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/marching_cubes_rbf.hpp#L49) · 推荐优化

同一点参与一整行距离，求解后各体素独立复用系数。

源码中的主要遍历范围为 `row_i < 2*N`、`col_i < 2*N`、`i < N`、`x < res_x_`、`y < res_y_`。

**批量操作**　批算径向基核矩阵和逐体素核加权和。

**验收**　核对法向偏移的第二组样本、距离三次方及列主序写入，保留 Eigen 求解。

## `MLSResult::computeMLSSurface`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/mls.hpp#L688) · 推荐优化

局部坐标轴固定后每个邻点能独立展开相同次数的幂。

源码中的主要遍历范围为 `ni < static_cast<std::size_t>(num_neighbors)`、`ui <= order`、`vi <= order - ui`。

**批量操作**　批量计算邻点局部坐标、权重输入与多项式列。

**相关计算**　[`computeCovarianceMatrix(cloud, indices, centroid)`](../../common/analysis/statistics.md#computecovariancematrixcloud-indices-centroid)、[`compute3DCentroid(cloud, indices)`](../../common/analysis/statistics.md#compute3dcentroidcloud-indices)。

**验收**　复用质心与协方差，权重回调维持原序，保持阶数门槛和 LLT 求解。

## `OrganizedFastMesh::makeQuadMesh`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/organized_fast_mesh.hpp#L98) · 暂缓优化

跨边测试和拓扑写入可能主导。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/organized_fast_mesh.hpp#L98)中的 `y < last_row`、`x < last_column` 核对批量边界。

**批量操作**　按列先生成网格顶点有效掩码。

**复筛**　测完整规则格的比例及预检成本，长规则区做并行预判，零散格则停。

## `OrganizedFastMesh::makeRightCutMesh`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/organized_fast_mesh.hpp#L135) · 暂缓优化

跨边测试和拓扑写入可能主导。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/organized_fast_mesh.hpp#L135)中的 `y < last_row`、`x < last_column` 核对批量边界。

**批量操作**　按列先生成网格顶点有效掩码。

**复筛**　测完整规则格的比例及预检成本，长规则区做并行预判，零散格则停。

## `OrganizedFastMesh::makeLeftCutMesh`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/organized_fast_mesh.hpp#L176) · 暂缓优化

跨边测试和拓扑写入可能主导。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/organized_fast_mesh.hpp#L176)中的 `y < last_row`、`x < last_column` 核对批量边界。

**批量操作**　按列先生成网格顶点有效掩码。

**复筛**　测完整规则格的比例及预检成本，长规则区做并行预判，零散格则停。

## `OrganizedFastMesh::makeAdaptiveCutMesh`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/organized_fast_mesh.hpp#L217) · 暂缓优化

跨边测试和拓扑写入可能主导。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/organized_fast_mesh.hpp#L217)中的 `y < last_row`、`x < last_column` 核对批量边界。

**批量操作**　按列先生成网格顶点有效掩码。

**复筛**　测完整规则格的比例及预检成本，长规则区做并行预判，零散格则停。

## `SurfelSmoothing::smoothCloudIteration`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/surfel_smoothing.hpp#L80) · 暂缓优化

邻域大小、权重回调与外部求解的占比尚未分清。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/surfel_smoothing.hpp#L80)中的 `i < interm_cloud_->size()`、`nn_index_i < nn_indices.size()`、`true` 核对批量边界。

**批量操作**　批处理已知邻域的投影、距离和权重。

**复筛**　统计查询后可直读的独立样本数，长数值段占优就做，逐点查询或求解占优则停。

## `SurfelSmoothing::smoothPoint`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/surfel_smoothing.hpp#L156) · 暂缓优化

邻域大小、权重回调与外部求解的占比尚未分清。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/surfel_smoothing.hpp#L156)中的 `nn_index_i < nn_indices.size()` 核对批量边界。

**批量操作**　批处理已知邻域的投影、距离和权重。

**复筛**　统计查询后可直读的独立样本数，长数值段占优就做，逐点查询或求解占优则停。

## `SurfelSmoothing::extractSalientFeaturesBetweenScales`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/surfel_smoothing.hpp#L271) · 推荐优化

邻居查询之前存在一遍覆盖整云的差值计算。

源码中的主要遍历范围为 `i < cloud2->size()`、`point_i < static_cast<int>(cloud2->size())`、`nn_indices`。

**批量操作**　对齐两层对应点求差并与法向点乘。

**验收**　保持大小不匹配退出、邻域搜索和严格极值判定。

## `EarClipping::area`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/ear_clipping.cpp#L114) · 推荐优化

顶点序列确定后只需相邻错位加载。

源码中的遍历范围为 `cur < n`。

**批量操作**　批量归约相邻顶点叉积。

**验收**　保持闭合边与单位法向方向，核对退化三角形。

## 本页定义

`surface/include/pcl/surface/impl/bilateral_upsampling.hpp`

- [`template <typename PointInT, typename PointOutT> void pcl::BilateralUpsampling<PointInT, PointOutT>::performProcessing (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/bilateral_upsampling.hpp#L87)，代表函数。

`surface/include/pcl/surface/impl/grid_projection.hpp`

- [`template <typename PointNT> void pcl::GridProjection<PointNT>::scaleInputDataPoint (double scale_factor)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/grid_projection.hpp#L73)，代表函数。
- [`template <typename PointNT> void pcl::GridProjection<PointNT>::getVectorAtPoint (const Eigen::Vector4f &p, pcl::Indices &pt_union_indices, Eigen::Vector3f &vo)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/grid_projection.hpp#L350)，代表函数。
- [`template <typename PointNT> void pcl::GridProjection<PointNT>::getVectorAtPointKNN (const Eigen::Vector4f &p, pcl::Indices &k_indices, std::vector <float> &k_squared_distances, Eigen::Vector3f &vo)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/grid_projection.hpp#L395)，代表函数。
- [`template <typename PointNT> double pcl::GridProjection<PointNT>::getMagAtPoint (const Eigen::Vector4f &p, const pcl::Indices &pt_union_indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/grid_projection.hpp#L429)，代表函数。

`surface/include/pcl/surface/impl/marching_cubes_rbf.hpp`

- [`template <typename PointNT> void pcl::MarchingCubesRBF<PointNT>::voxelizeData ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/marching_cubes_rbf.hpp#L49)，代表函数。

`surface/include/pcl/surface/impl/mls.hpp`

- [`template <typename PointT> void pcl::MLSResult::computeMLSSurface (const pcl::PointCloud<PointT> &cloud, pcl::index_t index, const pcl::Indices &nn_indices, double search_radius, int polynomial_order, std::function<double(const double)> weight_func)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/mls.hpp#L688)，代表函数。

`surface/include/pcl/surface/impl/organized_fast_mesh.hpp`

- [`template <typename PointInT> void pcl::OrganizedFastMesh<PointInT>::makeQuadMesh (std::vector<pcl::Vertices>& polygons)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/organized_fast_mesh.hpp#L98)，代表函数。
- [`template <typename PointInT> void pcl::OrganizedFastMesh<PointInT>::makeRightCutMesh (std::vector<pcl::Vertices>& polygons)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/organized_fast_mesh.hpp#L135)，代表函数。
- [`template <typename PointInT> void pcl::OrganizedFastMesh<PointInT>::makeLeftCutMesh (std::vector<pcl::Vertices>& polygons)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/organized_fast_mesh.hpp#L176)，代表函数。
- [`template <typename PointInT> void pcl::OrganizedFastMesh<PointInT>::makeAdaptiveCutMesh (std::vector<pcl::Vertices>& polygons)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/organized_fast_mesh.hpp#L217)，代表函数。

`surface/include/pcl/surface/impl/surfel_smoothing.hpp`

- [`template <typename PointT, typename PointNT> float pcl::SurfelSmoothing<PointT, PointNT>::smoothCloudIteration (PointCloudInPtr &output_positions, NormalCloudPtr &output_normals)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/surfel_smoothing.hpp#L80)，代表函数。
- [`template <typename PointT, typename PointNT> void pcl::SurfelSmoothing<PointT, PointNT>::smoothPoint (std::size_t &point_index, PointT &output_point, PointNT &output_normal)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/surfel_smoothing.hpp#L156)，代表函数。
- [`template <typename PointT, typename PointNT> void pcl::SurfelSmoothing<PointT, PointNT>::extractSalientFeaturesBetweenScales (PointCloudInPtr &cloud2, NormalCloudPtr &cloud2_normals, pcl::IndicesPtr &output_features)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/surfel_smoothing.hpp#L271)，代表函数。

`surface/src/ear_clipping.cpp`

- [`float pcl::EarClipping::area (const Indices& vertices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/ear_clipping.cpp#L114)，代表函数。
