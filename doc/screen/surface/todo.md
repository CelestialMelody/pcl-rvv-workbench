# RVV 优化待办

[模块总览](report.md) · [推荐清单](recommended.md)

先核实共用计算，再按验证难度安排独立入口，同一行覆盖分析节的全部推荐角度。

| 顺序 | 代表函数 | 排序依据与依赖 | 状态 | 完成说明 |
| --- | --- | --- | --- | --- |
| 1 | [`BilateralUpsampling::performProcessing`](analysis/surface.md#bilateralupsamplingperformprocessing) | 可独立检查并行读取窗口颜色距离并加权深度 | 待安排 |  |
| 2 | [`MarchingCubesRBF::voxelizeData`](analysis/surface.md#marchingcubesrbfvoxelizedata) | 可独立检查批算径向基核矩阵和逐体素核加权和 | 待安排 |  |
| 3 | [`MLSResult::computeMLSSurface`](analysis/surface.md#mlsresultcomputemlssurface) | 先核对[`computeCovarianceMatrix(cloud, indices, centroid)`](../common/analysis/statistics.md#computecovariancematrixcloud-indices-centroid)，再量本层增量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 4 | [`EarClipping::area`](analysis/surface.md#earclippingarea) | 可独立检查批量归约相邻顶点叉积 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 5 | [`on_nurbs::FittingSurfaceIM::computeMean`](analysis/nurbs.md#on_nurbsfittingsurfaceimcomputemean) | 可独立检查对样本坐标或像素索引并行累计均值、方差或边界 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 6 | [`on_nurbs::FittingSurfaceIM::computeIndexBoundingBox`](analysis/nurbs.md#on_nurbsfittingsurfaceimcomputeindexboundingbox) | 可独立检查对样本坐标或像素索引并行累计均值、方差或边界 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 7 | [`on_nurbs::NurbsTools::getClosestPoint(Vector2d)`](analysis/nurbs.md#on_nurbsnurbstoolsgetclosestpointvector2d) | 可独立检查批量计算平方距离并选取最近或方向匹配点 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 8 | [`on_nurbs::NurbsTools::getClosestPoint(Vector3d)`](analysis/nurbs.md#on_nurbsnurbstoolsgetclosestpointvector3d) | 可独立检查批量计算平方距离并选取最近或方向匹配点 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 9 | [`on_nurbs::NurbsTools::getClosestPoint(Vector2d, dir)`](analysis/nurbs.md#on_nurbsnurbstoolsgetclosestpointvector2d-dir) | 可独立检查批量计算平方距离并选取最近或方向匹配点 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 10 | [`on_nurbs::NurbsTools::computeMean(const vector_vec3d &data)`](analysis/nurbs.md#on_nurbsnurbstoolscomputemeanconst-vector_vec3d-data) | 可独立检查对样本坐标或像素索引并行累计均值、方差或边界 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 11 | [`on_nurbs::NurbsTools::computeMean(const vector_vec2d &data)`](analysis/nurbs.md#on_nurbsnurbstoolscomputemeanconst-vector_vec2d-data) | 可独立检查对样本坐标或像素索引并行累计均值、方差或边界 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 12 | [`on_nurbs::NurbsTools::computeVariance(const Eigen::Vector3d &mean, const vector_vec3d &data)`](analysis/nurbs.md#on_nurbsnurbstoolscomputevarianceconst-eigenvector3d-mean-const-vector_vec3d-data) | 可独立检查对样本坐标或像素索引并行累计均值、方差或边界 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 13 | [`on_nurbs::NurbsTools::computeVariance(const Eigen::Vector2d &mean, const vector_vec2d &data)`](analysis/nurbs.md#on_nurbsnurbstoolscomputevarianceconst-eigenvector2d-mean-const-vector_vec2d-data) | 可独立检查对样本坐标或像素索引并行累计均值、方差或边界 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 14 | [`GridProjection::scaleInputDataPoint`](analysis/surface.md#gridprojectionscaleinputdatapoint) | 可独立检查同步缩放点的三坐标 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 15 | [`SurfelSmoothing::extractSalientFeaturesBetweenScales`](analysis/surface.md#surfelsmoothingextractsalientfeaturesbetweenscales) | 可独立检查对齐两层对应点求差并与法向点乘 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 16 | [`on_nurbs::NurbsTools::pca(vector_vec3d)`](analysis/nurbs.md#on_nurbsnurbstoolspcavector_vec3d) | 可独立检查批量去中心并直接形成散布矩阵贡献 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 17 | [`on_nurbs::NurbsTools::pca(vector_vec2d)`](analysis/nurbs.md#on_nurbsnurbstoolspcavector_vec2d) | 可独立检查批量去中心并直接形成散布矩阵贡献 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 18 | [`on_nurbs::SequentialFitter::PCL2ON`](analysis/nurbs.md#on_nurbssequentialfitterpcl2on) | 可独立检查按索引剔除 NaN 并转换为双精度向量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 19 | [`MarchingCubes::performReconstruction(点云与面表)`](analysis/active-cells.md#marchingcubesperformreconstruction点云与面表) | 可独立检查沿 z 连续方向筛除含 NaN 或没有交边的单元 | 待安排 |  |
