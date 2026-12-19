# 等值面活动单元

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `MarchingCubes::performReconstruction(点云与面表)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/marching_cubes.hpp#L217) · 推荐优化

voxelizeData 后网格固定，八角来自相邻行的连续段，可在创建临时叶数组和插值之前生成活动掩码。

**批量操作**　沿 z 连续方向筛除含 NaN 或没有交边的单元。

[邻点读取](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/marching_cubes.hpp#L162)先判断 NaN，[曲面生成](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/marching_cubes.hpp#L80)再查边表。

末次编号每面仅三个且单独分配，保留普通写入。

**验收**　保留八个角的位序、严格小于等值面、NaN 清空和 edgeTable 零项返回，按 x、y、z 原序插值，核对交换后的点和每面三个连续编号。

## 本页定义

`surface/include/pcl/surface/impl/marching_cubes.hpp`

- [`template <typename PointNT> void pcl::MarchingCubes<PointNT>::performReconstruction (pcl::PolygonMesh &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/marching_cubes.hpp#L205)，网格入口转发并转换输出点云。
- [`template <typename PointNT> void pcl::MarchingCubes<PointNT>::performReconstruction (pcl::PointCloud<PointNT> &points, std::vector<pcl::Vertices> &polygons)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/include/pcl/surface/impl/marching_cubes.hpp#L217)，代表函数。
