# 有组织点云的矩形索引

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `PCLBase::setIndices(矩形)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/impl/pcl_base.hpp#L98) · 推荐优化

尺寸检查通过后，每行能复用行起点，跨列计算并写入对应下标。

**批量操作**　逐行生成连续列号并加行偏移。

**验收**　对照非零起列、跨行、空宽、越界早返、窄化和两个状态位，另与只改容器写法比较。

## 本页定义

`common/include/pcl/impl/pcl_base.hpp`

- [`template <typename PointT> void pcl::PCLBase<PointT>::setIndices (std::size_t row_start, std::size_t col_start, std::size_t nb_rows, std::size_t nb_cols)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/impl/pcl_base.hpp#L98)，代表函数。
