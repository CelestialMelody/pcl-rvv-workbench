# 多边形降维和简化

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

每轮选定投影或区间后顶点可并行求值，下一次区间拆分仍取决于前一次结果。

对照闭环、首尾重合、重复顶点及阈值附近的输出次序。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `approximatePolygon`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/geometry/include/pcl/geometry/impl/polygon_operations.hpp#L43) · 推荐优化

简化前后的矩阵在各自扫描中固定。

源码中的主要遍历范围为 `pIdx < polygon2D.size()`、`pIdx < approx_polygon2D.size()`。

**批量操作**　批量投影轮廓并反变换简化顶点。

**验收**　维持二维简化步骤和回写顺序。

## `approximatePolygon2D`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/geometry/include/pcl/geometry/impl/polygon_operations.hpp#L79) · 推荐优化

闭环两次极值查找及固定区间的偏差比较各自有独立输入。

源码中的主要遍历范围为 `idx < polygon.size()`、`!intervals.empty()`、`idx < currentInterval.second`、`rIdx < result.size()`、`pIdx < polygon.size()`。

**批量操作**　批量寻找最远端点和区间最大偏差。

**验收**　按原遍历次序处理严格大于和环绕区间，保留栈与末端交线修正。

## 本页定义

`geometry/include/pcl/geometry/impl/polygon_operations.hpp`

- [`template <typename PointT> void pcl::approximatePolygon(const PlanarPolygon<PointT>& polygon, PlanarPolygon<PointT>& approx_polygon, float threshold, bool refine, bool closed)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/geometry/include/pcl/geometry/impl/polygon_operations.hpp#L43)，代表函数。
- [`template <typename PointT> void pcl::approximatePolygon2D(const typename pcl::PointCloud<PointT>::VectorType& polygon, typename pcl::PointCloud<PointT>::VectorType& approx_polygon, float threshold, bool refine, bool closed)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/geometry/include/pcl/geometry/impl/polygon_operations.hpp#L79)，代表函数。
