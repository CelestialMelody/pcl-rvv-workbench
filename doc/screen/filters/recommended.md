# 推荐优化

本组共 46 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 推荐理由 |
| --- | --- | --- | --- |
| [`BoxClipper3D::clipPointCloud3D`](analysis/clip.md#boxclipper3dclippointcloud3d) | [`filters/include/pcl/filters/impl/box_clipper3D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/box_clipper3D.hpp#L194) | 批量变换齐次坐标并比较单位盒 | 同一个矩阵供所有点使用，四分量绝对值都要不大于一。 |
| [`filters::Convolution::convolveRows`](analysis/convolution.md#filtersconvolutionconvolverows) | [`filters/include/pcl/filters/impl/convolution.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L91) | 对相邻输出广播同一核系数并保序累加 | 同一行或列的核在所有中心复用，可摊薄单点调用和循环控制。 |
| [`filters::Convolution::convolveCols`](analysis/convolution.md#filtersconvolutionconvolvecols) | [`filters/include/pcl/filters/impl/convolution.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L111) | 对相邻输出广播同一核系数并保序累加 | 同一行或列的核在所有中心复用，可摊薄单点调用和循环控制。 |
| [`CovarianceSampling::initCompute`](analysis/sampling.md#covariancesamplinginitcompute) | [`filters/include/pcl/filters/impl/covariance_sampling.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/covariance_sampling.hpp#L49) | 归约索引点质心、偏移长度及归一化坐标 | 三遍访问在各自的公共尺度确定后可并行。 |
| [`CovarianceSampling::computeCovarianceMatrix`](analysis/sampling.md#covariancesamplingcomputecovariancematrix) | [`filters/include/pcl/filters/impl/covariance_sampling.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/covariance_sampling.hpp#L108) | 批量形成缩放点与法向的叉积及矩阵列 | 固定六行的矩阵可按多个点同时填列。 |
| [`CovarianceSampling::applyFilter`](analysis/sampling.md#covariancesamplingapplyfilter) | [`filters/include/pcl/filters/impl/covariance_sampling.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/covariance_sampling.hpp#L130) | 批算六维候选向量和各轴投影并映回原下标 | 按轴排序前各点投影独立，选样迭代保序，末尾可按样本位置批量映回原索引。 |
| [`CropBox<PointT>::applyFilter`](analysis/clip.md#cropboxpointtapplyfilter) | [`filters/include/pcl/filters/impl/crop_box.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/crop_box.hpp#L50) | 依次应用可选变换、平移与旋转后批量判盒 | 变换开关在点循环期间不变，三个方向可共用命中掩码。 |
| [`CropHull::getHullCloudRange`](analysis/clip.md#crophullgethullcloudrange) | [`filters/include/pcl/filters/impl/crop_hull.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/crop_hull.hpp#L74) | 按多边形索引聚集顶点求三轴跨度 | 顶点范围不随极值更新而改变。 |
| [`CropHull::applyFilter3D`](analysis/clip.md#crophullapplyfilter3d) | [`filters/include/pcl/filters/impl/crop_hull.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/crop_hull.hpp#L133) | 同时检验一条射线与多个三角形的交点 | 一条射线对应多条边或多个三角形，可合批量判断交点，边界及交点计数依原式。 |
| [`CropHull::isPointIn2DPolyWithVertIndices`](analysis/clip.md#crophullispointin2dpolywithvertindices) | [`filters/include/pcl/filters/impl/crop_hull.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/crop_hull.hpp#L170) | 批量判定射线交边再求奇偶 | 一条射线对应多条边或多个三角形，可合批量判断交点，边界及交点计数依原式。 |
| [`FarthestPointSampling::applyFilter`](analysis/sampling.md#farthestpointsamplingapplyfilter) | [`filters/include/pcl/filters/impl/farthest_point_sampling.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/farthest_point_sampling.hpp#L20) | 每轮更新最小距离、定位最远点并整理余项 | 随机性只决定首点，轮内基点固定且距离数组连续。 |
| [`FastBilateralFilter::applyFilter`](analysis/image.md#fastbilateralfilterapplyfilter) | [`filters/include/pcl/filters/impl/fast_bilateral.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/fast_bilateral.hpp#L50) | 批量求深度范围、替换无效值并平滑小网格 | 网格累加有冲突，之前的深度极值和无效值替换已能逐点并行，平滑按相邻输出另验。 |
| [`FastBilateralFilterOMP::applyFilter`](analysis/image.md#fastbilateralfilterompapplyfilter) | [`filters/include/pcl/filters/impl/fast_bilateral_omp.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/fast_bilateral_omp.hpp#L61) | 批量求深度范围、替换无效值并平滑小网格 | 网格累加有冲突，之前的深度极值和无效值替换已能逐点并行，平滑按相邻输出另验。 |
| [`removeNaNFromPointCloud(cloud_in, cloud_out, index)`](analysis/clip.md#removenanfrompointcloudcloud_in-cloud_out-index) | [`filters/include/pcl/filters/impl/filter.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/filter.hpp#L45) | 同时检验三分量有限性并紧凑写点或下标 | 各分量共享一张保留掩码，能减少逐点条件与写指针更新。 |
| [`removeNaNNormalsFromPointCloud`](analysis/clip.md#removenannormalsfrompointcloud) | [`filters/include/pcl/filters/impl/filter.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/filter.hpp#L98) | 同时检验三分量有限性并紧凑写点或下标 | 各分量共享一张保留掩码，能减少逐点条件与写指针更新。 |
| [`removeNaNFromPointCloud(cloud_in, index)`](analysis/clip.md#removenanfrompointcloudcloud_in-index) | [`filters/include/pcl/filters/impl/filter_indices.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/filter_indices.hpp#L44) | 同时检验三分量有限性并紧凑写点或下标 | 各分量共享一张保留掩码，能减少逐点条件与写指针更新。 |
| [`FrustumCulling::applyFilter`](analysis/clip.md#frustumcullingapplyfilter) | [`filters/include/pcl/filters/impl/frustum_culling.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/frustum_culling.hpp#L45) | 一批点同步计算视锥各平面关系 | 平面在循环前构造，可广播系数并合并多次判定。 |
| [`GridMinimum::applyFilterIndices`](analysis/sampling.md#gridminimumapplyfilterindices) | [`filters/include/pcl/filters/impl/grid_minimum.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/grid_minimum.hpp#L80) | 批量过滤并量化坐标生成网格键与原下标 | 排序或按组聚合前，坐标筛选、缩放和网格键生成只读当前点，保留相同键的后续次序。 |
| [`ModelOutlierRemoval::applyFilterIndices`](analysis/clip.md#modeloutlierremovalapplyfilterindices) | [`filters/include/pcl/filters/impl/model_outlier_removal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/model_outlier_removal.hpp#L144) | 批检坐标有限性并稳定收集下标 | 模型设置失败时存在独立有限性筛选，正常路径的可替换阈值回调保留调用次数和次序。 |
| [`PassThrough::applyFilterIndices`](analysis/clip.md#passthroughapplyfilterindices) | [`filters/include/pcl/filters/impl/passthrough.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/passthrough.hpp#L46) | 按字段偏移批量判断有效性和通过区间 | 字段查找只需一次，随后步长固定，可合并区间比较与输出选择。 |
| [`PlaneClipper3D::clipPointCloud3D`](analysis/clip.md#planeclipper3dclippointcloud3d) | [`filters/include/pcl/filters/impl/plane_clipper3D.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/plane_clipper3D.hpp#L174) | 批量计算点与平面法向点积 | 法向和常数固定，比较掩码可直接压缩。 |
| [`filters::Pyramid<PointT>::compute`](analysis/image.md#filterspyramidpointtcompute) | [`filters/include/pcl/filters/impl/pyramid.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/pyramid.hpp#L99) | 跨降采样中心累计窗口权重和通道值 | 每层输入已固定，邻域重叠只涉及读取，可跨输出中心复用权重，保留各点型独有的通道写回。 |
| [`RadiusOutlierRemoval::applyFilterIndices`](analysis/neighbors.md#radiusoutlierremovalapplyfilterindices) | [`filters/include/pcl/filters/impl/radius_outlier_removal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/radius_outlier_removal.hpp#L48) | 分块读取 to_keep 并压缩两组原下标 | 稠密与非稠密搜索都已生成连续字节标志，收尾无需再查询。 |
| [`SamplingSurfaceNormal::findXYZMaxMin`](analysis/sampling.md#samplingsurfacenormalfindxyzmaxmin) | [`filters/include/pcl/filters/impl/sampling_surface_normal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/sampling_surface_normal.hpp#L78) | 对分区点成批求界或一二阶统计 | 分区一旦指定即可共享多组归约的读点成本。 |
| [`SamplingSurfaceNormal::computeMeanAndCovarianceMatrix`](analysis/sampling.md#samplingsurfacenormalcomputemeanandcovariancematrix) | [`filters/include/pcl/filters/impl/sampling_surface_normal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/sampling_surface_normal.hpp#L206) | 对分区点成批求界或一二阶统计 | 分区一旦指定即可共享多组归约的读点成本。 |
| [`ShadowPoints::applyFilter(PointCloud &output)`](analysis/clip.md#shadowpointsapplyfilterpointcloud-output) | [`filters/include/pcl/filters/impl/shadowpoints.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/shadowpoints.hpp#L46) | 成批计算点与法线点积并按阈值分流 | 两组点按位置配对，乘加与绝对值可同时执行。 |
| [`ShadowPoints::applyFilter(Indices &indices)`](analysis/clip.md#shadowpointsapplyfilterindices-indices) | [`filters/include/pcl/filters/impl/shadowpoints.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/shadowpoints.hpp#L85) | 成批计算点与法线点积并按阈值分流 | 两组点按位置配对，乘加与绝对值可同时执行。 |
| [`StatisticalOutlierRemoval::applyFilterIndices`](analysis/neighbors.md#statisticaloutlierremovalapplyfilterindices) | [`filters/include/pcl/filters/impl/statistical_outlier_removal.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/statistical_outlier_removal.hpp#L47) | 批量开方邻距、归约统计并二次筛选 | 跳过自身后的邻距和全局距离数组均已物化。 |
| [`getMinMax3D(PCLPointCloud2, XYZ)`](analysis/bounds.md#getminmax3dpclpointcloud2-xyz) | [`filters/include/pcl/filters/impl/voxel_grid.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid.hpp#L50) | 按点步长抽取 XYZ 后并行求界 | 字段偏移在扫描期间固定，类型检查后可直接按步长加载。 |
| [`getMinMax3D(PCLPointCloud2, indices, XYZ)`](analysis/bounds.md#getminmax3dpclpointcloud2-indices-xyz) | [`filters/include/pcl/filters/impl/voxel_grid.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid.hpp#L130) | 按点步长抽取 XYZ 后并行求界 | 字段偏移在扫描期间固定，类型检查后可直接按步长加载。 |
| [`getMinMax3D(PCLPointCloud2, XYZ, distance_field_name)`](analysis/bounds.md#getminmax3dpclpointcloud2-xyz-distance_field_name) | [`filters/include/pcl/filters/impl/voxel_grid.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid.hpp#L209) | 先按距离字段掩码筛选再归约坐标边界 | 字段判断和六个极值共用同批点，节省分支和重复地址计算。 |
| [`getMinMax3D(PCLPointCloud2, indices, XYZ, distance_field_name)`](analysis/bounds.md#getminmax3dpclpointcloud2-indices-xyz-distance_field_name) | [`filters/include/pcl/filters/impl/voxel_grid.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid.hpp#L323) | 先按距离字段掩码筛选再归约坐标边界 | 字段判断和六个极值共用同批点，节省分支和重复地址计算。 |
| [`getMinMax3D(PointT, distance_field_name)`](analysis/bounds.md#getminmax3dpointt-distance_field_name) | [`filters/include/pcl/filters/impl/voxel_grid.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid.hpp#L431) | 先按距离字段掩码筛选再归约坐标边界 | 字段判断和六个极值共用同批点，节省分支和重复地址计算。 |
| [`getMinMax3D(PointT, indices, distance_field_name)`](analysis/bounds.md#getminmax3dpointt-indices-distance_field_name) | [`filters/include/pcl/filters/impl/voxel_grid.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid.hpp#L512) | 先按距离字段掩码筛选再归约坐标边界 | 字段判断和六个极值共用同批点，节省分支和重复地址计算。 |
| [`VoxelGrid::applyFilter(PointCloud &output)`](analysis/sampling.md#voxelgridapplyfilterpointcloud-output) | [`filters/include/pcl/filters/impl/voxel_grid.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid.hpp#L596) | 批量过滤并量化坐标生成网格键与原下标 | 排序或按组聚合前，坐标筛选、缩放和网格键生成只读当前点，保留相同键的后续次序。 |
| [`CropBox<pcl::PCLPointCloud2>::applyFilter`](analysis/clip.md#cropboxpclpclpointcloud2applyfilter) | [`filters/src/crop_box.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/crop_box.cpp#L98) | 依次应用可选变换、平移与旋转后批量判盒 | 变换开关在点循环期间不变，三个方向可共用命中掩码。 |
| [`ExtractIndices<PCLPointCloud2>::applyFilter(消息)`](analysis/complement.md#extractindicespclpointcloud2applyfilter消息) | [`filters/src/extract_indices.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/extract_indices.cpp#L44) | 按点步距批量聚集固定长度记录 | 非组织化输出可从原下标或有序差集批量读点，直接写出连续记录，组织化分支逐字段填值保留。 |
| [`PassThrough::applyFilter(PCLPointCloud2 &output)`](analysis/clip.md#passthroughapplyfilterpclpointcloud2-output) | [`filters/src/passthrough.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/passthrough.cpp#L44) | 按字段偏移批量判断有效性和通过区间 | 字段查找只需一次，随后步长固定，可合并区间比较与输出选择。 |
| [`PassThrough::applyFilter(Indices &indices)`](analysis/clip.md#passthroughapplyfilterindices-indices) | [`filters/src/passthrough.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/passthrough.cpp#L276) | 按字段阈值筛出保留和移除下标 | 实际遍历 resize 后的输出 indices，先整块取出再向前压缩，移除表另计。 |
| [`filters::Pyramid<pcl::PointXYZRGB>::compute`](analysis/image.md#filterspyramidpclpointxyzrgbcompute) | [`filters/src/pyramid.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/pyramid.cpp#L47) | 跨降采样中心累计窗口权重和通道值 | 每层输入已固定，邻域重叠只涉及读取，可跨输出中心复用权重，保留各点型独有的通道写回。 |
| [`filters::Pyramid<pcl::PointXYZRGBA>::compute`](analysis/image.md#filterspyramidpclpointxyzrgbacompute) | [`filters/src/pyramid.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/pyramid.cpp#L170) | 跨降采样中心累计窗口权重和通道值 | 每层输入已固定，邻域重叠只涉及读取，可跨输出中心复用权重，保留各点型独有的通道写回。 |
| [`filters::Pyramid<pcl::RGB>::compute`](analysis/image.md#filterspyramidpclrgbcompute) | [`filters/src/pyramid.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/pyramid.cpp#L305) | 跨降采样中心累计窗口权重和通道值 | 每层输入已固定，邻域重叠只涉及读取，可跨输出中心复用权重，保留各点型独有的通道写回。 |
| [`StatisticalOutlierRemoval::applyFilter(PCLPointCloud2 &output)`](analysis/neighbors.md#statisticaloutlierremovalapplyfilterpclpointcloud2-output) | [`filters/src/statistical_outlier_removal.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/statistical_outlier_removal.cpp#L45) | 按统计阈值批量筛选距离并搬移输出 | 消息输出有独立缓冲和移除表准备，统计后可分块比较距离并按点步长复制。 |
| [`StatisticalOutlierRemoval::generateStatistics`](analysis/neighbors.md#statisticaloutlierremovalgeneratestatistics) | [`filters/src/statistical_outlier_removal.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/statistical_outlier_removal.cpp#L185) | 从邻距生成均值并归约全局距离统计量 | 两种消息输出均复用同一统计过程。 |
| [`VoxelGrid::applyFilter(PCLPointCloud2 &output)`](analysis/sampling.md#voxelgridapplyfilterpclpointcloud2-output) | [`filters/src/voxel_grid.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/voxel_grid.cpp#L51) | 批量过滤并量化坐标生成网格键与原下标 | 排序或按组聚合前，坐标筛选、缩放和网格键生成只读当前点，保留相同键的后续次序。 |
| [`VoxelGridLabel::applyFilter`](analysis/sampling.md#voxelgridlabelapplyfilter) | [`filters/src/voxel_grid_label.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/voxel_grid_label.cpp#L45) | 批量过滤并量化坐标生成网格键与原下标 | 排序或按组聚合前，坐标筛选、缩放和网格键生成只读当前点，保留相同键的后续次序。 |

## 定义归属

### `BoxClipper3D::clipPointCloud3D`

`filters/include/pcl/filters/impl/box_clipper3D.hpp`

- 同一输出的单点计算　[`template<typename PointT> bool pcl::BoxClipper3D<PointT>::clipPoint3D (const PointT& point) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/box_clipper3D.hpp#L106)
- 代表函数　[`template<typename PointT> void pcl::BoxClipper3D<PointT>::clipPointCloud3D (const pcl::PointCloud<PointT>& cloud_in, Indices& clipped, const Indices& indices) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/box_clipper3D.hpp#L194)

### `filters::Convolution::convolveRows`

`filters/include/pcl/filters/impl/convolution.hpp`

- 代表函数　[`template <typename PointIn, typename PointOut> inline void pcl::filters::Convolution<PointIn, PointOut>::convolveRows (PointCloudOut& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L91)
- 单点核与类型分流　[`template <typename PointIn, typename PointOut> inline PointOut pcl::filters::Convolution<PointIn, PointOut>::convolveOneRowDense (int i, int j)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L169)
- 单点核与类型分流　[`template <typename PointIn, typename PointOut> inline PointOut pcl::filters::Convolution<PointIn, PointOut>::convolveOneRowNonDense (int i, int j)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L189)
- 单点核与类型分流　[`template<> inline pcl::RGB pcl::filters::Convolution<pcl::RGB, pcl::RGB>::convolveOneRowNonDense (int i, int j)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L259)
- 边界策略主体　[`template <typename PointIn, typename PointOut> void pcl::filters::Convolution<PointIn, PointOut>::convolve_rows (PointCloudOut& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L277)
- 边界策略主体　[`template <typename PointIn, typename PointOut> void pcl::filters::Convolution<PointIn, PointOut>::convolve_rows_duplicate (PointCloudOut& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L323)
- 边界策略主体　[`template <typename PointIn, typename PointOut> void pcl::filters::Convolution<PointIn, PointOut>::convolve_rows_mirror (PointCloudOut& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L370)

`filters/src/convolution.cpp`

- 彩色特化，随同行或列输出验收　[`template <> pcl::PointXYZRGB pcl::filters::Convolution<pcl::PointXYZRGB, pcl::PointXYZRGB>::convolveOneRowDense(int i, int j)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/convolution.cpp#L43)
- 彩色特化，随同行或列输出验收　[`template <> pcl::PointXYZRGB pcl::filters::Convolution<pcl::PointXYZRGB, pcl::PointXYZRGB>::convolveOneRowNonDense(int i, int j)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/convolution.cpp#L83)
- 彩色特化，随同行或列输出验收　[`template <> pcl::RGB pcl::filters::Convolution<pcl::RGB, pcl::RGB>::convolveOneRowDense(int i, int j)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/convolution.cpp#L160)

### `filters::Convolution::convolveCols`

`filters/include/pcl/filters/impl/convolution.hpp`

- 代表函数　[`template <typename PointIn, typename PointOut> inline void pcl::filters::Convolution<PointIn, PointOut>::convolveCols (PointCloudOut& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L111)
- 单点核与类型分流　[`template <typename PointIn, typename PointOut> inline PointOut pcl::filters::Convolution<PointIn, PointOut>::convolveOneColDense (int i, int j)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L179)
- 单点核与类型分流　[`template <typename PointIn, typename PointOut> inline PointOut pcl::filters::Convolution<PointIn, PointOut>::convolveOneColNonDense (int i, int j)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L215)
- 单点核与类型分流　[`template<> inline pcl::RGB pcl::filters::Convolution<pcl::RGB, pcl::RGB>::convolveOneColNonDense (int i, int j)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L265)
- 边界策略主体　[`template <typename PointIn, typename PointOut> void pcl::filters::Convolution<PointIn, PointOut>::convolve_cols (PointCloudOut& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L417)
- 边界策略主体　[`template <typename PointIn, typename PointOut> void pcl::filters::Convolution<PointIn, PointOut>::convolve_cols_duplicate (PointCloudOut& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L463)
- 边界策略主体　[`template <typename PointIn, typename PointOut> void pcl::filters::Convolution<PointIn, PointOut>::convolve_cols_mirror (PointCloudOut& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L510)

`filters/src/convolution.cpp`

- 彩色特化，随同行或列输出验收　[`template <> pcl::PointXYZRGB pcl::filters::Convolution<pcl::PointXYZRGB, pcl::PointXYZRGB>::convolveOneColDense(int i, int j)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/convolution.cpp#L63)
- 彩色特化，随同行或列输出验收　[`template <> pcl::PointXYZRGB pcl::filters::Convolution<pcl::PointXYZRGB, pcl::PointXYZRGB>::convolveOneColNonDense(int i, int j)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/convolution.cpp#L122)
- 彩色特化，随同行或列输出验收　[`template <> pcl::RGB pcl::filters::Convolution<pcl::RGB, pcl::RGB>::convolveOneColDense(int i, int j)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/convolution.cpp#L177)

### `CovarianceSampling::initCompute`

`filters/include/pcl/filters/impl/covariance_sampling.hpp`

- 代表函数　[`template<typename PointT, typename PointNT> bool pcl::CovarianceSampling<PointT, PointNT>::initCompute ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/covariance_sampling.hpp#L49)

### `CovarianceSampling::computeCovarianceMatrix`

`filters/include/pcl/filters/impl/covariance_sampling.hpp`

- 代表函数　[`template<typename PointT, typename PointNT> bool pcl::CovarianceSampling<PointT, PointNT>::computeCovarianceMatrix (Eigen::Matrix<double, 6, 6> &covariance_matrix)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/covariance_sampling.hpp#L108)

### `CovarianceSampling::applyFilter`

`filters/include/pcl/filters/impl/covariance_sampling.hpp`

- 代表函数　[`template<typename PointT, typename PointNT> void pcl::CovarianceSampling<PointT, PointNT>::applyFilter (Indices &sampled_indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/covariance_sampling.hpp#L130)

### `CropBox<PointT>::applyFilter`

`filters/include/pcl/filters/impl/crop_box.hpp`

- 代表函数　[`template<typename PointT> void pcl::CropBox<PointT>::applyFilter (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/crop_box.hpp#L50)

### `CropHull::getHullCloudRange`

`filters/include/pcl/filters/impl/crop_hull.hpp`

- 代表函数　[`template<typename PointT> Eigen::Vector3f pcl::CropHull<PointT>::getHullCloudRange ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/crop_hull.hpp#L74)

### `CropHull::applyFilter3D`

`filters/include/pcl/filters/impl/crop_hull.hpp`

- 代表函数　[`template<typename PointT> void pcl::CropHull<PointT>::applyFilter3D (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/crop_hull.hpp#L133)

### `CropHull::isPointIn2DPolyWithVertIndices`

`filters/include/pcl/filters/impl/crop_hull.hpp`

- 代表函数　[`template<typename PointT> template<unsigned PlaneDim1, unsigned PlaneDim2> bool pcl::CropHull<PointT>::isPointIn2DPolyWithVertIndices ( const PointT& point, const Vertices& verts, const PointCloud& cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/crop_hull.hpp#L170)

### `FarthestPointSampling::applyFilter`

`filters/include/pcl/filters/impl/farthest_point_sampling.hpp`

- 代表函数　[`template<typename PointT> void pcl::FarthestPointSampling<PointT>::applyFilter (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/farthest_point_sampling.hpp#L20)

### `FastBilateralFilter::applyFilter`

`filters/include/pcl/filters/impl/fast_bilateral.hpp`

- 代表函数　[`template <typename PointT> void pcl::FastBilateralFilter<PointT>::applyFilter (PointCloud &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/fast_bilateral.hpp#L50)

### `FastBilateralFilterOMP::applyFilter`

`filters/include/pcl/filters/impl/fast_bilateral_omp.hpp`

- 代表函数　[`template <typename PointT> void pcl::FastBilateralFilterOMP<PointT>::applyFilter (PointCloud &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/fast_bilateral_omp.hpp#L61)

### `removeNaNFromPointCloud(cloud_in, cloud_out, index)`

`filters/include/pcl/filters/impl/filter.hpp`

- 代表函数　[`template <typename PointT> void pcl::removeNaNFromPointCloud (const pcl::PointCloud<PointT> &cloud_in, pcl::PointCloud<PointT> &cloud_out, Indices &index)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/filter.hpp#L45)

### `removeNaNNormalsFromPointCloud`

`filters/include/pcl/filters/impl/filter.hpp`

- 代表函数　[`template <typename PointT> void pcl::removeNaNNormalsFromPointCloud (const pcl::PointCloud<PointT> &cloud_in, pcl::PointCloud<PointT> &cloud_out, Indices &index)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/filter.hpp#L98)

### `removeNaNFromPointCloud(cloud_in, index)`

`filters/include/pcl/filters/impl/filter_indices.hpp`

- 代表函数　[`template <typename PointT> void pcl::removeNaNFromPointCloud (const pcl::PointCloud<PointT> &cloud_in, Indices &index)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/filter_indices.hpp#L44)

### `FrustumCulling::applyFilter`

`filters/include/pcl/filters/impl/frustum_culling.hpp`

- 代表函数　[`template <typename PointT> void pcl::FrustumCulling<PointT>::applyFilter (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/frustum_culling.hpp#L45)

### `GridMinimum::applyFilterIndices`

`filters/include/pcl/filters/impl/grid_minimum.hpp`

- 代表函数　[`template <typename PointT> void pcl::GridMinimum<PointT>::applyFilterIndices (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/grid_minimum.hpp#L80)

### `ModelOutlierRemoval::applyFilterIndices`

`filters/include/pcl/filters/impl/model_outlier_removal.hpp`

- 代表函数　[`template <typename PointT> void pcl::ModelOutlierRemoval<PointT>::applyFilterIndices (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/model_outlier_removal.hpp#L144)

`filters/include/pcl/filters/model_outlier_removal.h`

- 参数适配或转发入口　[`void pcl::ModelOutlierRemoval::applyFilter (Indices &indices) override`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/model_outlier_removal.h#L211)

### `PassThrough::applyFilterIndices`

`filters/include/pcl/filters/impl/passthrough.hpp`

- 代表函数　[`template <typename PointT> void pcl::PassThrough<PointT>::applyFilterIndices (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/passthrough.hpp#L46)

`filters/include/pcl/filters/passthrough.h`

- 参数适配或转发入口　[`void pcl::PassThrough::applyFilter (Indices &indices) override`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/passthrough.h#L173)

### `PlaneClipper3D::clipPointCloud3D`

`filters/include/pcl/filters/impl/plane_clipper3D.hpp`

- 同一输出的单点计算　[`template<typename PointT> bool pcl::PlaneClipper3D<PointT>::clipPoint3D (const PointT& point) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/plane_clipper3D.hpp#L70)
- 代表函数　[`template<typename PointT> void pcl::PlaneClipper3D<PointT>::clipPointCloud3D (const pcl::PointCloud<PointT>& cloud_in, Indices& clipped, const Indices& indices) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/plane_clipper3D.hpp#L174)

### `filters::Pyramid<PointT>::compute`

`filters/include/pcl/filters/impl/pyramid.hpp`

- 代表函数　[`template <typename PointT> void pcl::filters::Pyramid<PointT>::compute (std::vector<PointCloudPtr>& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/pyramid.hpp#L99)

### `RadiusOutlierRemoval::applyFilterIndices`

`filters/include/pcl/filters/impl/radius_outlier_removal.hpp`

- 代表函数　[`template <typename PointT> void pcl::RadiusOutlierRemoval<PointT>::applyFilterIndices (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/radius_outlier_removal.hpp#L48)

`filters/include/pcl/filters/radius_outlier_removal.h`

- 参数适配或转发入口　[`void pcl::RadiusOutlierRemoval::applyFilter (Indices &indices) override`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/radius_outlier_removal.h#L179)

### `SamplingSurfaceNormal::findXYZMaxMin`

`filters/include/pcl/filters/impl/sampling_surface_normal.hpp`

- 代表函数　[`template<typename PointT> void pcl::SamplingSurfaceNormal<PointT>::findXYZMaxMin (const PointCloud& cloud, Vector& max_vec, Vector& min_vec)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/sampling_surface_normal.hpp#L78)

### `SamplingSurfaceNormal::computeMeanAndCovarianceMatrix`

`filters/include/pcl/filters/impl/sampling_surface_normal.hpp`

- 代表函数　[`template <typename PointT> inline unsigned int pcl::SamplingSurfaceNormal<PointT>::computeMeanAndCovarianceMatrix (const pcl::PointCloud<PointT> &cloud, Eigen::Matrix3f &covariance_matrix, Eigen::Vector4f &centroid)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/sampling_surface_normal.hpp#L206)

### `ShadowPoints::applyFilter(PointCloud &output)`

`filters/include/pcl/filters/impl/shadowpoints.hpp`

- 代表函数　[`template<typename PointT, typename NormalT> void pcl::ShadowPoints<PointT, NormalT>::applyFilter (PointCloud &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/shadowpoints.hpp#L46)

### `ShadowPoints::applyFilter(Indices &indices)`

`filters/include/pcl/filters/impl/shadowpoints.hpp`

- 代表函数　[`template<typename PointT, typename NormalT> void pcl::ShadowPoints<PointT, NormalT>::applyFilter (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/shadowpoints.hpp#L85)

### `StatisticalOutlierRemoval::applyFilterIndices`

`filters/include/pcl/filters/impl/statistical_outlier_removal.hpp`

- 代表函数　[`template <typename PointT> void pcl::StatisticalOutlierRemoval<PointT>::applyFilterIndices (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/statistical_outlier_removal.hpp#L47)

`filters/include/pcl/filters/statistical_outlier_removal.h`

- 参数适配或转发入口　[`void pcl::StatisticalOutlierRemoval::applyFilter (Indices &indices) override`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/statistical_outlier_removal.h#L165)

### `getMinMax3D(PCLPointCloud2, XYZ)`

`filters/include/pcl/filters/impl/voxel_grid.hpp`

- 代表函数　[`template <typename T> void pcl::getMinMax3D (const pcl::PCLPointCloud2ConstPtr &cloud, int x_idx, int y_idx, int z_idx, Eigen::Matrix<T, 4, 1> &min_pt, Eigen::Matrix<T, 4, 1> &max_pt)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid.hpp#L50)

### `getMinMax3D(PCLPointCloud2, indices, XYZ)`

`filters/include/pcl/filters/impl/voxel_grid.hpp`

- 代表函数　[`template <typename T> void pcl::getMinMax3D (const pcl::PCLPointCloud2ConstPtr &cloud, const pcl::Indices &indices, int x_idx, int y_idx, int z_idx, Eigen::Matrix<T, 4, 1> &min_pt, Eigen::Matrix<T, 4, 1> &max_pt)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid.hpp#L130)

### `getMinMax3D(PCLPointCloud2, XYZ, distance_field_name)`

`filters/include/pcl/filters/impl/voxel_grid.hpp`

- 代表函数　[`template <typename T, typename D> void pcl::getMinMax3D (const pcl::PCLPointCloud2ConstPtr &cloud, int x_idx, int y_idx, int z_idx, const std::string &distance_field_name, D min_distance, D max_distance, Eigen::Matrix<T, 4, 1> &min_pt, Eigen::Matrix<T, 4, 1> &max_pt, bool limit_negative)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid.hpp#L209)

### `getMinMax3D(PCLPointCloud2, indices, XYZ, distance_field_name)`

`filters/include/pcl/filters/impl/voxel_grid.hpp`

- 代表函数　[`template <typename T, typename D> void pcl::getMinMax3D (const pcl::PCLPointCloud2ConstPtr &cloud, const pcl::Indices &indices, int x_idx, int y_idx, int z_idx, const std::string &distance_field_name, D min_distance, D max_distance, Eigen::Matrix<T, 4, 1> &min_pt, Eigen::Matrix<T, 4, 1> &max_pt, bool limit_negative)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid.hpp#L323)

### `getMinMax3D(PointT, distance_field_name)`

`filters/include/pcl/filters/impl/voxel_grid.hpp`

- 代表函数　[`template <typename PointT> void pcl::getMinMax3D (const typename pcl::PointCloud<PointT>::ConstPtr &cloud, const std::string &distance_field_name, float min_distance, float max_distance, Eigen::Vector4f &min_pt, Eigen::Vector4f &max_pt, bool limit_negative)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid.hpp#L431)

### `getMinMax3D(PointT, indices, distance_field_name)`

`filters/include/pcl/filters/impl/voxel_grid.hpp`

- 代表函数　[`template <typename PointT> void pcl::getMinMax3D (const typename pcl::PointCloud<PointT>::ConstPtr &cloud, const Indices &indices, const std::string &distance_field_name, float min_distance, float max_distance, Eigen::Vector4f &min_pt, Eigen::Vector4f &max_pt, bool limit_negative)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid.hpp#L512)

### `VoxelGrid::applyFilter(PointCloud &output)`

`filters/include/pcl/filters/impl/voxel_grid.hpp`

- 代表函数　[`template <typename PointT> void pcl::VoxelGrid<PointT>::applyFilter (PointCloud &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/voxel_grid.hpp#L596)

### `CropBox<pcl::PCLPointCloud2>::applyFilter`

`filters/src/crop_box.cpp`

- 代表函数　[`void pcl::CropBox<pcl::PCLPointCloud2>::applyFilter (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/crop_box.cpp#L98)

### `ExtractIndices<PCLPointCloud2>::applyFilter(消息)`

`filters/src/extract_indices.cpp`

- 代表函数　[`void pcl::ExtractIndices<pcl::PCLPointCloud2>::applyFilter (PCLPointCloud2 &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/extract_indices.cpp#L44)

### `PassThrough::applyFilter(PCLPointCloud2 &output)`

`filters/src/passthrough.cpp`

- 代表函数　[`void pcl::PassThrough<pcl::PCLPointCloud2>::applyFilter (PCLPointCloud2 &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/passthrough.cpp#L44)

### `PassThrough::applyFilter(Indices &indices)`

`filters/src/passthrough.cpp`

- 代表函数　[`void pcl::PassThrough<pcl::PCLPointCloud2>::applyFilter (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/passthrough.cpp#L276)

### `filters::Pyramid<pcl::PointXYZRGB>::compute`

`filters/src/pyramid.cpp`

- 代表函数　[`template <> inline void pcl::filters::Pyramid<pcl::PointXYZRGB>::compute( std::vector<Pyramid<pcl::PointXYZRGB>::PointCloudPtr>& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/pyramid.cpp#L47)

### `filters::Pyramid<pcl::PointXYZRGBA>::compute`

`filters/src/pyramid.cpp`

- 代表函数　[`template <> inline void pcl::filters::Pyramid<pcl::PointXYZRGBA>::compute( std::vector<Pyramid<pcl::PointXYZRGBA>::PointCloudPtr>& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/pyramid.cpp#L170)

### `filters::Pyramid<pcl::RGB>::compute`

`filters/src/pyramid.cpp`

- 代表函数　[`template <> inline void pcl::filters::Pyramid<pcl::RGB>::compute(std::vector<Pyramid<pcl::RGB>::PointCloudPtr>& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/pyramid.cpp#L305)

### `StatisticalOutlierRemoval::applyFilter(PCLPointCloud2 &output)`

`filters/src/statistical_outlier_removal.cpp`

- 代表函数　[`void pcl::StatisticalOutlierRemoval<pcl::PCLPointCloud2>::applyFilter (PCLPointCloud2 &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/statistical_outlier_removal.cpp#L45)

### `StatisticalOutlierRemoval::generateStatistics`

`filters/src/statistical_outlier_removal.cpp`

- 代表函数　[`void pcl::StatisticalOutlierRemoval<pcl::PCLPointCloud2>::generateStatistics (double& mean, double& variance, double& stddev, std::vector<float>& distances)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/statistical_outlier_removal.cpp#L185)

### `VoxelGrid::applyFilter(PCLPointCloud2 &output)`

`filters/src/voxel_grid.cpp`

- 代表函数　[`void pcl::VoxelGrid<pcl::PCLPointCloud2>::applyFilter (PCLPointCloud2 &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/voxel_grid.cpp#L51)

### `VoxelGridLabel::applyFilter`

`filters/src/voxel_grid_label.cpp`

- 代表函数　[`void pcl::VoxelGridLabel::applyFilter (PointCloud &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/voxel_grid_label.cpp#L45)
