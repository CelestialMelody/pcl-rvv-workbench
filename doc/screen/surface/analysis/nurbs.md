# NURBS 拟合的样本统计

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

可选 on_nurbs 路径中，先对已提取的数据向量合批，OpenNURBS 的内部求值不改。

对照二维与三维、空输入、并列最小值、退化协方差和方向。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `on_nurbs::FittingSurfaceIM::computeMean`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/fitting_surface_im.cpp#L48) · 推荐优化

多轴归约可共用输入，尺度在一次扫描中固定。

源码中的遍历范围为 `m_indices`。

**批量操作**　对样本坐标或像素索引并行累计均值、方差或边界。

**验收**　按原位置乘以样本数倒数，核对有效项与行列端点。

## `on_nurbs::FittingSurfaceIM::computeIndexBoundingBox`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/fitting_surface_im.cpp#L76) · 推荐优化

多轴归约可共用输入，尺度在一次扫描中固定。

源码中的遍历范围为 `indices`。

**批量操作**　对样本坐标或像素索引并行累计均值、方差或边界。

**验收**　按原位置乘以样本数倒数，核对有效项与行列端点。

## `on_nurbs::NurbsTools::getClosestPoint(Vector2d)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L89) · 推荐优化

查询与方向在一次全表搜索中固定。

源码中的遍历范围为 `i < data.size()`。

**批量操作**　批量计算平方距离并选取最近或方向匹配点。

**验收**　首个零距离按原逻辑提前返回，方向版本还需维护最近下标。

## `on_nurbs::NurbsTools::getClosestPoint(Vector3d)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L109) · 推荐优化

查询与方向在一次全表搜索中固定。

源码中的遍历范围为 `i < data.size()`。

**批量操作**　批量计算平方距离并选取最近或方向匹配点。

**验收**　首个零距离按原逻辑提前返回，方向版本还需维护最近下标。

## `on_nurbs::NurbsTools::getClosestPoint(Vector2d, dir)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L129) · 推荐优化

查询与方向在一次全表搜索中固定。

源码中的遍历范围为 `i < data.size()`。

**批量操作**　批量计算平方距离并选取最近或方向匹配点。

**验收**　首个零距离按原逻辑提前返回，方向版本还需维护最近下标。

## `on_nurbs::NurbsTools::computeMean(const vector_vec3d &data)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L166) · 推荐优化

多轴归约可共用输入，尺度在一次扫描中固定。

源码中的遍历范围为 `i < s`。

**批量操作**　对样本坐标或像素索引并行累计均值、方差或边界。

**验收**　按原位置乘以样本数倒数，核对有效项与行列端点。

## `on_nurbs::NurbsTools::computeMean(const vector_vec2d &data)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L180) · 推荐优化

多轴归约可共用输入，尺度在一次扫描中固定。

源码中的遍历范围为 `i < s`。

**批量操作**　对样本坐标或像素索引并行累计均值、方差或边界。

**验收**　按原位置乘以样本数倒数，核对有效项与行列端点。

## `on_nurbs::NurbsTools::computeVariance(const Eigen::Vector3d &mean, const vector_vec3d &data)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L194) · 推荐优化

多轴归约可共用输入，尺度在一次扫描中固定。

源码中的遍历范围为 `i < s`。

**批量操作**　对样本坐标或像素索引并行累计均值、方差或边界。

**验收**　按原位置乘以样本数倒数，核对有效项与行列端点。

## `on_nurbs::NurbsTools::computeVariance(const Eigen::Vector2d &mean, const vector_vec2d &data)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L211) · 推荐优化

多轴归约可共用输入，尺度在一次扫描中固定。

源码中的遍历范围为 `i < s`。

**批量操作**　对样本坐标或像素索引并行累计均值、方差或边界。

**验收**　按原位置乘以样本数倒数，核对有效项与行列端点。

## `on_nurbs::NurbsTools::computeBoundingBox(ON_NurbsCurve)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L228) · 暂缓优化

控制点由外部 GetCV 逐个提供，直接访问的等价性待核。

源码中的遍历范围为 `i < nurbs.CVCount()`。

**批量操作**　批量读取控制点并求坐标边界。

**复筛**　核实有理曲面和各步长下是否有等价的分块坐标读取路径。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `on_nurbs::NurbsTools::computeBoundingBox(ON_NurbsSurface)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L256) · 暂缓优化

控制点由外部 GetCV 逐个提供，直接访问的等价性待核。

源码中的主要遍历范围为 `i < nurbs.CVCount(0)`、`j < nurbs.CVCount(1)`。

**批量操作**　批量读取控制点并求坐标边界。

**复筛**　核实有理曲面和各步长下是否有等价的分块坐标读取路径。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `on_nurbs::NurbsTools::pca(vector_vec3d)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L297) · 推荐优化

点列去中心后可直接形成散布贡献，保留相同精度与特征分解路径。

源码中的主要遍历范围为 `i < s`、`i < 3`。

**批量操作**　批量去中心并直接形成散布矩阵贡献。

**相关计算**　[`on_nurbs::NurbsTools::computeMean(const vector_vec3d &data)`](nurbs.md#on_nurbsnurbstoolscomputemeanconst-vector_vec3d-data)。

**验收**　先保留原矩阵验证，融合后单查特征值排序、轴符号和重根。

## `on_nurbs::NurbsTools::pca(vector_vec2d)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L335) · 推荐优化

点列去中心后可直接形成散布贡献，保留相同精度与特征分解路径。

源码中的主要遍历范围为 `i < s`、`i < 2`。

**批量操作**　批量去中心并直接形成散布矩阵贡献。

**相关计算**　[`on_nurbs::NurbsTools::computeMean(const vector_vec2d &data)`](nurbs.md#on_nurbsnurbstoolscomputemeanconst-vector_vec2d-data)。

**验收**　先保留原矩阵验证，融合后单查特征值排序、轴符号和重根。

## `on_nurbs::SequentialFitter::PCL2ON`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/sequential_fitter.cpp#L605) · 推荐优化

坐标有限条件与扩宽可以共用读取和压缩顺序。

源码中的遍历范围为 `indices`。

**批量操作**　按索引剔除 NaN 并转换为双精度向量。

**验收**　按原 isnan 判断，不擅自剔除无穷。

## 本页定义

`surface/src/on_nurbs/fitting_surface_im.cpp`

- [`pcl::PointXYZRGB pcl::on_nurbs::FittingSurfaceIM::computeMean () const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/fitting_surface_im.cpp#L48)，代表函数。
- [`Eigen::Vector4d pcl::on_nurbs::FittingSurfaceIM::computeIndexBoundingBox (pcl::PointCloud<pcl::PointXYZRGB>::Ptr cloud, const std::vector<int> &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/fitting_surface_im.cpp#L76)，代表函数。

`surface/src/on_nurbs/nurbs_tools.cpp`

- [`unsigned pcl::on_nurbs::NurbsTools::getClosestPoint (const Eigen::Vector2d &p, const vector_vec2d &data)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L89)，代表函数。
- [`unsigned pcl::on_nurbs::NurbsTools::getClosestPoint (const Eigen::Vector3d &p, const vector_vec3d &data)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L109)，代表函数。
- [`unsigned pcl::on_nurbs::NurbsTools::getClosestPoint (const Eigen::Vector2d &p, const Eigen::Vector2d &dir, const vector_vec2d &data, unsigned &idxcp)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L129)，代表函数。
- [`Eigen::Vector3d pcl::on_nurbs::NurbsTools::computeMean (const vector_vec3d &data)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L166)，代表函数。
- [`Eigen::Vector2d pcl::on_nurbs::NurbsTools::computeMean (const vector_vec2d &data)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L180)，代表函数。
- [`Eigen::Vector3d pcl::on_nurbs::NurbsTools::computeVariance (const Eigen::Vector3d &mean, const vector_vec3d &data)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L194)，代表函数。
- [`Eigen::Vector2d pcl::on_nurbs::NurbsTools::computeVariance (const Eigen::Vector2d &mean, const vector_vec2d &data)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L211)，代表函数。
- [`void pcl::on_nurbs::NurbsTools::computeBoundingBox (const ON_NurbsCurve &nurbs, Eigen::Vector3d &_min, Eigen::Vector3d &_max)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L228)，代表函数。
- [`void pcl::on_nurbs::NurbsTools::computeBoundingBox (const ON_NurbsSurface &nurbs, Eigen::Vector3d &_min, Eigen::Vector3d &_max)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L256)，代表函数。
- [`void pcl::on_nurbs::NurbsTools::pca (const vector_vec3d &data, Eigen::Vector3d &mean, Eigen::Matrix3d &eigenvectors, Eigen::Vector3d &eigenvalues)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L297)，代表函数。
- [`void pcl::on_nurbs::NurbsTools::pca (const vector_vec2d &data, Eigen::Vector2d &mean, Eigen::Matrix2d &eigenvectors, Eigen::Vector2d &eigenvalues)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/nurbs_tools.cpp#L335)，代表函数。

`surface/src/on_nurbs/sequential_fitter.cpp`

- [`unsigned pcl::on_nurbs::SequentialFitter::PCL2ON (pcl::PointCloud<pcl::PointXYZRGB>::Ptr &pcl_cloud, const pcl::Indices &indices, vector_vec3d &on_cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/on_nurbs/sequential_fitter.cpp#L605)，代表函数。
