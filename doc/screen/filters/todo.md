# RVV 优化待办

[模块总览](report.md) · [推荐清单](recommended.md)

先核实共用计算，再按验证难度安排独立入口，同一行覆盖分析节的全部推荐角度。

| 顺序 | 代表函数 | 排序依据与依赖 | 状态 | 完成说明 |
| --- | --- | --- | --- | --- |
| 1 | [`PlaneClipper3D::clipPointCloud3D`](analysis/clip.md#planeclipper3dclippointcloud3d) | 输入与输出可单独构造，先验证批量计算点与平面法向点积 | 已完成 | 整云和显式索引子集 RVV 已接入，保序追加、平面边界、别名以及派生类虚调用均已验证。[报告](../../topic/filters/plane-clipper3d/clip-point-cloud3d/report.md) · [字段](../../topic/common/rvv-point-kernel/report.md) |
| 2 | [`FarthestPointSampling::applyFilter`](analysis/sampling.md#farthestpointsamplingapplyfilter) | 输入与输出可单独构造，先验证每轮更新最小距离、定位最远点并整理余项 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 3 | [`CovarianceSampling::initCompute`](analysis/sampling.md#covariancesamplinginitcompute) | 多个路径共用，先建立逐项对照 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 4 | [`CovarianceSampling::computeCovarianceMatrix`](analysis/sampling.md#covariancesamplingcomputecovariancematrix) | 先核对[`CovarianceSampling::initCompute`](analysis/sampling.md#covariancesamplinginitcompute)，再量本层增量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 5 | [`StatisticalOutlierRemoval::generateStatistics`](analysis/neighbors.md#statisticaloutlierremovalgeneratestatistics) | 多个路径共用，先建立逐项对照 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 6 | [`BoxClipper3D::clipPointCloud3D`](analysis/clip.md#boxclipper3dclippointcloud3d) | 可独立检查批量变换齐次坐标并比较单位盒 | 待安排 |  |
| 7 | [`filters::Convolution::convolveRows`](analysis/convolution.md#filtersconvolutionconvolverows) | 可独立检查对相邻输出广播同一核系数并保序累加 | 待安排 |  |
| 8 | [`filters::Convolution::convolveCols`](analysis/convolution.md#filtersconvolutionconvolvecols) | 可独立检查对相邻输出广播同一核系数并保序累加 | 待安排 |  |
| 9 | [`CropBox<PointT>::applyFilter`](analysis/clip.md#cropboxpointtapplyfilter) | 可独立检查依次应用可选变换、平移与旋转后批量判盒 | 待安排 |  |
| 10 | [`FastBilateralFilter::applyFilter`](analysis/image.md#fastbilateralfilterapplyfilter) | 可独立检查批量求深度范围、替换无效值并平滑小网格 | 待安排 |  |
| 11 | [`FastBilateralFilterOMP::applyFilter`](analysis/image.md#fastbilateralfilterompapplyfilter) | 可独立检查批量求深度范围、替换无效值并平滑小网格 | 待安排 |  |
| 12 | [`removeNaNFromPointCloud(cloud_in, cloud_out, index)`](analysis/clip.md#removenanfrompointcloudcloud_in-cloud_out-index) | 可独立检查同时检验三分量有限性并紧凑写点或下标 | 待安排 |  |
| 13 | [`removeNaNNormalsFromPointCloud`](analysis/clip.md#removenannormalsfrompointcloud) | 可独立检查同时检验三分量有限性并紧凑写点或下标 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 14 | [`removeNaNFromPointCloud(cloud_in, index)`](analysis/clip.md#removenanfrompointcloudcloud_in-index) | 可独立检查同时检验三分量有限性并紧凑写点或下标 | 待安排 |  |
| 15 | [`FrustumCulling::applyFilter`](analysis/clip.md#frustumcullingapplyfilter) | 可独立检查一批点同步计算视锥各平面关系 | 待安排 |  |
| 16 | [`ModelOutlierRemoval::applyFilterIndices`](analysis/clip.md#modeloutlierremovalapplyfilterindices) | 可独立检查批检坐标有限性并稳定收集下标 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 17 | [`PassThrough::applyFilterIndices`](analysis/clip.md#passthroughapplyfilterindices) | 可独立检查按字段偏移批量判断有效性和通过区间 | 待安排 |  |
| 18 | [`filters::Pyramid<PointT>::compute`](analysis/image.md#filterspyramidpointtcompute) | 可独立检查跨降采样中心累计窗口权重和通道值 | 待安排 |  |
| 19 | [`RadiusOutlierRemoval::applyFilterIndices`](analysis/neighbors.md#radiusoutlierremovalapplyfilterindices) | 可独立检查分块读取 to_keep 并压缩两组原下标 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 20 | [`SamplingSurfaceNormal::findXYZMaxMin`](analysis/sampling.md#samplingsurfacenormalfindxyzmaxmin) | 可独立检查对分区点成批求界或一二阶统计 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 21 | [`SamplingSurfaceNormal::computeMeanAndCovarianceMatrix`](analysis/sampling.md#samplingsurfacenormalcomputemeanandcovariancematrix) | 可独立检查对分区点成批求界或一二阶统计 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 22 | [`ShadowPoints::applyFilter(PointCloud &output)`](analysis/clip.md#shadowpointsapplyfilterpointcloud-output) | 可独立检查成批计算点与法线点积并按阈值分流 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 23 | [`ShadowPoints::applyFilter(Indices &indices)`](analysis/clip.md#shadowpointsapplyfilterindices-indices) | 可独立检查成批计算点与法线点积并按阈值分流 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 24 | [`StatisticalOutlierRemoval::applyFilterIndices`](analysis/neighbors.md#statisticaloutlierremovalapplyfilterindices) | 可独立检查批量开方邻距、归约统计并二次筛选 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 25 | [`getMinMax3D(PCLPointCloud2, XYZ)`](analysis/bounds.md#getminmax3dpclpointcloud2-xyz) | 可独立检查按点步长抽取 XYZ 后并行求界 | 待安排 |  |
| 26 | [`getMinMax3D(PCLPointCloud2, indices, XYZ)`](analysis/bounds.md#getminmax3dpclpointcloud2-indices-xyz) | 可独立检查按点步长抽取 XYZ 后并行求界 | 待安排 |  |
| 27 | [`getMinMax3D(PCLPointCloud2, XYZ, distance_field_name)`](analysis/bounds.md#getminmax3dpclpointcloud2-xyz-distance_field_name) | 可独立检查先按距离字段掩码筛选再归约坐标边界 | 待安排 |  |
| 28 | [`getMinMax3D(PCLPointCloud2, indices, XYZ, distance_field_name)`](analysis/bounds.md#getminmax3dpclpointcloud2-indices-xyz-distance_field_name) | 可独立检查先按距离字段掩码筛选再归约坐标边界 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 29 | [`getMinMax3D(PointT, distance_field_name)`](analysis/bounds.md#getminmax3dpointt-distance_field_name) | 可独立检查先按距离字段掩码筛选再归约坐标边界 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 30 | [`getMinMax3D(PointT, indices, distance_field_name)`](analysis/bounds.md#getminmax3dpointt-indices-distance_field_name) | 可独立检查先按距离字段掩码筛选再归约坐标边界 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 31 | [`VoxelGrid::applyFilter(PointCloud &output)`](analysis/sampling.md#voxelgridapplyfilterpointcloud-output) | 可独立检查批量过滤并量化坐标生成网格键与原下标 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 32 | [`CropBox<pcl::PCLPointCloud2>::applyFilter`](analysis/clip.md#cropboxpclpclpointcloud2applyfilter) | 可独立检查依次应用可选变换、平移与旋转后批量判盒 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 33 | [`PassThrough::applyFilter(PCLPointCloud2 &output)`](analysis/clip.md#passthroughapplyfilterpclpointcloud2-output) | 可独立检查按字段偏移批量判断有效性和通过区间 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 34 | [`PassThrough::applyFilter(Indices &indices)`](analysis/clip.md#passthroughapplyfilterindices-indices) | 可独立检查按字段阈值筛出保留和移除下标 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 35 | [`filters::Pyramid<pcl::PointXYZRGB>::compute`](analysis/image.md#filterspyramidpclpointxyzrgbcompute) | 可独立检查跨降采样中心累计窗口权重和通道值 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 36 | [`filters::Pyramid<pcl::PointXYZRGBA>::compute`](analysis/image.md#filterspyramidpclpointxyzrgbacompute) | 可独立检查跨降采样中心累计窗口权重和通道值 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 37 | [`filters::Pyramid<pcl::RGB>::compute`](analysis/image.md#filterspyramidpclrgbcompute) | 可独立检查跨降采样中心累计窗口权重和通道值 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 38 | [`StatisticalOutlierRemoval::applyFilter(PCLPointCloud2 &output)`](analysis/neighbors.md#statisticaloutlierremovalapplyfilterpclpointcloud2-output) | 先核对[`StatisticalOutlierRemoval::generateStatistics`](analysis/neighbors.md#statisticaloutlierremovalgeneratestatistics)，再量本层增量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 39 | [`VoxelGrid::applyFilter(PCLPointCloud2 &output)`](analysis/sampling.md#voxelgridapplyfilterpclpointcloud2-output) | 可独立检查批量过滤并量化坐标生成网格键与原下标 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 40 | [`VoxelGridLabel::applyFilter`](analysis/sampling.md#voxelgridlabelapplyfilter) | 可独立检查批量过滤并量化坐标生成网格键与原下标 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 41 | [`CovarianceSampling::applyFilter`](analysis/sampling.md#covariancesamplingapplyfilter) | 先核对[`CovarianceSampling::computeCovarianceMatrix`](analysis/sampling.md#covariancesamplingcomputecovariancematrix)，再量本层增量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 42 | [`CropHull::getHullCloudRange`](analysis/clip.md#crophullgethullcloudrange) | 可独立检查按多边形索引聚集顶点求三轴跨度 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 43 | [`CropHull::applyFilter3D`](analysis/clip.md#crophullapplyfilter3d) | 可独立检查同时检验一条射线与多个三角形的交点 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 44 | [`CropHull::isPointIn2DPolyWithVertIndices`](analysis/clip.md#crophullispointin2dpolywithvertindices) | 可独立检查批量判定射线交边再求奇偶 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 45 | [`GridMinimum::applyFilterIndices`](analysis/sampling.md#gridminimumapplyfilterindices) | 可独立检查批量过滤并量化坐标生成网格键与原下标 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 46 | [`ExtractIndices<PCLPointCloud2>::applyFilter(消息)`](analysis/complement.md#extractindicespclpointcloud2applyfilter消息) | 可独立检查按点步距批量聚集固定长度记录 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
