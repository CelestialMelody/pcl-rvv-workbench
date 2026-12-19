# 推荐优化

本组共 19 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 推荐理由 |
| --- | --- | --- | --- |
| [`BilateralUpsampling::performProcessing`](analysis/surface.md#bilateralupsamplingperformprocessing) | [`surface/include/pcl/surface/impl/bilateral_upsampling.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/bilateral_upsampling.hpp#L87) | 并行读取窗口颜色距离并加权深度 | 邻域相对偏移固定，权重表可按颜色差聚集。 |
| [`GridProjection::scaleInputDataPoint`](analysis/surface.md#gridprojectionscaleinputdatapoint) | [`surface/include/pcl/surface/impl/grid_projection.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/grid_projection.hpp#L73) | 同步缩放点的三坐标 | 全云共用同一尺度，逐点读改写可跨点做。 |
| [`MarchingCubes::performReconstruction(点云与面表)`](analysis/active-cells.md#marchingcubesperformreconstruction点云与面表) | [`surface/include/pcl/surface/impl/marching_cubes.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/marching_cubes.hpp#L217) | 沿 z 连续方向筛除含 NaN 或没有交边的单元 | voxelizeData 后网格固定，八角来自相邻行的连续段，可在创建临时叶数组和插值之前生成活动掩码。 |
| [`MarchingCubesRBF::voxelizeData`](analysis/surface.md#marchingcubesrbfvoxelizedata) | [`surface/include/pcl/surface/impl/marching_cubes_rbf.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/marching_cubes_rbf.hpp#L49) | 批算径向基核矩阵和逐体素核加权和 | 同一点参与一整行距离，求解后各体素独立复用系数。 |
| [`MLSResult::computeMLSSurface`](analysis/surface.md#mlsresultcomputemlssurface) | [`surface/include/pcl/surface/impl/mls.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/mls.hpp#L688) | 批量计算邻点局部坐标、权重输入与多项式列 | 局部坐标轴固定后每个邻点能独立展开相同次数的幂。 |
| [`SurfelSmoothing::extractSalientFeaturesBetweenScales`](analysis/surface.md#surfelsmoothingextractsalientfeaturesbetweenscales) | [`surface/include/pcl/surface/impl/surfel_smoothing.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/surfel_smoothing.hpp#L271) | 对齐两层对应点求差并与法向点乘 | 邻居查询之前存在一遍覆盖整云的差值计算。 |
| [`EarClipping::area`](analysis/surface.md#earclippingarea) | [`surface/src/ear_clipping.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/ear_clipping.cpp#L114) | 批量归约相邻顶点叉积 | 顶点序列确定后只需相邻错位加载。 |
| [`on_nurbs::FittingSurfaceIM::computeMean`](analysis/nurbs.md#on_nurbsfittingsurfaceimcomputemean) | [`surface/src/on_nurbs/fitting_surface_im.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/fitting_surface_im.cpp#L48) | 对样本坐标或像素索引并行累计均值、方差或边界 | 多轴归约可共用输入，尺度在一次扫描中固定。 |
| [`on_nurbs::FittingSurfaceIM::computeIndexBoundingBox`](analysis/nurbs.md#on_nurbsfittingsurfaceimcomputeindexboundingbox) | [`surface/src/on_nurbs/fitting_surface_im.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/fitting_surface_im.cpp#L76) | 对样本坐标或像素索引并行累计均值、方差或边界 | 多轴归约可共用输入，尺度在一次扫描中固定。 |
| [`on_nurbs::NurbsTools::getClosestPoint(Vector2d)`](analysis/nurbs.md#on_nurbsnurbstoolsgetclosestpointvector2d) | [`surface/src/on_nurbs/nurbs_tools.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L89) | 批量计算平方距离并选取最近或方向匹配点 | 查询与方向在一次全表搜索中固定。 |
| [`on_nurbs::NurbsTools::getClosestPoint(Vector3d)`](analysis/nurbs.md#on_nurbsnurbstoolsgetclosestpointvector3d) | [`surface/src/on_nurbs/nurbs_tools.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L109) | 批量计算平方距离并选取最近或方向匹配点 | 查询与方向在一次全表搜索中固定。 |
| [`on_nurbs::NurbsTools::getClosestPoint(Vector2d, dir)`](analysis/nurbs.md#on_nurbsnurbstoolsgetclosestpointvector2d-dir) | [`surface/src/on_nurbs/nurbs_tools.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L129) | 批量计算平方距离并选取最近或方向匹配点 | 查询与方向在一次全表搜索中固定。 |
| [`on_nurbs::NurbsTools::computeMean(const vector_vec3d &data)`](analysis/nurbs.md#on_nurbsnurbstoolscomputemeanconst-vector_vec3d-data) | [`surface/src/on_nurbs/nurbs_tools.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L166) | 对样本坐标或像素索引并行累计均值、方差或边界 | 多轴归约可共用输入，尺度在一次扫描中固定。 |
| [`on_nurbs::NurbsTools::computeMean(const vector_vec2d &data)`](analysis/nurbs.md#on_nurbsnurbstoolscomputemeanconst-vector_vec2d-data) | [`surface/src/on_nurbs/nurbs_tools.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L180) | 对样本坐标或像素索引并行累计均值、方差或边界 | 多轴归约可共用输入，尺度在一次扫描中固定。 |
| [`on_nurbs::NurbsTools::computeVariance(const Eigen::Vector3d &mean, const vector_vec3d &data)`](analysis/nurbs.md#on_nurbsnurbstoolscomputevarianceconst-eigenvector3d-mean-const-vector_vec3d-data) | [`surface/src/on_nurbs/nurbs_tools.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L194) | 对样本坐标或像素索引并行累计均值、方差或边界 | 多轴归约可共用输入，尺度在一次扫描中固定。 |
| [`on_nurbs::NurbsTools::computeVariance(const Eigen::Vector2d &mean, const vector_vec2d &data)`](analysis/nurbs.md#on_nurbsnurbstoolscomputevarianceconst-eigenvector2d-mean-const-vector_vec2d-data) | [`surface/src/on_nurbs/nurbs_tools.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L211) | 对样本坐标或像素索引并行累计均值、方差或边界 | 多轴归约可共用输入，尺度在一次扫描中固定。 |
| [`on_nurbs::NurbsTools::pca(vector_vec3d)`](analysis/nurbs.md#on_nurbsnurbstoolspcavector_vec3d) | [`surface/src/on_nurbs/nurbs_tools.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L297) | 批量去中心并直接形成散布矩阵贡献 | 点列去中心后可直接形成散布贡献，保留相同精度与特征分解路径。 |
| [`on_nurbs::NurbsTools::pca(vector_vec2d)`](analysis/nurbs.md#on_nurbsnurbstoolspcavector_vec2d) | [`surface/src/on_nurbs/nurbs_tools.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L335) | 批量去中心并直接形成散布矩阵贡献 | 点列去中心后可直接形成散布贡献，保留相同精度与特征分解路径。 |
| [`on_nurbs::SequentialFitter::PCL2ON`](analysis/nurbs.md#on_nurbssequentialfitterpcl2on) | [`surface/src/on_nurbs/sequential_fitter.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/sequential_fitter.cpp#L605) | 按索引剔除 NaN 并转换为双精度向量 | 坐标有限条件与扩宽可以共用读取和压缩顺序。 |

## 定义归属

### `BilateralUpsampling::performProcessing`

`surface/include/pcl/surface/impl/bilateral_upsampling.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT> void pcl::BilateralUpsampling<PointInT, PointOutT>::performProcessing (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/bilateral_upsampling.hpp#L87)

### `GridProjection::scaleInputDataPoint`

`surface/include/pcl/surface/impl/grid_projection.hpp`

- 代表函数　[`template <typename PointNT> void pcl::GridProjection<PointNT>::scaleInputDataPoint (double scale_factor)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/grid_projection.hpp#L73)

### `MarchingCubes::performReconstruction(点云与面表)`

`surface/include/pcl/surface/impl/marching_cubes.hpp`

- 网格入口转发并转换输出点云　[`template <typename PointNT> void pcl::MarchingCubes<PointNT>::performReconstruction (pcl::PolygonMesh &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/marching_cubes.hpp#L205)
- 代表函数　[`template <typename PointNT> void pcl::MarchingCubes<PointNT>::performReconstruction (pcl::PointCloud<PointNT> &points, std::vector<pcl::Vertices> &polygons)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/marching_cubes.hpp#L217)

### `MarchingCubesRBF::voxelizeData`

`surface/include/pcl/surface/impl/marching_cubes_rbf.hpp`

- 代表函数　[`template <typename PointNT> void pcl::MarchingCubesRBF<PointNT>::voxelizeData ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/marching_cubes_rbf.hpp#L49)

### `MLSResult::computeMLSSurface`

`surface/include/pcl/surface/impl/mls.hpp`

- 代表函数　[`template <typename PointT> void pcl::MLSResult::computeMLSSurface (const pcl::PointCloud<PointT> &cloud, pcl::index_t index, const pcl::Indices &nn_indices, double search_radius, int polynomial_order, std::function<double(const double)> weight_func)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/mls.hpp#L688)

### `SurfelSmoothing::extractSalientFeaturesBetweenScales`

`surface/include/pcl/surface/impl/surfel_smoothing.hpp`

- 代表函数　[`template <typename PointT, typename PointNT> void pcl::SurfelSmoothing<PointT, PointNT>::extractSalientFeaturesBetweenScales (PointCloudInPtr &cloud2, NormalCloudPtr &cloud2_normals, pcl::IndicesPtr &output_features)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/surfel_smoothing.hpp#L271)

### `EarClipping::area`

`surface/src/ear_clipping.cpp`

- 代表函数　[`float pcl::EarClipping::area (const Indices& vertices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/ear_clipping.cpp#L114)

### `on_nurbs::FittingSurfaceIM::computeMean`

`surface/src/on_nurbs/fitting_surface_im.cpp`

- 代表函数　[`pcl::PointXYZRGB pcl::on_nurbs::FittingSurfaceIM::computeMean () const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/fitting_surface_im.cpp#L48)

### `on_nurbs::FittingSurfaceIM::computeIndexBoundingBox`

`surface/src/on_nurbs/fitting_surface_im.cpp`

- 代表函数　[`Eigen::Vector4d pcl::on_nurbs::FittingSurfaceIM::computeIndexBoundingBox (pcl::PointCloud<pcl::PointXYZRGB>::Ptr cloud, const std::vector<int> &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/fitting_surface_im.cpp#L76)

### `on_nurbs::NurbsTools::getClosestPoint(Vector2d)`

`surface/src/on_nurbs/nurbs_tools.cpp`

- 代表函数　[`unsigned pcl::on_nurbs::NurbsTools::getClosestPoint (const Eigen::Vector2d &p, const vector_vec2d &data)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L89)

### `on_nurbs::NurbsTools::getClosestPoint(Vector3d)`

`surface/src/on_nurbs/nurbs_tools.cpp`

- 代表函数　[`unsigned pcl::on_nurbs::NurbsTools::getClosestPoint (const Eigen::Vector3d &p, const vector_vec3d &data)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L109)

### `on_nurbs::NurbsTools::getClosestPoint(Vector2d, dir)`

`surface/src/on_nurbs/nurbs_tools.cpp`

- 代表函数　[`unsigned pcl::on_nurbs::NurbsTools::getClosestPoint (const Eigen::Vector2d &p, const Eigen::Vector2d &dir, const vector_vec2d &data, unsigned &idxcp)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L129)

### `on_nurbs::NurbsTools::computeMean(const vector_vec3d &data)`

`surface/src/on_nurbs/nurbs_tools.cpp`

- 代表函数　[`Eigen::Vector3d pcl::on_nurbs::NurbsTools::computeMean (const vector_vec3d &data)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L166)

### `on_nurbs::NurbsTools::computeMean(const vector_vec2d &data)`

`surface/src/on_nurbs/nurbs_tools.cpp`

- 代表函数　[`Eigen::Vector2d pcl::on_nurbs::NurbsTools::computeMean (const vector_vec2d &data)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L180)

### `on_nurbs::NurbsTools::computeVariance(const Eigen::Vector3d &mean, const vector_vec3d &data)`

`surface/src/on_nurbs/nurbs_tools.cpp`

- 代表函数　[`Eigen::Vector3d pcl::on_nurbs::NurbsTools::computeVariance (const Eigen::Vector3d &mean, const vector_vec3d &data)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L194)

### `on_nurbs::NurbsTools::computeVariance(const Eigen::Vector2d &mean, const vector_vec2d &data)`

`surface/src/on_nurbs/nurbs_tools.cpp`

- 代表函数　[`Eigen::Vector2d pcl::on_nurbs::NurbsTools::computeVariance (const Eigen::Vector2d &mean, const vector_vec2d &data)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L211)

### `on_nurbs::NurbsTools::pca(vector_vec3d)`

`surface/src/on_nurbs/nurbs_tools.cpp`

- 代表函数　[`void pcl::on_nurbs::NurbsTools::pca (const vector_vec3d &data, Eigen::Vector3d &mean, Eigen::Matrix3d &eigenvectors, Eigen::Vector3d &eigenvalues)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L297)

### `on_nurbs::NurbsTools::pca(vector_vec2d)`

`surface/src/on_nurbs/nurbs_tools.cpp`

- 代表函数　[`void pcl::on_nurbs::NurbsTools::pca (const vector_vec2d &data, Eigen::Vector2d &mean, Eigen::Matrix2d &eigenvectors, Eigen::Vector2d &eigenvalues)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L335)

### `on_nurbs::SequentialFitter::PCL2ON`

`surface/src/on_nurbs/sequential_fitter.cpp`

- 代表函数　[`unsigned pcl::on_nurbs::SequentialFitter::PCL2ON (pcl::PointCloud<pcl::PointXYZRGB>::Ptr &pcl_cloud, const pcl::Indices &indices, vector_vec3d &on_cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/sequential_fitter.cpp#L605)
