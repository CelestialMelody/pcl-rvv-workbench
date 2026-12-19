# PCD 二进制记录

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

字段表在一个文件内固定，先识别常见字段宽度，动态字段长度留在普通路径。

逐字段比对顺序、填充、不同 count、索引子集和往返元数据。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `PCDWriter::writeBinary(cloud)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/pcd_io.hpp#L110) · 推荐优化

写映射区前的字段布局已知，可将去填充和写出合并，保留原头部和行序。

源码中的主要遍历范围为 `fields`、`cloud`。

**批量操作**　分段读取点字段并紧凑写入映射区。

**验收**　保留文件头、锁及索引顺序，比较有效载荷字节。

## `PCDWriter::writeBinaryCompressed(file_name, PointCloud)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/pcd_io.hpp#L240) · 推荐优化

每个字段的目标指针按定长推进，可同步拆出同批点。

源码中的主要遍历范围为 `fields`、`i < pters.size()`、`cloud`、`j < fields.size()`。

**批量操作**　压缩前按字段平面批量拆分记录。

**验收**　跳过填充，保留压缩和流写操作，检查头部长度与解压结果。

## `PCDWriter::writeBinary(cloud, indices)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/pcd_io.hpp#L609) · 推荐优化

写映射区前的字段布局已知，可将去填充和写出合并，保留原头部和行序。

源码中的主要遍历范围为 `fields`、`indices`。

**批量操作**　分段读取点字段并紧凑写入映射区。

**验收**　保留文件头、锁及索引顺序，比较有效载荷字节。

## `PCDReader::readBodyBinary`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_io.cpp#L560) · 推荐优化

压缩分支存在平面到记录转换，汇合后还有密度检查。

源码中的主要遍历范围为 `cloud.fields`、`i < pters.size()`、`i < cloud.width * cloud.height`、`j < pters.size()`、`d < static_cast<unsigned int>(cloud.fields.size())`。

**批量操作**　批量重组解压后的字段并验证浮点有效性。

压缩输入解码后按字段平面重组记录，普通二进制只需整块复制。

汇合后均扫描点、字段与 count 内全部分量，发现非有限值只把 is_dense 置假。

验收时把异常放到非 XYZ 数组末项，并逐字节比较两种输入。

**验收**　未压缩保留 memcpy，按各浮点字段与数组元素检查密度，验证异常长度和非有限值。

## `PCDWriter::writeBinaryCompressed(ostream, PCLPointCloud2)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_io.cpp#L1360) · 推荐优化

每个字段的目标指针按定长推进，可同步拆出同批点。

源码中的主要遍历范围为 `cloud.fields`、`i < pters.size()`、`i < cloud.width * cloud.height`、`j < pters.size()`。

**批量操作**　压缩前按字段平面批量拆分记录。

**验收**　跳过填充，保留压缩和流写操作，检查头部长度与解压结果。

## 本页定义

`io/include/pcl/io/impl/pcd_io.hpp`

- [`template <typename PointT> int pcl::PCDWriter::writeBinary (const std::string &file_name, const pcl::PointCloud<PointT> &cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/pcd_io.hpp#L110)，代表函数。
- [`template <typename PointT> int pcl::PCDWriter::writeBinaryCompressed (const std::string &file_name, const pcl::PointCloud<PointT> &cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/pcd_io.hpp#L240)，代表函数。
- [`template <typename PointT> int pcl::PCDWriter::writeBinary (const std::string &file_name, const pcl::PointCloud<PointT> &cloud, const pcl::Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/pcd_io.hpp#L609)，代表函数。

`io/src/pcd_io.cpp`

- [`int pcl::PCDReader::readBodyBinary (const unsigned char *map, pcl::PCLPointCloud2 &cloud, int , bool compressed, unsigned int data_idx)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_io.cpp#L560)，代表函数。
- [`int pcl::PCDWriter::writeBinaryCompressed (std::ostream &os, const pcl::PCLPointCloud2 &cloud, const Eigen::Vector4f &origin, const Eigen::Quaternionf &orientation)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_io.cpp#L1360)，代表函数。
