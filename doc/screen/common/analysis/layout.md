# 点云字段与消息布局

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

只对可由类型或字段表确认的固定布局建立快路，整块 memcpy 或 std::copy 已经连续时沿用。

逐字段及逐字节检查填充、行步长、点步长、空云、元数据与非连续索引。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `detail::copyPointCloudMemcpy`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/io.hpp#L261) · 推荐优化

整云入口处理元数据和扩容，异型助手才逐点复制公共字段，同型 std::copy 保留。

源码中的遍历范围为 `i < cloud_in.size()`。

**批量操作**　分批抽取和重排固定类型的公共字段。

异型支路用 copyPoint 复制字段，按两个静态字段表处理空交集、颜色别名和填充字节，整云同型分支不重复改写。

**验收**　按同型与异型、聚类内原顺序、颜色字段别名及未覆盖字段分别对照。

## `copyPointCloud(PointT, indices, PointT)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/io.hpp#L299) · 推荐优化

已给定下标次序，固定记录布局允许分块聚集后连续写出，先覆盖连续段，再量乱序代价。

源码中的遍历范围为 `indices`。

**批量操作**　按下标聚集定长点并连续写出。

**验收**　保留相同长度走整云复制的原分流、重复下标、聚类顺序和完整填充。

## `copyPointCloud(PointInT, indices, PointOutT)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/io.hpp#L327) · 推荐优化

已给定下标次序，固定记录布局允许分块聚集后连续写出，先覆盖连续段，再量乱序代价。

源码中的遍历范围为 `i < indices.size()`。

**批量操作**　分批抽取和重排固定类型的公共字段。

**验收**　按同型与异型、聚类内原顺序、颜色字段别名及未覆盖字段分别对照。

## `copyPointCloud(PointT, vector<PointIndices>, PointT)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/io.hpp#L365) · 推荐优化

已给定下标次序，固定记录布局允许分块聚集后连续写出，先覆盖连续段，再量乱序代价。

源码中的主要遍历范围为 `indices`、`cluster_index.indices`。

**批量操作**　按下标聚集定长点并连续写出。

**验收**　保留相同长度走整云复制的原分流、重复下标、聚类顺序和完整填充。

## `copyPointCloud(PointInT, vector<PointIndices>, PointOutT)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/io.hpp#L404) · 推荐优化

已给定下标次序，固定记录布局允许分块聚集后连续写出，先覆盖连续段，再量乱序代价。

源码中的主要遍历范围为 `indices`、`cluster_index.indices`。

**批量操作**　分批抽取和重排固定类型的公共字段。

**验收**　按同型与异型、聚类内原顺序、颜色字段别名及未覆盖字段分别对照。

## `concatenateFields(PointCloud)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/io.hpp#L442) · 推荐优化

模板字段表对整批点恒定，可改为分段读写。

源码中的遍历范围为 `i < cloud_out.size()`。

**批量操作**　分批抽取和重排固定类型的公共字段。

**验收**　按同型与异型、聚类内原顺序、颜色字段别名及未覆盖字段分别对照。

## `detail::FieldCaster::operator ()`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/conversions.h#L129) · 推荐优化

精确匹配时直接返回，类型不同才在语句宏内逐行转换，能按源与目标步距合批。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/conversions.h#L129)中的 `const auto& field : fields_` 核对批量边界。

调用位置见[`fromPCLPointCloud2`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/conversions.h#L228)。

同名同型字段先返回。

匹配到同名异型且计数兼容时，按源类型分流。

语句宏沿 msg_.height、msg_.width、字段元素数三层遍历。

行首按 row_step，源按 point_step，目标按 sizeof(PointT) 前进。

**批量操作**　按行跨点执行标量类型转换。

由 [fromPCLPointCloud2](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/conversions.h#L291) 在复制之后调用，核对零 count 的兼容判断、源行尾填充、转换告警次数和越界数值回退。

**验收**　同名异型、count 为零的标量兼容、数组、行填充、精度损失提示和超界回退。

## `fromPCLPointCloud2`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/conversions.h#L228) · 推荐优化

保留整块和整行 memcpy，仅把多字段映射的小块复制按点批处理，类型转换另交 FieldCaster。

源码中的主要遍历范围为 `i < msg.height`、`row < msg.height`、`col < msg.width`、`field_map`。

**批量操作**　按字段映射分批解包并转换数值。

**相关计算**　[`detail::FieldCaster::operator ()`](layout.md#detailfieldcasteroperator-)。

**验收**　分别验证整块、带行尾填充、多字段和混合转换，比较所有字段、尺寸及稠密标志。

## `toPCLPointCloud2(const PointCloud<PointT>& cloud, PCLPointCloud2& msg, bool padding)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/conversions.h#L371) · 推荐优化

字段偏移对整批记录固定，布局不同时可合并字段提取和交织写入，连续整块复制照旧。

源码中的主要遍历范围为 `i<msg.fields.size()`、`cloud_data<end`。

**批量操作**　写消息时分批去除点内填充。

**验收**　有填充的直接复制保持，比较字段偏移、步长和完整数据。

## `toPCLPointCloud2(const CloudT& cloud, PCLImage& msg)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/conversions.h#L441) · 推荐优化

相邻点的颜色偏移相同，能直接交错写图像。

源码中的主要遍历范围为 `y < cloud.height`、`x < cloud.width`。

**批量操作**　批量抽出打包颜色中的三个字节。

**验收**　核对字节顺序与缺字段错误，保留原输入行寻址。

## `toPCLPointCloud2(const PCLPointCloud2& cloud, PCLImage& msg)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/conversions.h#L475) · 推荐优化

相邻点的颜色偏移相同，能直接交错写图像。

源码中的主要遍历范围为 `y < cloud.height`、`x < cloud.width`。

**批量操作**　批量抽出打包颜色中的三个字节。

**验收**　核对字节顺序与缺字段错误，保留原输入行寻址。

## `PointCloud::PointCloud（Indices）`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_cloud.h#L186) · 推荐优化

已给定下标次序，固定记录布局允许分块聚集后连续写出，先覆盖连续段，再量乱序代价。

**批量操作**　成批聚集非连续点记录并保持输入次序。

构造时按 indices.size() 分配，输出宽为下标个数且高为一，保留原 header、传感器和稠密标志。

**验收**　固定点型，以重复、逆序和连续下标核对点记录、尺寸、元数据与拷贝次数。

## `PCLPointCloud2::concatenate`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/PCLPointCloud2.cpp#L48) · 推荐优化

字段偏移对整批记录固定，布局不同时可合并字段提取和交织写入，连续整块复制照旧。

源码中的主要遍历范围为 `i < cloud1.fields.size() && j < cloud2.fields.size()`、`cp < size2`、`valid_fields`。

**批量操作**　对不同填充方式的点记录批量重排有效字段。

**验收**　同布局保留整段插入，核对跳过填充、颜色别名、大小端错误和时间戳。

## `getRejectedQueryIndices`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/correspondence.cpp#L45) · 推荐优化

后表为空时只提取前表，否则两组查询号都能按步长抽取，排序开关与集合差保留。

源码中的主要遍历范围为 `i < nr_correspondences_before`、`i < nr_correspondences_after`。

**批量操作**　按步长抽取筛选前后对应表的查询下标。

先表为空时只清空结果。

后表为空时按原次序返回，双表非空时 set_difference 按有序多重集处理，不可按唯一集合去重。

**验收**　保留后表为空的直返、排序开关和重复计数。

## `concatenateFields(PCLPointCloud2)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/io.cpp#L68) · 推荐优化

字段偏移对整批记录固定，布局不同时可合并字段提取和交织写入，连续整块复制照旧。

源码中的主要遍历范围为 `cloud1.fields`、`i < cloud1_fields_sorted.size()`、`cloud2.fields`、`next_valid_field < cloud1_fields_sorted.size()`、`i < cloud1_unique_fields.size()`。

**批量操作**　按固定偏移在消息与目标布局间批量搬移字段。

**验收**　检查坐标顺序、行列尺寸与附加字段，未知布局回退。

## `getPointCloudAsEigen`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/io.cpp#L213) · 推荐优化

字段定位后每条记录执行相同的小块读写。

源码中的遍历范围为 `i < npts`。

**批量操作**　按固定偏移在消息与目标布局间批量搬移字段。

**验收**　检查坐标顺序、行列尺寸与附加字段，未知布局回退。

## `getEigenAsPointCloud`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/io.cpp#L255) · 推荐优化

字段定位后每条记录执行相同的小块读写。

源码中的遍历范围为 `i < npts`。

**批量操作**　按固定偏移在消息与目标布局间批量搬移字段。

**验收**　检查坐标顺序、行列尺寸与附加字段，未知布局回退。

## `copyPointCloud(PCLPointCloud2, Indices)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/io.cpp#L302) · 推荐优化

已给定下标次序，固定记录布局允许分块聚集后连续写出，先覆盖连续段，再量乱序代价。

源码中的遍历范围为 `i < indices.size()`。

**批量操作**　按下标聚集定长点并连续写出。

**验收**　保留相同长度走整云复制的原分流、重复下标、聚类顺序和完整填充。

## `copyPointCloud(PCLPointCloud2, aligned_allocator)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/io.cpp#L325) · 推荐优化

已给定下标次序，固定记录布局允许分块聚集后连续写出，先覆盖连续段，再量乱序代价。

源码中的遍历范围为 `i < indices.size()`。

**批量操作**　按下标聚集定长点并连续写出。

**验收**　保留相同长度走整云复制的原分流、重复下标、聚类顺序和完整填充。

## 本页定义

`common/include/pcl/PCLPointCloud2.h`

- [`static bool pcl::PCLPointCloud2::concatenate (const PCLPointCloud2 &cloud1, const PCLPointCloud2 &cloud2, PCLPointCloud2 &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/PCLPointCloud2.h#L63)，参数适配或转发，共用同一结果。
- [`inline PCLPointCloud2 pcl::PCLPointCloud2::operator + (const PCLPointCloud2& rhs)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/PCLPointCloud2.h#L83)，参数适配或转发，共用同一结果。

`common/include/pcl/common/impl/io.hpp`

- [`template <typename PointInT, typename PointOutT> void pcl::detail::copyPointCloudMemcpy (const pcl::PointCloud<PointInT> &cloud_in, pcl::PointCloud<PointOutT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/io.hpp#L261)，代表函数。
- [`template <typename PointT> void pcl::detail::copyPointCloudMemcpy (const pcl::PointCloud<PointT> &cloud_in, pcl::PointCloud<PointT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/io.hpp#L271)，整云分流或同型复制。
- [`template <typename PointInT, typename PointOutT> void pcl::copyPointCloud (const pcl::PointCloud<PointInT> &cloud_in, pcl::PointCloud<PointOutT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/io.hpp#L281)，整云分流或同型复制。
- [`template <typename PointT, typename IndicesVectorAllocator> void pcl::copyPointCloud (const pcl::PointCloud<PointT> &cloud_in, const IndicesAllocator< IndicesVectorAllocator> &indices, pcl::PointCloud<PointT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/io.hpp#L299)，代表函数。
- [`template <typename PointInT, typename PointOutT, typename IndicesVectorAllocator> void pcl::copyPointCloud (const pcl::PointCloud<PointInT> &cloud_in, const IndicesAllocator< IndicesVectorAllocator> &indices, pcl::PointCloud<PointOutT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/io.hpp#L327)，代表函数。
- [`template <typename PointT> void pcl::copyPointCloud (const pcl::PointCloud<PointT> &cloud_in, const pcl::PointIndices &indices, pcl::PointCloud<PointT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/io.hpp#L347)，参数适配或转发，共用同一结果。
- [`template <typename PointInT, typename PointOutT> void pcl::copyPointCloud (const pcl::PointCloud<PointInT> &cloud_in, const pcl::PointIndices &indices, pcl::PointCloud<PointOutT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/io.hpp#L356)，参数适配或转发，共用同一结果。
- [`template <typename PointT> void pcl::copyPointCloud (const pcl::PointCloud<PointT> &cloud_in, const std::vector<pcl::PointIndices> &indices, pcl::PointCloud<PointT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/io.hpp#L365)，代表函数。
- [`template <typename PointInT, typename PointOutT> void pcl::copyPointCloud (const pcl::PointCloud<PointInT> &cloud_in, const std::vector<pcl::PointIndices> &indices, pcl::PointCloud<PointOutT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/io.hpp#L404)，代表函数。
- [`template <typename PointIn1T, typename PointIn2T, typename PointOutT> void pcl::concatenateFields (const pcl::PointCloud<PointIn1T> &cloud1_in, const pcl::PointCloud<PointIn2T> &cloud2_in, pcl::PointCloud<PointOutT> &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/impl/io.hpp#L442)，代表函数。

`common/include/pcl/common/io.h`

- [`inline bool pcl::concatenate (const pcl::PCLPointCloud2 &cloud1, const pcl::PCLPointCloud2 &cloud2, pcl::PCLPointCloud2 &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/common/io.h#L333)，参数适配或转发，共用同一结果。

`common/include/pcl/conversions.h`

- [`template<typename Tag> void pcl::detail::FieldCaster::operator () ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/conversions.h#L129)，代表函数。
- [`template <typename PointT> void pcl::fromPCLPointCloud2 (const pcl::PCLPointCloud2& msg, pcl::PointCloud<PointT>& cloud, const MsgFieldMap& field_map, const std::uint8_t* msg_data)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/conversions.h#L228)，代表函数。
- [`template <typename PointT> void pcl::fromPCLPointCloud2 (const pcl::PCLPointCloud2& msg, pcl::PointCloud<PointT>& cloud, const MsgFieldMap& field_map)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/conversions.h#L308)，参数适配或转发，共用同一结果。
- [`template<typename PointT> void pcl::fromPCLPointCloud2 (const pcl::PCLPointCloud2& msg, pcl::PointCloud<PointT>& cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/conversions.h#L319)，参数适配或转发，共用同一结果。
- [`template<typename PointT> void pcl::toPCLPointCloud2 (const pcl::PointCloud<PointT>& cloud, pcl::PCLPointCloud2& msg, bool padding)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/conversions.h#L371)，代表函数。
- [`template<typename PointT> void pcl::toPCLPointCloud2 (const pcl::PointCloud<PointT>& cloud, pcl::PCLPointCloud2& msg)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/conversions.h#L429)，参数适配或转发，共用同一结果。
- [`template<typename CloudT> void pcl::toPCLPointCloud2 (const CloudT& cloud, pcl::PCLImage& msg)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/conversions.h#L441)，代表函数。
- [`inline void pcl::toPCLPointCloud2 (const pcl::PCLPointCloud2& cloud, pcl::PCLImage& msg)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/conversions.h#L475)，代表函数。

`common/include/pcl/point_cloud.h`

- [`pcl::PointCloud::PointCloud (const PointCloud<PointT> &pc, const Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_cloud.h#L186)，代表函数。

`common/src/PCLPointCloud2.cpp`

- [`bool pcl::PCLPointCloud2::concatenate (pcl::PCLPointCloud2 &cloud1, const pcl::PCLPointCloud2 &cloud2)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/PCLPointCloud2.cpp#L48)，代表函数。
- [`pcl::PCLPointCloud2& pcl::PCLPointCloud2::operator += (const PCLPointCloud2& rhs)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/PCLPointCloud2.cpp#L166)，参数适配或转发，共用同一结果。

`common/src/correspondence.cpp`

- [`void pcl::getRejectedQueryIndices (const pcl::Correspondences &correspondences_before, const pcl::Correspondences &correspondences_after, Indices& indices, bool presorting_required)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/correspondence.cpp#L45)，代表函数。

`common/src/io.cpp`

- [`bool pcl::concatenateFields (const pcl::PCLPointCloud2 &cloud1, const pcl::PCLPointCloud2 &cloud2, pcl::PCLPointCloud2 &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/io.cpp#L68)，代表函数。
- [`bool pcl::getPointCloudAsEigen (const pcl::PCLPointCloud2 &in, Eigen::MatrixXf &out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/io.cpp#L213)，代表函数。
- [`bool pcl::getEigenAsPointCloud (Eigen::MatrixXf &in, pcl::PCLPointCloud2 &out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/io.cpp#L255)，代表函数。
- [`void pcl::copyPointCloud ( const pcl::PCLPointCloud2 &cloud_in, const Indices &indices, pcl::PCLPointCloud2 &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/io.cpp#L302)，代表函数。
- [`void pcl::copyPointCloud ( const pcl::PCLPointCloud2 &cloud_in, const IndicesAllocator< Eigen::aligned_allocator<index_t> > &indices, pcl::PCLPointCloud2 &cloud_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/io.cpp#L325)，代表函数。
