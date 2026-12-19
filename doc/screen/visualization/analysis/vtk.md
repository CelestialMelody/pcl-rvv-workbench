# VTK 点和颜色数组

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

点数已知时在主存按字段步长读取，先处理可直接访问的目标数组，保留 VTK 所有权转移。

对照点数、槽位顺序、稠密与非稠密、字段缺失和空输入。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `visualization::PCLVisualizer::convertPointCloudToVTKPolyData`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/pcl_visualizer.hpp#L218) · 推荐优化

规则点布局可合并有限检查与逐点三浮点拷贝。

源码中的遍历范围为 `i < nr_points`。

写入三元组的实际数目由有限性分支确定，压缩后再更新 VTK 数组长度。

**批量操作**　批量筛选有效坐标并压紧 XYZ 三元组。

**相关计算**　[`visualization::PCLVisualizer::updateCells`](vtk.md#visualizationpclvisualizerupdatecells)。

**验收**　检查非稠密压缩、VTK 数组长度及后续连接单元数。

## `visualization::PointCloudColorHandlerCustom::getColor`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/point_cloud_color_handlers.hpp#L56) · 推荐优化

颜色只选一次，后续整段重复写入 RGB 三元组，可分段交织写，保持随机取色次数。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/point_cloud_color_handlers.hpp#L56)中的 `cp < nr_points` 核对批量边界。

**批量操作**　把固定三通道值批量交织到颜色数组。

**验收**　颜色窄化、随机色取样次数、点数和最后三元组。

## `visualization::PointCloudColorHandlerRandom::getColor`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/point_cloud_color_handlers.hpp#L83) · 推荐优化

颜色只选一次，后续整段重复写入 RGB 三元组，可分段交织写，保持随机取色次数。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/point_cloud_color_handlers.hpp#L83)中的 `cp < nr_points` 核对批量边界。

**批量操作**　把固定三通道值批量交织到颜色数组。

**验收**　颜色窄化、随机色取样次数、点数和最后三元组。

## `visualization::PointCloudColorHandlerRGBField<PointT>::getColor`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/point_cloud_color_handlers.hpp#L139) · 推荐优化

结构点和消息路径都能按固定颜色偏移分段读取。

源码中的主要遍历范围为 `d < fields_.size()`、`cp < nr_points`。

**批量操作**　成批抽取 RGB 或 RGBA 并交错输出。

**验收**　检查透明度、无效点跳过、打包位序和有效元组数。

## `visualization::PointCloudColorHandlerHSVField<PointT>::getColor`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/point_cloud_color_handlers.hpp#L231) · 推荐优化

各像素只依赖自身 HSV，六个区间可掩码选择。

源码中的主要遍历范围为 `d < fields_.size()`、`cp < nr_points`。

**批量操作**　成批量判断色相扇区并换算 RGB。

**验收**　覆盖饱和度零、边界角度及非有限输入。

## `visualization::PointCloudColorHandlerRGBAField<PointT>::getColor`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/point_cloud_color_handlers.hpp#L379) · 推荐优化

结构点和消息路径都能按固定颜色偏移分段读取。

源码中的主要遍历范围为 `d < fields_.size()`、`cp < nr_points`。

**批量操作**　成批抽取 RGB 或 RGBA 并交错输出。

**验收**　检查透明度、无效点跳过、打包位序和有效元组数。

## `visualization::PointCloudColorHandlerLabelField<PointT>::getColor`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/point_cloud_color_handlers.hpp#L444) · 推荐优化

固定调色板路径以同一张只读表服务所有点。

源码中的主要遍历范围为 `i < nr_points`、`iter != labels.end()`、`cp < nr_points`。

**批量操作**　按标签批量查颜色并写入 RGB。

**验收**　动态颜色表先按原顺序构建，核对标签重复与映射选项。

## `visualization::PointCloudColorHandlerGenericField::getColor`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/point_cloud_color_handlers.hpp#L589) · 推荐优化

字段偏移对全云固定，输出为连续浮点。

源码中的主要遍历范围为 `channel_idx < this->fields_.size()`、`cp < nr_points`。

**批量操作**　批量抽取标量并压缩有效输出。

**验收**　核对非有限字段与坐标的组合及元组计数。

## `visualization::PointCloudGeometryHandlerXYZ::getGeometry`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/point_cloud_geometry_handlers.hpp#L69) · 推荐优化

规则点布局可合并有限检查与逐点三浮点拷贝。

源码中的遍历范围为 `i < nr_points`。

写入三元组的实际数目由有限性分支确定，压缩后再更新 VTK 数组长度。

**批量操作**　批量筛选有效坐标并压紧 XYZ 三元组。

**验收**　检查非稠密压缩、VTK 数组长度及后续连接单元数。

## `visualization::PointCloudGeometryHandlerSurfaceNormal::getGeometry`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/point_cloud_geometry_handlers.hpp#L137) · 暂缓优化

逐点调用 VTK 接口，须先确认可写数组布局、所有权和修改通知。

源码中的遍历范围为 `i < static_cast<vtkIdType>(cloud_->size())`。

**批量操作**　批量提取三分量并交错写 VTK。

**复筛**　核对活动数组类型、步长及修改通知契约，确认可一次分配后批写。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `visualization::PointCloudGeometryHandlerCustom::getGeometry`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/point_cloud_geometry_handlers.h#L271) · 暂缓优化

逐点调用 VTK 接口，须先确认可写数组布局、所有权和修改通知。

源码中的遍历范围为 `i < static_cast<vtkIdType>(cloud_->size())`。

**批量操作**　批量提取三分量并交错写 VTK。

**复筛**　核对活动数组类型、步长及修改通知契约，确认可一次分配后批写。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `visualization::details::fillCells`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/pcl_visualizer.cpp#L126) · 暂缓优化

标签映射或逐项插入可能要求保持状态。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/pcl_visualizer.cpp#L126)中的 `const auto& verti : vertices`、`const auto& vertj : verti.vertices` 核对批量边界。

完整调用还需核对`std::accumulate` 的输入区间和原有顺序。

**批量操作**　预计算颜色或索引后成块写入 VTK。

**复筛**　核对当前 VTK 版本的可写指针和映射稳定性，能直写且状态固定才做，否则停。

## `visualization::PCLVisualizer::updateCells`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/pcl_visualizer.cpp#L4110) · 推荐优化

缓存不足时需要依序写入固定格式的计数和编号。

源码中的遍历范围为 `i < nr_points`。

**批量操作**　批量生成连续编号的单点连接记录。

**验收**　保留已有缓存复用和 vtkIdType 宽度，核对首次分配与缩小。

## `visualization::PointCloudColorHandlerCustom<pcl::PCLPointCloud2>::getColor`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/point_cloud_handlers.cpp#L48) · 推荐优化

颜色只选一次，后续整段重复写入 RGB 三元组，可分段交织写，保持随机取色次数。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/point_cloud_handlers.cpp#L48)中的 `cp < nr_points` 核对批量边界。

**批量操作**　把固定三通道值批量交织到颜色数组。

**验收**　颜色窄化、随机色取样次数、点数和最后三元组。

## `visualization::PointCloudColorHandlerRandom<pcl::PCLPointCloud2>::getColor`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/point_cloud_handlers.cpp#L75) · 推荐优化

颜色只选一次，后续整段重复写入 RGB 三元组，可分段交织写，保持随机取色次数。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/point_cloud_handlers.cpp#L75)中的 `cp < nr_points` 核对批量边界。

**批量操作**　把固定三通道值批量交织到颜色数组。

**验收**　颜色窄化、随机色取样次数、点数和最后三元组。

## `visualization::PointCloudColorHandlerRGBField<pcl::PCLPointCloud2>::getColor`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/point_cloud_handlers.cpp#L122) · 推荐优化

结构点和消息路径都能按固定颜色偏移分段读取。

源码中的遍历范围为 `cp < nr_points`。

**批量操作**　成批抽取 RGB 或 RGBA 并交错输出。

**验收**　检查透明度、无效点跳过、打包位序和有效元组数。

## `visualization::PointCloudColorHandlerHSVField<pcl::PCLPointCloud2>::getColor`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/point_cloud_handlers.cpp#L225) · 推荐优化

各像素只依赖自身 HSV，六个区间可掩码选择。

源码中的遍历范围为 `cp < nr_points`。

**批量操作**　成批量判断色相扇区并换算 RGB。

**验收**　覆盖饱和度零、边界角度及非有限输入。

## `visualization::PointCloudColorHandlerRGBAField<pcl::PCLPointCloud2>::getColor`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/point_cloud_handlers.cpp#L427) · 推荐优化

结构点和消息路径都能按固定颜色偏移分段读取。

源码中的遍历范围为 `cp < nr_points`。

**批量操作**　成批抽取 RGB 或 RGBA 并交错输出。

**验收**　检查透明度、无效点跳过、打包位序和有效元组数。

## `visualization::PointCloudColorHandlerLabelField<pcl::PCLPointCloud2>::getColor`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/point_cloud_handlers.cpp#L514) · 推荐优化

固定调色板路径以同一张只读表服务所有点。

源码中的主要遍历范围为 `i < nr_points`、`labels`、`cp < nr_points`。

**批量操作**　按标签批量查颜色并写入 RGB。

**验收**　动态颜色表先按原顺序构建，核对标签重复与映射选项。

## `visualization::PointCloudGeometryHandler::getGeometry`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/point_cloud_handlers.cpp#L607) · 暂缓优化

原路径逐点调用 VTK，能否直接写等价底层数组待查。

源码中的遍历范围为 `i < nr_points`。

非稠密分支在逐分量 InsertNextValue 后才可能遇到下一分量无效，不能直接用整点有效掩码替换。

**批量操作**　批量提取三分量并交错写 VTK。

**复筛**　核对活动数组类型、步长及修改通知契约，确认可一次分配后批写。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## 本页定义

`visualization/include/pcl/visualization/impl/pcl_visualizer.hpp`

- [`template <typename PointT> void pcl::visualization::PCLVisualizer::convertPointCloudToVTKPolyData ( const typename pcl::PointCloud<PointT>::ConstPtr &cloud, vtkSmartPointer<vtkPolyData> &polydata, vtkSmartPointer<vtkIdTypeArray> &initcells)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/pcl_visualizer.hpp#L218)，代表函数。

`visualization/include/pcl/visualization/impl/point_cloud_color_handlers.hpp`

- [`template <typename PointT> vtkSmartPointer<vtkDataArray> pcl::visualization::PointCloudColorHandlerCustom<PointT>::getColor () const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/point_cloud_color_handlers.hpp#L56)，代表函数。
- [`template <typename PointT> vtkSmartPointer<vtkDataArray> pcl::visualization::PointCloudColorHandlerRandom<PointT>::getColor () const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/point_cloud_color_handlers.hpp#L83)，代表函数。
- [`template <typename PointT> vtkSmartPointer<vtkDataArray> pcl::visualization::PointCloudColorHandlerRGBField<PointT>::getColor () const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/point_cloud_color_handlers.hpp#L139)，代表函数。
- [`template <typename PointT> vtkSmartPointer<vtkDataArray> pcl::visualization::PointCloudColorHandlerHSVField<PointT>::getColor () const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/point_cloud_color_handlers.hpp#L231)，代表函数。
- [`template <typename PointT> vtkSmartPointer<vtkDataArray> pcl::visualization::PointCloudColorHandlerRGBAField<PointT>::getColor () const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/point_cloud_color_handlers.hpp#L379)，代表函数。
- [`template <typename PointT> vtkSmartPointer<vtkDataArray> pcl::visualization::PointCloudColorHandlerLabelField<PointT>::getColor () const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/point_cloud_color_handlers.hpp#L444)，代表函数。
- [`template <typename PointT> vtkSmartPointer<vtkDataArray> pcl::visualization::PointCloudColorHandlerGenericField<PointT>::getColor() const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/point_cloud_color_handlers.hpp#L589)，代表函数。

`visualization/include/pcl/visualization/impl/point_cloud_geometry_handlers.hpp`

- [`template <typename PointT> void pcl::visualization::PointCloudGeometryHandlerXYZ<PointT>::getGeometry (vtkSmartPointer<vtkPoints> &points) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/point_cloud_geometry_handlers.hpp#L69)，代表函数。
- [`template <typename PointT> void pcl::visualization::PointCloudGeometryHandlerSurfaceNormal<PointT>::getGeometry (vtkSmartPointer<vtkPoints> &points) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/point_cloud_geometry_handlers.hpp#L137)，代表函数。

`visualization/include/pcl/visualization/point_cloud_geometry_handlers.h`

- [`virtual void pcl::visualization::PointCloudGeometryHandlerCustom::getGeometry (vtkSmartPointer<vtkPoints> &points) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/point_cloud_geometry_handlers.h#L271)，代表函数。

`visualization/src/pcl_visualizer.cpp`

- [`vtkIdType pcl::visualization::details::fillCells(std::vector<int>& lookup, const std::vector<pcl::Vertices>& vertices, vtkSmartPointer<vtkCellArray> cell_array, int max_size_of_polygon)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/pcl_visualizer.cpp#L126)，代表函数。
- [`void pcl::visualization::PCLVisualizer::updateCells (vtkSmartPointer<vtkIdTypeArray> &cells, vtkSmartPointer<vtkIdTypeArray> &initcells, vtkIdType nr_points)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/pcl_visualizer.cpp#L4110)，代表函数。

`visualization/src/point_cloud_handlers.cpp`

- [`vtkSmartPointer<vtkDataArray> pcl::visualization::PointCloudColorHandlerCustom<pcl::PCLPointCloud2>::getColor () const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/point_cloud_handlers.cpp#L48)，代表函数。
- [`vtkSmartPointer<vtkDataArray> pcl::visualization::PointCloudColorHandlerRandom<pcl::PCLPointCloud2>::getColor () const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/point_cloud_handlers.cpp#L75)，代表函数。
- [`vtkSmartPointer<vtkDataArray> pcl::visualization::PointCloudColorHandlerRGBField<pcl::PCLPointCloud2>::getColor () const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/point_cloud_handlers.cpp#L122)，代表函数。
- [`vtkSmartPointer<vtkDataArray> pcl::visualization::PointCloudColorHandlerHSVField<pcl::PCLPointCloud2>::getColor () const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/point_cloud_handlers.cpp#L225)，代表函数。
- [`vtkSmartPointer<vtkDataArray> pcl::visualization::PointCloudColorHandlerRGBAField<pcl::PCLPointCloud2>::getColor () const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/point_cloud_handlers.cpp#L427)，代表函数。
- [`vtkSmartPointer<vtkDataArray> pcl::visualization::PointCloudColorHandlerLabelField<pcl::PCLPointCloud2>::getColor () const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/point_cloud_handlers.cpp#L514)，代表函数。
- [`void pcl::visualization::PointCloudGeometryHandler<pcl::PCLPointCloud2>::getGeometry (vtkSmartPointer<vtkPoints> &points) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/src/point_cloud_handlers.cpp#L607)，代表函数。
