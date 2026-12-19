# 空间裁剪与字段筛选

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

通过 filter 或裁剪接口传入整云或点索引，先计算各点的布尔结果，再分别按原序压缩保留和移除下标。

覆盖空集、全过、全拒、混合、重复索引、阈值等号与非有限值，核对反选及组织结构。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `experimental::advanced::FunctorFilter::applyFilter`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/experimental/functor_filter.h#L87) · 暂缓优化

用户函数或条件树可能有副作用或依赖短路次序。

源码中的遍历范围为 `*indices_`。

**批量操作**　对已知谓词分批量判断再压缩。

**复筛**　检查调用中能否静态识别可重复的纯比较并保留嵌套短路行为。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `BoxClipper3D::clipPointCloud3D`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/box_clipper3D.hpp#L194) · 推荐优化

同一个矩阵供所有点使用，四分量绝对值都要不大于一。

源码中的主要遍历范围为 `pIdx < cloud_in.size()`、`indices`。

**批量操作**　批量变换齐次坐标并比较单位盒。

**验收**　先清空结果，空索引走全云，检查第四分量。

## `ConditionalRemoval::applyFilter`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/conditional_removal.hpp#L624) · 暂缓优化

用户函数或条件树可能有副作用或依赖短路次序。

源码中的主要遍历范围为 `(*Filter<PointT>::indices_)`、`cp < input_->size()`。

**批量操作**　对已知谓词分批量判断再压缩。

**复筛**　检查调用中能否静态识别可重复的纯比较并保留嵌套短路行为。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `CropBox<PointT>::applyFilter`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/crop_box.hpp#L50) · 推荐优化

变换开关在点循环期间不变，三个方向可共用命中掩码。

源码中的遍历范围为 `*indices_`。

**批量操作**　依次应用可选变换、平移与旋转后批量判盒。

**验收**　区分结构点和消息字段，保持变换次序、边界内点和移除下标。

## `CropHull::getHullCloudRange`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/crop_hull.hpp#L74) · 推荐优化

顶点范围不随极值更新而改变。

源码中的主要遍历范围为 `hull_polygons_`、`poly.vertices`。

**批量操作**　按多边形索引聚集顶点求三轴跨度。

**验收**　检查共享顶点、共面点及最小跨度轴。

## `CropHull::applyFilter3D`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/crop_hull.hpp#L133) · 推荐优化

一条射线对应多条边或多个三角形，可合批量判断交点，边界及交点计数依原式。

源码中的主要遍历范围为 `index < indices_->size()`、`hull_polygons_`、`ray < 3`。

**批量操作**　同时检验一条射线与多个三角形的交点。

**验收**　保留多个方向表决、退化三角形和边缘判断，检查移除下标序列。

## `CropHull::isPointIn2DPolyWithVertIndices`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/crop_hull.hpp#L170) · 推荐优化

一条射线对应多条边或多个三角形，可合批量判断交点，边界及交点计数依原式。

源码中的遍历范围为 `i < nr_poly_points`。

**批量操作**　批量判定射线交边再求奇偶。

**验收**　核对首尾边、投影维和边界等号。

## `removeNaNFromPointCloud(cloud_in, cloud_out, index)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/filter.hpp#L45) · 推荐优化

各分量共享一张保留掩码，能减少逐点条件与写指针更新。

源码中的主要遍历范围为 `j < cloud_out.size()`、`i < cloud_in.size()`。

稠密标志为真时索引为顺序编号，主要验证非稠密分支的三次有限判断和选中下标压缩。

**批量操作**　同时检验三分量有限性并紧凑写点或下标。

**验收**　区分 XYZ 与法线，保留稠密捷径和原地前向压缩，检查宽高与 is_dense。

## `removeNaNNormalsFromPointCloud`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/filter.hpp#L98) · 推荐优化

各分量共享一张保留掩码，能减少逐点条件与写指针更新。

源码中的遍历范围为 `i < cloud_in.size()`。

进入压缩的条件是三个法向分量全部有限，保留下来的点若 XYZ 无效，只把输出 is_dense 降为假，不删除该点。

**批量操作**　同时检验三分量有限性并紧凑写点或下标。

**验收**　区分 XYZ 与法线，保留稠密捷径和原地前向压缩，检查宽高与 is_dense。

## `removeNaNFromPointCloud(cloud_in, index)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/filter_indices.hpp#L44) · 推荐优化

各分量共享一张保留掩码，能减少逐点条件与写指针更新。

源码中的主要遍历范围为 `j < static_cast<int>(cloud_in.size())`、`i < static_cast<int>(cloud_in.size())`。

稠密标志为真时索引为顺序编号，主要验证非稠密分支的三次有限判断和选中下标压缩。

**批量操作**　同时检验三分量有限性并紧凑写点或下标。

**验收**　区分 XYZ 与法线，保留稠密捷径和原地前向压缩，检查宽高与 is_dense。

## `FrustumCulling::applyFilter`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/frustum_culling.hpp#L45) · 推荐优化

平面在循环前构造，可广播系数并合并多次判定。

源码中的遍历范围为 `i < indices_->size()`。

六个带常数项的平面点积都要小于等于零，联合结果再与 negative_ 异或，可在整块已淘汰时跳过余下平面。

**批量操作**　一批点同步计算视锥各平面关系。

**验收**　检查近远裁面、侧面、无限远选项及反选。

## `ModelOutlierRemoval::applyFilterIndices`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/model_outlier_removal.hpp#L144) · 推荐优化

模型设置失败时存在独立有限性筛选，正常路径的可替换阈值回调保留调用次数和次序。

**批量操作**　批检坐标有限性并稳定收集下标。

阈值回调按有限点逐次执行。

可替换谓词只有能证明无副作用并复现短路时才合批，否则保留普通调用。

正常分支对第 iii 个距离执行阈值回调，同时用 (*indices_)[iii] 取点，必须保留两套位置的对应。

**验收**　分别覆盖配置失败和有效模型，核对非有限值、反选、移除表与回调轨迹。

## `PassThrough::applyFilterIndices`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/passthrough.hpp#L46) · 推荐优化

字段查找只需一次，随后步长固定，可合并区间比较与输出选择。

源码中的遍历范围为 `*indices_`。

非空字段分支先检查坐标与字段的有限性，反选时闭区间内的记录被移除，两个端点都要覆盖。

**批量操作**　按字段偏移批量判断有效性和通过区间。

**验收**　空字段只走原有效性逻辑，带字段时核对 NaN、反选端点、组织化替换值及行长。

## `PlaneClipper3D::clipPointCloud3D`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/plane_clipper3D.hpp#L174) · 推荐优化

法向和常数固定，比较掩码可直接压缩。

源码中的主要遍历范围为 `pIdx < cloud_in.size()`、`indices`。

**批量操作**　批量计算点与平面法向点积。

[内置判定](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/plane_clipper3D.hpp#L70)取前三项之和与负常数比较，避免改成先加第四项。

仅加速能确定动态类型及无危险别名的路径，保留虚调用回退。

**验收**　等于负常数项也保留，空索引走全云，检查已有输出上的追加。

## `ShadowPoints::applyFilter(PointCloud &output)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/shadowpoints.hpp#L46) · 推荐优化

两组点按位置配对，乘加与绝对值可同时执行。

源码中的遍历范围为 `i < input_->size()`。

**批量操作**　成批计算点与法线点积并按阈值分流。

**验收**　按大于等于后异或反选，点输出检查替换路径，下标输出检查传入子集。

## `ShadowPoints::applyFilter(Indices &indices)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/shadowpoints.hpp#L85) · 推荐优化

两组点按位置配对，乘加与绝对值可同时执行。

源码中的遍历范围为 `(*indices_)`。

**批量操作**　成批计算点与法线点积并按阈值分流。

**验收**　按大于等于后异或反选，点输出检查替换路径，下标输出检查传入子集。

## `CropBox<pcl::PCLPointCloud2>::applyFilter`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/crop_box.cpp#L98) · 推荐优化

变换开关在点循环期间不变，三个方向可共用命中掩码。

源码中的遍历范围为 `*indices_`。

**批量操作**　依次应用可选变换、平移与旋转后批量判盒。

**验收**　区分结构点和消息字段，保持变换次序、边界内点和移除下标。

## `PassThrough::applyFilter(PCLPointCloud2 &output)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/passthrough.cpp#L44) · 推荐优化

字段查找只需一次，随后步长固定，可合并区间比较与输出选择。

源码中的遍历范围为 `cp < nr_points`。

**批量操作**　按字段偏移批量判断有效性和通过区间。

**验收**　空字段只走原有效性逻辑，带字段时核对 NaN、反选端点、组织化替换值及行长。

## `PassThrough::applyFilter(Indices &indices)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/passthrough.cpp#L276) · 推荐优化

实际遍历 resize 后的输出 indices，先整块取出再向前压缩，移除表另计。

源码中的遍历范围为 `indices`。

**批量操作**　按字段阈值筛出保留和移除下标。

两条循环遍历 indices 而非 *indices_。

用空输出和预填输出分别核对，先保存当前块，检查原地覆盖、空字段与给定字段两个分支。

**验收**　核对空字段、非有限值、反选等号、重复下标和两表长度。

## 本页定义

`filters/include/pcl/filters/experimental/functor_filter.h`

- [`void pcl::experimental::advanced::FunctorFilter::applyFilter(Indices& indices) override`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/experimental/functor_filter.h#L87)，代表函数。

`filters/include/pcl/filters/impl/box_clipper3D.hpp`

- [`template<typename PointT> bool pcl::BoxClipper3D<PointT>::clipPoint3D (const PointT& point) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/box_clipper3D.hpp#L106)，同一输出的单点计算。
- [`template<typename PointT> void pcl::BoxClipper3D<PointT>::clipPointCloud3D (const pcl::PointCloud<PointT>& cloud_in, Indices& clipped, const Indices& indices) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/box_clipper3D.hpp#L194)，代表函数。

`filters/include/pcl/filters/impl/conditional_removal.hpp`

- [`template <typename PointT> void pcl::ConditionalRemoval<PointT>::applyFilter (PointCloud &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/conditional_removal.hpp#L624)，代表函数。

`filters/include/pcl/filters/impl/crop_box.hpp`

- [`template<typename PointT> void pcl::CropBox<PointT>::applyFilter (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/crop_box.hpp#L50)，代表函数。

`filters/include/pcl/filters/impl/crop_hull.hpp`

- [`template<typename PointT> Eigen::Vector3f pcl::CropHull<PointT>::getHullCloudRange ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/crop_hull.hpp#L74)，代表函数。
- [`template<typename PointT> void pcl::CropHull<PointT>::applyFilter3D (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/crop_hull.hpp#L133)，代表函数。
- [`template<typename PointT> template<unsigned PlaneDim1, unsigned PlaneDim2> bool pcl::CropHull<PointT>::isPointIn2DPolyWithVertIndices ( const PointT& point, const Vertices& verts, const PointCloud& cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/crop_hull.hpp#L170)，代表函数。

`filters/include/pcl/filters/impl/filter.hpp`

- [`template <typename PointT> void pcl::removeNaNFromPointCloud (const pcl::PointCloud<PointT> &cloud_in, pcl::PointCloud<PointT> &cloud_out, Indices &index)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/filter.hpp#L45)，代表函数。
- [`template <typename PointT> void pcl::removeNaNNormalsFromPointCloud (const pcl::PointCloud<PointT> &cloud_in, pcl::PointCloud<PointT> &cloud_out, Indices &index)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/filter.hpp#L98)，代表函数。

`filters/include/pcl/filters/impl/filter_indices.hpp`

- [`template <typename PointT> void pcl::removeNaNFromPointCloud (const pcl::PointCloud<PointT> &cloud_in, Indices &index)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/filter_indices.hpp#L44)，代表函数。

`filters/include/pcl/filters/impl/frustum_culling.hpp`

- [`template <typename PointT> void pcl::FrustumCulling<PointT>::applyFilter (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/frustum_culling.hpp#L45)，代表函数。

`filters/include/pcl/filters/impl/model_outlier_removal.hpp`

- [`template <typename PointT> void pcl::ModelOutlierRemoval<PointT>::applyFilterIndices (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/model_outlier_removal.hpp#L144)，代表函数。

`filters/include/pcl/filters/impl/passthrough.hpp`

- [`template <typename PointT> void pcl::PassThrough<PointT>::applyFilterIndices (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/passthrough.hpp#L46)，代表函数。

`filters/include/pcl/filters/impl/plane_clipper3D.hpp`

- [`template<typename PointT> bool pcl::PlaneClipper3D<PointT>::clipPoint3D (const PointT& point) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/plane_clipper3D.hpp#L70)，同一输出的单点计算。
- [`template<typename PointT> void pcl::PlaneClipper3D<PointT>::clipPointCloud3D (const pcl::PointCloud<PointT>& cloud_in, Indices& clipped, const Indices& indices) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/plane_clipper3D.hpp#L174)，代表函数。

`filters/include/pcl/filters/impl/shadowpoints.hpp`

- [`template<typename PointT, typename NormalT> void pcl::ShadowPoints<PointT, NormalT>::applyFilter (PointCloud &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/shadowpoints.hpp#L46)，代表函数。
- [`template<typename PointT, typename NormalT> void pcl::ShadowPoints<PointT, NormalT>::applyFilter (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/shadowpoints.hpp#L85)，代表函数。

`filters/include/pcl/filters/model_outlier_removal.h`

- [`void pcl::ModelOutlierRemoval::applyFilter (Indices &indices) override`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/model_outlier_removal.h#L211)，参数适配或转发入口。

`filters/include/pcl/filters/passthrough.h`

- [`void pcl::PassThrough::applyFilter (Indices &indices) override`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/passthrough.h#L173)，参数适配或转发入口。

`filters/src/crop_box.cpp`

- [`void pcl::CropBox<pcl::PCLPointCloud2>::applyFilter (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/crop_box.cpp#L98)，代表函数。

`filters/src/passthrough.cpp`

- [`void pcl::PassThrough<pcl::PCLPointCloud2>::applyFilter (PCLPointCloud2 &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/passthrough.cpp#L44)，代表函数。
- [`void pcl::PassThrough<pcl::PCLPointCloud2>::applyFilter (Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/passthrough.cpp#L276)，代表函数。
