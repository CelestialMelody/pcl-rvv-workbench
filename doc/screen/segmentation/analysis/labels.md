# 颜色代价与标签生成

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

已知点号或像素位置后进行数值计算，图的增广、邻接插入和分类器查询保持原序。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `RegionGrowing::getColoredCloud`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/region_growing.hpp#L612) · 推荐优化

随机调色后先逐点复制 XYZ 并设初色，整云初始化可独立分块，随后按簇散写仍保序。

**批量操作**　批量抽取坐标并生成初始颜色。

随机颜色仍按簇抽取，未分簇点保留初色。

只在能证明索引不冲突且整段连续时再试簇内批写，否则保持逐项覆盖。

**验收**　固定颜色序列，核对未标点、重叠簇覆盖顺序、RGB 或 RGBA 字段及组织形状。

## `RegionGrowing::getColoredCloudRGBA`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/region_growing.hpp#L662) · 推荐优化

随机调色后先逐点复制 XYZ 并设初色，整云初始化可独立分块，随后按簇散写仍保序。

**批量操作**　批量抽取坐标并生成初始颜色。

随机颜色仍按簇抽取，未分簇点保留初色。

只在能证明索引不冲突且整段连续时再试簇内批写，否则保持逐项覆盖。

**验收**　固定颜色序列，核对未标点、重叠簇覆盖顺序、RGB 或 RGBA 字段及组织形状。

## 本页定义

`segmentation/include/pcl/segmentation/impl/region_growing.hpp`

- [`template <typename PointT, typename NormalT> pcl::PointCloud<pcl::PointXYZRGB>::Ptr pcl::RegionGrowing<PointT, NormalT>::getColoredCloud ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/region_growing.hpp#L612)，代表函数。
- [`template <typename PointT, typename NormalT> pcl::PointCloud<pcl::PointXYZRGBA>::Ptr pcl::RegionGrowing<PointT, NormalT>::getColoredCloudRGBA ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/region_growing.hpp#L662)，代表函数。
