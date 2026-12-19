# 八叉树点与颜色编码

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

一个叶节点提供一组点编号及固定参考值，解码按当前流位置顺序消费。

检查单点叶、重复颜色、字节截断、压缩精度与解码位置。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `octree::ColorCoding::encodeAverageOfPoints`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/color_coding.h#L154) · 暂缓优化

叶内可用长度受压缩分辨率和体素降采样限制。

源码中的遍历范围为 `indexVector_arg`。

**批量操作**　按叶批算通道平均、差值或量化恢复。

**复筛**　按实际配置统计非单点叶的有效长度，比较聚集和紧凑字节搬移成本。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `octree::ColorCoding::encodePoints`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/color_coding.h#L200) · 暂缓优化

叶内可用长度受压缩分辨率和体素降采样限制。

源码中的遍历范围为 `indexVector_arg`。

**批量操作**　按叶批算通道平均、差值或量化恢复。

**复筛**　按实际配置统计非单点叶的有效长度，比较聚集和紧凑字节搬移成本。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `octree::ColorCoding::decodePoints`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/color_coding.h#L277) · 暂缓优化

叶内可用长度受压缩分辨率和体素降采样限制。

源码中的遍历范围为 `i < pointCount`。

**批量操作**　按叶批算通道平均、差值或量化恢复。

**复筛**　按实际配置统计非单点叶的有效长度，比较聚集和紧凑字节搬移成本。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `octree::PointCoding::encodePoints`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/point_coding.h#L124) · 暂缓优化

叶内可用长度受压缩分辨率和体素降采样限制。

源码中的遍历范围为 `indexVector_arg`。

**批量操作**　按叶批算通道平均、差值或量化恢复。

**复筛**　按实际配置统计非单点叶的有效长度，比较聚集和紧凑字节搬移成本。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `octree::PointCoding::decodePoints`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/point_coding.h#L154) · 暂缓优化

叶内可用长度受压缩分辨率和体素降采样限制。

源码中的遍历范围为 `i < pointCount`。

**批量操作**　按叶批算通道平均、差值或量化恢复。

**复筛**　按实际配置统计非单点叶的有效长度，比较聚集和紧凑字节搬移成本。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## 本页定义

`io/include/pcl/compression/color_coding.h`

- [`void pcl::octree::ColorCoding::encodeAverageOfPoints (const Indices& indexVector_arg, unsigned char rgba_offset_arg, PointCloudConstPtr inputCloud_arg)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/color_coding.h#L154)，代表函数。
- [`void pcl::octree::ColorCoding::encodePoints (const Indices& indexVector_arg, unsigned char rgba_offset_arg, PointCloudConstPtr inputCloud_arg)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/color_coding.h#L200)，代表函数。
- [`void pcl::octree::ColorCoding::decodePoints (PointCloudPtr outputCloud_arg, uindex_t beginIdx_arg, uindex_t endIdx_arg, unsigned char rgba_offset_arg)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/color_coding.h#L277)，代表函数。

`io/include/pcl/compression/point_coding.h`

- [`void pcl::octree::PointCoding::encodePoints (const Indices& indexVector_arg, const double* referencePoint_arg, PointCloudConstPtr inputCloud_arg)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/point_coding.h#L124)，代表函数。
- [`void pcl::octree::PointCoding::decodePoints (PointCloudPtr outputCloud_arg, const double* referencePoint_arg, uindex_t beginIdx_arg, uindex_t endIdx_arg)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/point_coding.h#L154)，代表函数。
