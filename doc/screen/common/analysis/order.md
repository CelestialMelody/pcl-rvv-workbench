# 中位数与顶点编号

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

按实际容器长度决定分组宽度，保留原有的每段边界。

同一输入的容器内容和返回值都需与普通路径比对。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `PolygonMesh::concatenate`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/PolygonMesh.h#L29) · 推荐优化

两层 transform 中外层复制面，内层对该面的连续顶点编号加同一偏移，长面可分块，三角形回退。

**批量操作**　对每个面的顶点编号加点数偏移。

点云拼接失败直接返回，成功才更新时间戳与面表。

偏移取拼接前宽乘高，不能改用拼接后尺寸。

**相关计算**　[`PCLPointCloud2::concatenate`](layout.md#pclpointcloud2concatenate)。

**验收**　长多边形按面独立处理，短三角形回退，保持面序与拼接失败状态。

## `computeMedian`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/common.h#L284) · 推荐优化

偶数长度经 nth_element 分区后，右半段仍需独立求最小值，最终只把两个中间量交给回调。

偶数长度先把第 mid−1 项分到位，再在 [mid, end) 寻找最小值，函数 f 只作用于两个选中值。

**批量操作**　归约偶数长度分区后右半段的最小值。

奇数支路直接选中位位置。

只对普通连续数值且比较次序可保持的区间做最小值归约，保留首个并列值、原分区与回调次数。

**验收**　限有序数值，保持奇数路径、分区副作用与回调次数，浮点异常回退。

## 本页定义

`common/include/pcl/PolygonMesh.h`

- [`static bool pcl::PolygonMesh::concatenate (pcl::PolygonMesh &mesh1, const pcl::PolygonMesh &mesh2)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/PolygonMesh.h#L29)，代表函数。
- [`static bool pcl::PolygonMesh::concatenate (const PolygonMesh &mesh1, const PolygonMesh &mesh2, PolygonMesh &mesh_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/PolygonMesh.h#L65)，参数适配或转发，共用同一结果。
- [`inline PolygonMesh& pcl::PolygonMesh::operator += (const PolygonMesh& rhs)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/PolygonMesh.h#L78)，参数适配或转发，共用同一结果。
- [`inline const PolygonMesh pcl::PolygonMesh::operator + (const PolygonMesh& rhs)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/PolygonMesh.h#L89)，参数适配或转发，共用同一结果。

`common/include/pcl/common/common.h`

- [`template<typename IteratorT, typename Functor> inline auto pcl::computeMedian (IteratorT begin, IteratorT end, Functor f) noexcept -> std::invoke_result_t<Functor, decltype(*begin)> std::result_of_t<Functor(decltype(*begin))>`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/common.h#L284)，代表函数。
- [`template<typename IteratorT> inline auto pcl::computeMedian (IteratorT begin, IteratorT end) noexcept -> typename std::iterator_traits<IteratorT>::value_type`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/common.h#L308)，参数适配或转发，共用同一结果。

`common/include/pcl/common/io.h`

- [`inline bool pcl::concatenate (const pcl::PolygonMesh &mesh1, const pcl::PolygonMesh &mesh2, pcl::PolygonMesh &mesh_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/io.h#L348)，参数适配或转发，共用同一结果。
