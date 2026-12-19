# 不做优化

本组共 1266 个函数定义

[模块总览](report.md) · [逐文件覆盖](coverage.md)

## io/include/pcl/compression/color_coding.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::octree::ColorCoding::ColorCoding () = default` | [`io/include/pcl/compression/color_coding.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/color_coding.h#L69) | — | 显式默认定义，未提供自有计算体。 |
| `virtual pcl::octree::ColorCoding::~ColorCoding () = default` | [`io/include/pcl/compression/color_coding.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/color_coding.h#L72) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::octree::ColorCoding::setBitDepth (unsigned char bitDepth_arg)` | [`io/include/pcl/compression/color_coding.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/color_coding.h#L78) | — | 仅更新 `colorBitReduction_`，无逐项遍历。 |
| `inline unsigned char pcl::octree::ColorCoding::getBitDepth ()` | [`io/include/pcl/compression/color_coding.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/color_coding.h#L88) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::octree::ColorCoding::setVoxelCount (unsigned int voxelCount_arg)` | [`io/include/pcl/compression/color_coding.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/color_coding.h#L97) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `inline void pcl::octree::ColorCoding::setPointCount (unsigned int pointCount_arg)` | [`io/include/pcl/compression/color_coding.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/color_coding.h#L106) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `void pcl::octree::ColorCoding::initializeEncoding ()` | [`io/include/pcl/compression/color_coding.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/color_coding.h#L115) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `void pcl::octree::ColorCoding::initializeDecoding ()` | [`io/include/pcl/compression/color_coding.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/color_coding.h#L125) | — | 本层调用 `begin`，没有独立的批量读写。 |
| `std::vector<char>& pcl::octree::ColorCoding::getAverageDataVector ()` | [`io/include/pcl/compression/color_coding.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/color_coding.h#L135) | — | 仅返回 `pointAvgColorDataVector_` 的当前值。 |
| `std::vector<char>& pcl::octree::ColorCoding::getDifferentialDataVector ()` | [`io/include/pcl/compression/color_coding.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/color_coding.h#L143) | — | 仅返回 `pointDiffColorDataVector_` 的当前值。 |
| `void pcl::octree::ColorCoding::setDefaultColor (PointCloudPtr outputCloud_arg, std::size_t beginIdx_arg, std::size_t endIdx_arg, unsigned char rgba_offset_arg)` | [`io/include/pcl/compression/color_coding.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/color_coding.h#L343) | — | 仅重复写同一默认颜色，属于常量填充。 |

## io/include/pcl/compression/entropy_range_coder.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::AdaptiveRangeCoder::AdaptiveRangeCoder () = default` | [`io/include/pcl/compression/entropy_range_coder.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/entropy_range_coder.h#L71) | — | 显式默认定义，未提供自有计算体。 |
| `virtual pcl::AdaptiveRangeCoder::~AdaptiveRangeCoder () = default` | [`io/include/pcl/compression/entropy_range_coder.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/entropy_range_coder.h#L74) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::StaticRangeCoder::StaticRangeCoder ()` | [`io/include/pcl/compression/entropy_range_coder.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/entropy_range_coder.h#L115) | — | 函数体为空，仅保留接口或初始化列表。 |
| `virtual pcl::StaticRangeCoder::~StaticRangeCoder () = default` | [`io/include/pcl/compression/entropy_range_coder.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/entropy_range_coder.h#L121) | — | 显式默认定义，未提供自有计算体。 |

## io/include/pcl/compression/impl/entropy_range_coder.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `unsigned long pcl::AdaptiveRangeCoder::encodeCharVectorToStream (const std::vector<char>& inputByteVector_arg, std::ostream& outputByteStream_arg)` | [`io/include/pcl/compression/impl/entropy_range_coder.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/impl/entropy_range_coder.hpp#L50) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `unsigned long pcl::AdaptiveRangeCoder::decodeStreamToCharVector (std::istream& inputByteStream_arg, std::vector<char>& outputByteVector_arg)` | [`io/include/pcl/compression/impl/entropy_range_coder.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/impl/entropy_range_coder.hpp#L128) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `unsigned long pcl::StaticRangeCoder::encodeIntVectorToStream (std::vector<unsigned int>& inputIntVector_arg, std::ostream& outputByteStream_arg)` | [`io/include/pcl/compression/impl/entropy_range_coder.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/impl/entropy_range_coder.hpp#L220) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `unsigned long pcl::StaticRangeCoder::decodeStreamToIntVector (std::istream& inputByteStream_arg, std::vector<unsigned int>& outputIntVector_arg)` | [`io/include/pcl/compression/impl/entropy_range_coder.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/impl/entropy_range_coder.hpp#L351) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `unsigned long pcl::StaticRangeCoder::encodeCharVectorToStream (const std::vector<char>& inputByteVector_arg, std::ostream& outputByteStream_arg)` | [`io/include/pcl/compression/impl/entropy_range_coder.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/impl/entropy_range_coder.hpp#L441) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `unsigned long pcl::StaticRangeCoder::decodeStreamToCharVector (std::istream& inputByteStream_arg, std::vector<char>& outputByteVector_arg)` | [`io/include/pcl/compression/impl/entropy_range_coder.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/impl/entropy_range_coder.hpp#L539) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |

## io/include/pcl/compression/impl/octree_pointcloud_compression.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template<typename PointT, typename LeafT, typename BranchT, typename OctreeT> void pcl::io::OctreePointCloudCompression< PointT, LeafT, BranchT, OctreeT>::encodePointCloud ( const PointCloudConstPtr &cloud_arg, std::ostream& compressed_tree_data_out_arg)` | [`io/include/pcl/compression/impl/octree_pointcloud_compression.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/impl/octree_pointcloud_compression.hpp#L53) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template<typename PointT, typename LeafT, typename BranchT, typename OctreeT> void pcl::io::OctreePointCloudCompression<PointT, LeafT, BranchT, OctreeT>::decodePointCloud ( std::istream& compressed_tree_data_in_arg, PointCloudPtr &cloud_arg)` | [`io/include/pcl/compression/impl/octree_pointcloud_compression.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/impl/octree_pointcloud_compression.hpp#L174) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template<typename PointT, typename LeafT, typename BranchT, typename OctreeT> void pcl::io::OctreePointCloudCompression<PointT, LeafT, BranchT, OctreeT>::entropyEncoding (std::ostream& compressed_tree_data_out_arg)` | [`io/include/pcl/compression/impl/octree_pointcloud_compression.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/impl/octree_pointcloud_compression.hpp#L251) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template<typename PointT, typename LeafT, typename BranchT, typename OctreeT> void pcl::io::OctreePointCloudCompression<PointT, LeafT, BranchT, OctreeT>::entropyDecoding (std::istream& compressed_tree_data_in_arg)` | [`io/include/pcl/compression/impl/octree_pointcloud_compression.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/impl/octree_pointcloud_compression.hpp#L311) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template<typename PointT, typename LeafT, typename BranchT, typename OctreeT> void pcl::io::OctreePointCloudCompression<PointT, LeafT, BranchT, OctreeT>::writeFrameHeader (std::ostream& compressed_tree_data_out_arg)` | [`io/include/pcl/compression/impl/octree_pointcloud_compression.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/impl/octree_pointcloud_compression.hpp#L368) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template<typename PointT, typename LeafT, typename BranchT, typename OctreeT> void pcl::io::OctreePointCloudCompression<PointT, LeafT, BranchT, OctreeT>::syncToHeader ( std::istream& compressed_tree_data_in_arg)` | [`io/include/pcl/compression/impl/octree_pointcloud_compression.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/impl/octree_pointcloud_compression.hpp#L415) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `template<typename PointT, typename LeafT, typename BranchT, typename OctreeT> void pcl::io::OctreePointCloudCompression<PointT, LeafT, BranchT, OctreeT>::readFrameHeader ( std::istream& compressed_tree_data_in_arg)` | [`io/include/pcl/compression/impl/octree_pointcloud_compression.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/impl/octree_pointcloud_compression.hpp#L430) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template<typename PointT, typename LeafT, typename BranchT, typename OctreeT> void pcl::io::OctreePointCloudCompression<PointT, LeafT, BranchT, OctreeT>::serializeTreeCallback ( LeafT &leaf_arg, const OctreeKey & key_arg)` | [`io/include/pcl/compression/impl/octree_pointcloud_compression.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/impl/octree_pointcloud_compression.hpp#L471) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template<typename PointT, typename LeafT, typename BranchT, typename OctreeT> void pcl::io::OctreePointCloudCompression<PointT, LeafT, BranchT, OctreeT>::deserializeTreeCallback (LeafT&, const OctreeKey& key_arg)` | [`io/include/pcl/compression/impl/octree_pointcloud_compression.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/impl/octree_pointcloud_compression.hpp#L506) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |

## io/include/pcl/compression/impl/organized_pointcloud_compression.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template<typename PointT> void pcl::io::OrganizedPointCloudCompression<PointT>::encodePointCloud (const PointCloudConstPtr &cloud_arg, std::ostream& compressedDataOut_arg, bool doColorEncoding, bool convertToMono, bool bShowStatistics_arg, int pngLevel_arg)` | [`io/include/pcl/compression/impl/organized_pointcloud_compression.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/impl/organized_pointcloud_compression.hpp#L57) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template<typename PointT> bool pcl::io::OrganizedPointCloudCompression<PointT>::decodePointCloud (std::istream& compressedDataIn_arg, PointCloudPtr &cloud_arg, bool bShowStatistics_arg)` | [`io/include/pcl/compression/impl/organized_pointcloud_compression.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/impl/organized_pointcloud_compression.hpp#L268) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |

## io/include/pcl/compression/octree_pointcloud_compression.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::io::OctreePointCloudCompression::OctreePointCloudCompression (compression_Profiles_e compressionProfile_arg = MED_RES_ONLINE_COMPRESSION_WITH_COLOR, bool showStatistics_arg = false, const double pointResolution_arg = 0.001, const double octreeResolution_arg = 0.01, bool doVoxelGridDownDownSampling_arg = false, const unsigned int iFrameRate_arg = 30, bool doColorEncoding_arg = true, const unsigned char colorBitResolution_arg = 6)` | [`io/include/pcl/compression/octree_pointcloud_compression.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/octree_pointcloud_compression.h#L96) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::io::OctreePointCloudCompression::~OctreePointCloudCompression () override = default` | [`io/include/pcl/compression/octree_pointcloud_compression.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/octree_pointcloud_compression.h#L120) | — | 显式默认定义，未提供自有计算体。 |
| `void pcl::io::OctreePointCloudCompression::initialization ()` | [`io/include/pcl/compression/octree_pointcloud_compression.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/octree_pointcloud_compression.h#L123) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::io::OctreePointCloudCompression::addPointIdx (const uindex_t pointIdx_arg) override` | [`io/include/pcl/compression/octree_pointcloud_compression.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/octree_pointcloud_compression.h#L156) | — | 本层调用 `addPointIdx`，没有独立的批量读写。 |
| `inline void pcl::io::OctreePointCloudCompression::setOutputCloud (const PointCloudPtr &cloud_arg)` | [`io/include/pcl/compression/octree_pointcloud_compression.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/octree_pointcloud_compression.h#L166) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline PointCloudPtr pcl::io::OctreePointCloudCompression::getOutputCloud () const` | [`io/include/pcl/compression/octree_pointcloud_compression.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/octree_pointcloud_compression.h#L178) | — | 仅返回 `output_` 的当前值。 |

## io/include/pcl/compression/organized_pointcloud_compression.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::io::OrganizedPointCloudCompression::OrganizedPointCloudCompression () = default` | [`io/include/pcl/compression/organized_pointcloud_compression.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/organized_pointcloud_compression.h#L63) | — | 显式默认定义，未提供自有计算体。 |
| `virtual pcl::io::OrganizedPointCloudCompression::~OrganizedPointCloudCompression () = default` | [`io/include/pcl/compression/organized_pointcloud_compression.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/organized_pointcloud_compression.h#L66) | — | 显式默认定义，未提供自有计算体。 |

## io/include/pcl/compression/point_coding.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::octree::PointCoding::PointCoding () = default` | [`io/include/pcl/compression/point_coding.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/point_coding.h#L65) | — | 显式默认定义，未提供自有计算体。 |
| `virtual pcl::octree::PointCoding::~PointCoding () = default` | [`io/include/pcl/compression/point_coding.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/point_coding.h#L68) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::octree::PointCoding::setPrecision (float precision_arg)` | [`io/include/pcl/compression/point_coding.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/point_coding.h#L74) | — | 仅更新 `pointCompressionResolution_`，无逐项遍历。 |
| `inline float pcl::octree::PointCoding::getPrecision ()` | [`io/include/pcl/compression/point_coding.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/point_coding.h#L83) | — | 仅返回 `pointCompressionResolution_` 的当前值。 |
| `inline void pcl::octree::PointCoding::setPointCount (unsigned int pointCount_arg)` | [`io/include/pcl/compression/point_coding.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/point_coding.h#L92) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `void pcl::octree::PointCoding::initializeEncoding ()` | [`io/include/pcl/compression/point_coding.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/point_coding.h#L99) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `void pcl::octree::PointCoding::initializeDecoding ()` | [`io/include/pcl/compression/point_coding.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/point_coding.h#L106) | — | 仅更新 `pointDiffDataVectorIterator_`，无逐项遍历。 |
| `std::vector<char>& pcl::octree::PointCoding::getDifferentialDataVector ()` | [`io/include/pcl/compression/point_coding.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/point_coding.h#L113) | — | 仅返回 `pointDiffDataVector_` 的当前值。 |

## io/include/pcl/io/ascii_io.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `void pcl::ASCIIReader::setExtension (const std::string &ext)` | [`io/include/pcl/io/ascii_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ascii_io.h#L127) | — | 仅更新 `extension_`，无逐项遍历。 |

## io/include/pcl/io/buffers.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline std::size_t pcl::io::Buffer::size () const` | [`io/include/pcl/io/buffers.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/buffers.h#L85) | — | 仅返回 `size_` 的当前值。 |

## io/include/pcl/io/depth_sense/depth_sense_device_manager.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `static Ptr& pcl::io::depth_sense::DepthSenseDeviceManager::getInstance ()` | [`io/include/pcl/io/depth_sense/depth_sense_device_manager.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/depth_sense/depth_sense_device_manager.h#L69) | — | 本层调用 `lock`，没有独立的批量读写。 |
| `inline std::size_t pcl::io::depth_sense::DepthSenseDeviceManager::getNumDevices ()` | [`io/include/pcl/io/depth_sense/depth_sense_device_manager.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/depth_sense/depth_sense_device_manager.h#L83) | — | 本层调用 `getDevices`，没有独立的批量读写。 |
| `inline bool pcl::io::depth_sense::DepthSenseDeviceManager::isCaptured (const std::string& sn) const` | [`io/include/pcl/io/depth_sense/depth_sense_device_manager.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/depth_sense/depth_sense_device_manager.h#L129) | — | 本层调用 `count`，没有独立的批量读写。 |

## io/include/pcl/io/depth_sense_grabber.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `virtual std::string pcl::DepthSenseGrabber::getName () const` | [`io/include/pcl/io/depth_sense_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/depth_sense_grabber.h#L106) | — | 本层调用 `string`，没有独立的批量读写。 |

## io/include/pcl/io/dinast_grabber.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `std::string pcl::DinastGrabber::getName () const override` | [`io/include/pcl/io/dinast_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/dinast_grabber.h#L82) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |

## io/include/pcl/io/file_grabber.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `virtual pcl::FileGrabber::~FileGrabber () = default` | [`io/include/pcl/io/file_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/file_grabber.h#L58) | — | 显式默认定义，未提供自有计算体。 |
| `virtual const typename pcl::PointCloud<PointT>::ConstPtr pcl::FileGrabber::at (std::size_t idx) const` | [`io/include/pcl/io/file_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/file_grabber.h#L74) | — | 本层调用 `size`，没有独立的批量读写。 |

## io/include/pcl/io/file_io.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::FileReader::FileReader() = default` | [`io/include/pcl/io/file_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/file_io.h#L60) | — | 显式默认定义，未提供自有计算体。 |
| `virtual pcl::FileReader::~FileReader() = default` | [`io/include/pcl/io/file_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/file_io.h#L62) | — | 显式默认定义，未提供自有计算体。 |
| `int pcl::FileReader::read (const std::string &file_name, pcl::PCLPointCloud2 &cloud, const int offset = 0)` | [`io/include/pcl/io/file_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/file_io.h#L123) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template<typename PointT> inline int pcl::FileReader::read (const std::string &file_name, pcl::PointCloud<PointT> &cloud, const int offset =0)` | [`io/include/pcl/io/file_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/file_io.h#L141) | — | 本层调用 `read`，没有独立的批量读写。 |
| `pcl::FileWriter::FileWriter () = default` | [`io/include/pcl/io/file_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/file_io.h#L166) | — | 显式默认定义，未提供自有计算体。 |
| `virtual pcl::FileWriter::~FileWriter () = default` | [`io/include/pcl/io/file_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/file_io.h#L169) | — | 显式默认定义，未提供自有计算体。 |
| `inline int pcl::FileWriter::write (const std::string &file_name, const pcl::PCLPointCloud2::ConstPtr &cloud, const Eigen::Vector4f &origin = Eigen::Vector4f::Zero (), const Eigen::Quaternionf &orientation = Eigen::Quaternionf::Identity (), const bool binary = false)` | [`io/include/pcl/io/file_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/file_io.h#L193) | — | 本层调用 `write`，没有独立的批量读写。 |
| `template<typename PointT> inline int pcl::FileWriter::write (const std::string &file_name, const pcl::PointCloud<PointT> &cloud, const bool binary = false)` | [`io/include/pcl/io/file_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/file_io.h#L208) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template <typename Type> inline std::enable_if_t<std::is_floating_point<Type>::value> pcl::copyValueString (const pcl::PCLPointCloud2 &cloud, const pcl::index_t point_index, const int point_size, const unsigned int field_idx, const unsigned int fields_count, std::ostream &stream)` | [`io/include/pcl/io/file_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/file_io.h#L235) | — | 按流或文件接口处理单次输入输出，顺序由格式约定决定。 |
| `template <typename Type> inline std::enable_if_t<std::is_integral<Type>::value> pcl::copyValueString (const pcl::PCLPointCloud2 &cloud, const pcl::index_t point_index, const int point_size, const unsigned int field_idx, const unsigned int fields_count, std::ostream &stream)` | [`io/include/pcl/io/file_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/file_io.h#L252) | — | 按流或文件接口处理单次输入输出，顺序由格式约定决定。 |
| `template <> inline void pcl::copyValueString<std::int8_t> (const pcl::PCLPointCloud2 &cloud, const pcl::index_t point_index, const int point_size, const unsigned int field_idx, const unsigned int fields_count, std::ostream &stream)` | [`io/include/pcl/io/file_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/file_io.h#L266) | — | 按流或文件接口处理单次输入输出，顺序由格式约定决定。 |
| `template <> inline void pcl::copyValueString<std::uint8_t> (const pcl::PCLPointCloud2 &cloud, const pcl::index_t point_index, const int point_size, const unsigned int field_idx, const unsigned int fields_count, std::ostream &stream)` | [`io/include/pcl/io/file_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/file_io.h#L280) | — | 按流或文件接口处理单次输入输出，顺序由格式约定决定。 |
| `template <typename Type> inline std::enable_if_t<std::is_floating_point<Type>::value, bool> pcl::isValueFinite (const pcl::PCLPointCloud2 &cloud, const pcl::index_t point_index, const int point_size, const unsigned int field_idx, const unsigned int fields_count)` | [`io/include/pcl/io/file_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/file_io.h#L304) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename Type> inline std::enable_if_t<std::is_integral<Type>::value, bool> pcl::isValueFinite (const pcl::PCLPointCloud2& , const pcl::index_t , const int , const unsigned int , const unsigned int )` | [`io/include/pcl/io/file_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/file_io.h#L317) | — | 仅返回 `true` 的当前值。 |
| `template <typename Type> inline void pcl::detail::copyStringValue(const std::string& st, pcl::PCLPointCloud2& cloud, pcl::index_t point_index, unsigned int field_idx, unsigned int fields_count, std::istringstream& is)` | [`io/include/pcl/io/file_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/file_io.h#L330) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <> inline void pcl::detail::copyStringValue<std::int8_t>(const std::string& st, pcl::PCLPointCloud2& cloud, pcl::index_t point_index, unsigned int field_idx, unsigned int fields_count, std::istringstream& is)` | [`io/include/pcl/io/file_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/file_io.h#L357) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <> inline void pcl::detail::copyStringValue<std::uint8_t>(const std::string& st, pcl::PCLPointCloud2& cloud, pcl::index_t point_index, unsigned int field_idx, unsigned int fields_count, std::istringstream& is)` | [`io/include/pcl/io/file_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/file_io.h#L382) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename Type> inline void pcl::copyStringValue (const std::string &st, pcl::PCLPointCloud2 &cloud, pcl::index_t point_index, unsigned int field_idx, unsigned int fields_count)` | [`io/include/pcl/io/file_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/file_io.h#L419) | — | 本层调用 `imbue`，没有独立的批量读写。 |
| `template <typename Type> inline void pcl::copyStringValue (const std::string &st, pcl::PCLPointCloud2 &cloud, pcl::index_t point_index, unsigned int field_idx, unsigned int fields_count, std::istringstream& is)` | [`io/include/pcl/io/file_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/file_io.h#L439) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## io/include/pcl/io/grabber.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::Grabber::Grabber() = default` | [`io/include/pcl/io/grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/grabber.h#L65) | — | 显式默认定义，未提供自有计算体。 |
| `Grabber(pcl::Grabber::Grabber&&) = default` | [`io/include/pcl/io/grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/grabber.h#L80) | — | 显式默认定义，未提供自有计算体。 |
| `Grabber& pcl::Grabber::operator=(Grabber&&) = default` | [`io/include/pcl/io/grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/grabber.h#L85) | — | 显式默认定义，未提供自有计算体。 |
| `virtual inline pcl::Grabber::~Grabber () noexcept = default` | [`io/include/pcl/io/grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/grabber.h#L88) | — | 显式默认定义，未提供自有计算体。 |
| `virtual void pcl::Grabber::signalsChanged ()` | [`io/include/pcl/io/grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/grabber.h#L140) | — | 函数体为空，仅保留接口或初始化列表。 |
| `bool pcl::Grabber::toggle ()` | [`io/include/pcl/io/grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/grabber.h#L172) | — | 本层调用 `isRunning`，没有独立的批量读写。 |
| `template<typename T> boost::signals2::signal<T>* pcl::Grabber::find_signal () const noexcept` | [`io/include/pcl/io/grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/grabber.h#L185) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template<typename T> void pcl::Grabber::disconnect_all_slots ()` | [`io/include/pcl/io/grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/grabber.h#L198) | — | 本层调用 `disconnect_all_slots`，没有独立的批量读写。 |
| `template<typename T> void pcl::Grabber::block_signal ()` | [`io/include/pcl/io/grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/grabber.h#L208) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `template<typename T> void pcl::Grabber::unblock_signal ()` | [`io/include/pcl/io/grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/grabber.h#L216) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `void pcl::Grabber::block_signals ()` | [`io/include/pcl/io/grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/grabber.h#L224) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `void pcl::Grabber::unblock_signals ()` | [`io/include/pcl/io/grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/grabber.h#L232) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `template<typename T> int pcl::Grabber::num_slots () const noexcept` | [`io/include/pcl/io/grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/grabber.h#L240) | — | 本层调用 `num_slots`，没有独立的批量读写。 |
| `template<typename T> boost::signals2::signal<T>* pcl::Grabber::createSignal ()` | [`io/include/pcl/io/grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/grabber.h#L251) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `pcl::Grabber::createSignal::DefferedPtr::operator std::unique_ptr<Base>() const` | [`io/include/pcl/io/grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/grabber.h#L262) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template<typename T> boost::signals2::connection pcl::Grabber::registerCallback (const std::function<T> & callback)` | [`io/include/pcl/io/grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/grabber.h#L287) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template<typename T> bool pcl::Grabber::providesCallback () const noexcept` | [`io/include/pcl/io/grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/grabber.h#L308) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## io/include/pcl/io/hdl_grabber.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template<typename IterT> void pcl::HDLGrabber::setLaserColorRGB (const IterT& begin, const IterT& end)` | [`io/include/pcl/io/hdl_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/hdl_grabber.h#L161) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |

## io/include/pcl/io/ifs_io.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::IFSReader::IFSReader () = default` | [`io/include/pcl/io/ifs_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ifs_io.h#L56) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::IFSReader::~IFSReader () = default` | [`io/include/pcl/io/ifs_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ifs_io.h#L58) | — | 显式默认定义，未提供自有计算体。 |
| `template<typename PointT> int pcl::IFSReader::read (const std::string &file_name, pcl::PointCloud<PointT> &cloud)` | [`io/include/pcl/io/ifs_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ifs_io.h#L122) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `pcl::IFSWriter::IFSWriter() = default` | [`io/include/pcl/io/ifs_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ifs_io.h#L145) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::IFSWriter::~IFSWriter() = default` | [`io/include/pcl/io/ifs_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ifs_io.h#L146) | — | 显式默认定义，未提供自有计算体。 |
| `template<typename PointT> int pcl::IFSWriter::write (const std::string &file_name, const pcl::PointCloud<PointT> &cloud, const std::string &cloud_name = "cloud")` | [`io/include/pcl/io/ifs_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ifs_io.h#L170) | — | 本层调用 `write`，没有独立的批量读写。 |
| `inline int pcl::io::loadIFSFile (const std::string &file_name, pcl::PCLPointCloud2 &cloud)` | [`io/include/pcl/io/ifs_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ifs_io.h#L189) | — | 本层调用 `read`，没有独立的批量读写。 |
| `template<typename PointT> inline int pcl::io::loadIFSFile (const std::string &file_name, pcl::PointCloud<PointT> &cloud)` | [`io/include/pcl/io/ifs_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ifs_io.h#L204) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `inline int pcl::io::loadIFSFile (const std::string &file_name, pcl::PolygonMesh &mesh)` | [`io/include/pcl/io/ifs_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ifs_io.h#L218) | — | 本层调用 `read`，没有独立的批量读写。 |
| `inline int pcl::io::saveIFSFile (const std::string &file_name, const pcl::PCLPointCloud2 &cloud)` | [`io/include/pcl/io/ifs_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ifs_io.h#L233) | — | 本层调用 `write`，没有独立的批量读写。 |
| `template<typename PointT> int pcl::io::saveIFSFile (const std::string &file_name, const pcl::PointCloud<PointT> &cloud)` | [`io/include/pcl/io/ifs_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ifs_io.h#L247) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## io/include/pcl/io/image.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::io::Image::Image (FrameWrapper::Ptr image_metadata)` | [`io/include/pcl/io/image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/image.h#L72) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::io::Image::Image (FrameWrapper::Ptr image_metadata, Timestamp time)` | [`io/include/pcl/io/image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/image.h#L77) | — | 函数体为空，仅保留接口或初始化列表。 |
| `inline virtual pcl::io::Image::~Image () = default` | [`io/include/pcl/io/image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/image.h#L85) | — | 显式默认定义，未提供自有计算体。 |
| `virtual void pcl::io::Image::fillRaw (unsigned char* rgb_buffer) const` | [`io/include/pcl/io/image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/image.h#L119) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `unsigned pcl::io::Image::getWidth () const` | [`io/include/pcl/io/image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/image.h#L139) | — | 本层调用 `getWidth`，没有独立的批量读写。 |
| `unsigned pcl::io::Image::getHeight () const` | [`io/include/pcl/io/image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/image.h#L148) | — | 本层调用 `getHeight`，没有独立的批量读写。 |
| `unsigned pcl::io::Image::getFrameID () const` | [`io/include/pcl/io/image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/image.h#L158) | — | 本层调用 `getFrameID`，没有独立的批量读写。 |
| `std::uint64_t pcl::io::Image::getTimestamp () const` | [`io/include/pcl/io/image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/image.h#L168) | — | 本层调用 `getTimestamp`，没有独立的批量读写。 |
| `Timestamp pcl::io::Image::getSystemTimestamp () const` | [`io/include/pcl/io/image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/image.h#L179) | — | 仅返回 `timestamp_` 的当前值。 |
| `const void* pcl::io::Image::getData ()` | [`io/include/pcl/io/image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/image.h#L186) | — | 本层调用 `getData`，没有独立的批量读写。 |
| `int pcl::io::Image::getDataSize () const` | [`io/include/pcl/io/image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/image.h#L193) | — | 本层调用 `getDataSize`，没有独立的批量读写。 |
| `inline unsigned pcl::io::Image::getStep() const` | [`io/include/pcl/io/image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/image.h#L200) | — | 本层调用 `getDataSize`，没有独立的批量读写。 |

## io/include/pcl/io/image_depth.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline unsigned pcl::io::DepthImage::getStep() const` | [`io/include/pcl/io/image_depth.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/image_depth.h#L171) | — | 本层调用 `getDataSize`，没有独立的批量读写。 |

## io/include/pcl/io/image_grabber.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::ImageGrabber::~ImageGrabber () noexcept override = default` | [`io/include/pcl/io/image_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/image_grabber.h#L220) | — | 显式默认定义，未提供自有计算体。 |
| `template<typename PointT> pcl::ImageGrabber<PointT>::ImageGrabber (const std::string& dir, float frames_per_second, bool repeat, bool pclzf_mode)` | [`io/include/pcl/io/image_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/image_grabber.h#L240) | — | 仅更新 `signal_`，无逐项遍历。 |
| `template<typename PointT> pcl::ImageGrabber<PointT>::ImageGrabber (const std::string& depth_dir, const std::string& rgb_dir, float frames_per_second, bool repeat)` | [`io/include/pcl/io/image_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/image_grabber.h#L251) | — | 仅更新 `signal_`，无逐项遍历。 |
| `template<typename PointT> pcl::ImageGrabber<PointT>::ImageGrabber (const std::vector<std::string>& depth_image_files, float frames_per_second, bool repeat)` | [`io/include/pcl/io/image_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/image_grabber.h#L262) | — | 仅更新 `signal_`，无逐项遍历。 |
| `template<typename PointT> const typename pcl::PointCloud<PointT>::ConstPtr pcl::ImageGrabber<PointT>::operator[] (std::size_t idx) const` | [`io/include/pcl/io/image_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/image_grabber.h#L271) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template <typename PointT> std::size_t pcl::ImageGrabber<PointT>::size () const` | [`io/include/pcl/io/image_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/image_grabber.h#L286) | — | 本层调用 `numFrames`，没有独立的批量读写。 |
| `template<typename PointT> void pcl::ImageGrabber<PointT>::publish (const pcl::PCLPointCloud2& blob, const Eigen::Vector4f& origin, const Eigen::Quaternionf& orientation) const` | [`io/include/pcl/io/image_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/image_grabber.h#L293) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## io/include/pcl/io/image_ir.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::io::IRImage::~IRImage () noexcept = default` | [`io/include/pcl/io/image_ir.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/image_ir.h#L66) | — | 显式默认定义，未提供自有计算体。 |
| `inline unsigned pcl::io::IRImage::getStep() const` | [`io/include/pcl/io/image_ir.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/image_ir.h#L95) | — | 本层调用 `getDataSize`，没有独立的批量读写。 |

## io/include/pcl/io/image_metadata_wrapper.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `virtual pcl::io::FrameWrapper::~FrameWrapper() = default` | [`io/include/pcl/io/image_metadata_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/image_metadata_wrapper.h#L59) | — | 显式默认定义，未提供自有计算体。 |

## io/include/pcl/io/image_rgb24.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline Encoding pcl::io::ImageRGB24::getEncoding () const override` | [`io/include/pcl/io/image_rgb24.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/image_rgb24.h#L60) | — | 仅返回 `RGB` 的当前值。 |

## io/include/pcl/io/image_yuv422.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline Encoding pcl::io::ImageYUV422::getEncoding () const override` | [`io/include/pcl/io/image_yuv422.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/image_yuv422.h#L60) | — | 仅返回 `YUV422` 的当前值。 |

## io/include/pcl/io/impl/ascii_io.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template<typename PointT> void pcl::ASCIIReader::setInputFields ()` | [`io/include/pcl/io/impl/ascii_io.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/ascii_io.hpp#L46) | — | 循环围绕 `erase` 的逐项结果组织，未识别出可单独合批的后处理。 |

## io/include/pcl/io/impl/auto_io.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template<typename PointT> int pcl::io::load (const std::string& file_name, pcl::PointCloud<PointT>& cloud)` | [`io/include/pcl/io/impl/auto_io.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/auto_io.hpp#L54) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template<typename PointT> int pcl::io::save (const std::string& file_name, const pcl::PointCloud<PointT>& cloud)` | [`io/include/pcl/io/impl/auto_io.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/auto_io.hpp#L76) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## io/include/pcl/io/impl/buffers.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `static T buffer_traits::invalid ()` | [`io/include/pcl/io/impl/buffers.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/buffers.hpp#L49) | — | 仅返回 `0` 的当前值。 |
| `static bool buffer_traits::is_invalid (T value)` | [`io/include/pcl/io/impl/buffers.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/buffers.hpp#L50) | — | 本层调用 `invalid`，没有独立的批量读写。 |
| `static float buffer_traits <float>::invalid ()` | [`io/include/pcl/io/impl/buffers.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/buffers.hpp#L56) | — | 本层调用 `quiet_NaN`，没有独立的批量读写。 |
| `static bool buffer_traits <float>::is_invalid (float value)` | [`io/include/pcl/io/impl/buffers.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/buffers.hpp#L57) | — | 本层调用 `isnan`，没有独立的批量读写。 |
| `static double buffer_traits <double>::invalid ()` | [`io/include/pcl/io/impl/buffers.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/buffers.hpp#L63) | — | 本层调用 `quiet_NaN`，没有独立的批量读写。 |
| `static bool buffer_traits <double>::is_invalid (double value)` | [`io/include/pcl/io/impl/buffers.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/buffers.hpp#L64) | — | 本层调用 `isnan`，没有独立的批量读写。 |
| `template <typename T> pcl::io::Buffer<T>::Buffer (std::size_t size)` | [`io/include/pcl/io/impl/buffers.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/buffers.hpp#L75) | — | 函数体为空，仅保留接口或初始化列表。 |
| `template <typename T> pcl::io::Buffer<T>::~Buffer () = default` | [`io/include/pcl/io/impl/buffers.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/buffers.hpp#L81) | — | 显式默认定义，未提供自有计算体。 |
| `template <typename T> pcl::io::SingleBuffer<T>::SingleBuffer (std::size_t size)` | [`io/include/pcl/io/impl/buffers.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/buffers.hpp#L85) | — | 函数体为空，仅保留接口或初始化列表。 |
| `template <typename T> pcl::io::SingleBuffer<T>::~SingleBuffer () = default` | [`io/include/pcl/io/impl/buffers.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/buffers.hpp#L92) | — | 显式默认定义，未提供自有计算体。 |
| `template <typename T> T pcl::io::SingleBuffer<T>::operator[] (std::size_t idx) const` | [`io/include/pcl/io/impl/buffers.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/buffers.hpp#L95) | — | 一次处理一组操作数，批次及访问次序由外层决定。 |
| `template <typename T> void pcl::io::SingleBuffer<T>::push (std::vector<T>& data)` | [`io/include/pcl/io/impl/buffers.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/buffers.hpp#L102) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename T> pcl::io::MedianBuffer<T>::MedianBuffer (std::size_t size, unsigned char window_size)` | [`io/include/pcl/io/impl/buffers.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/buffers.hpp#L112) | — | 初始化缓冲容器及其窗口状态，主体是分配和填充。 |
| `template <typename T> pcl::io::MedianBuffer<T>::~MedianBuffer () = default` | [`io/include/pcl/io/impl/buffers.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/buffers.hpp#L138) | — | 显式默认定义，未提供自有计算体。 |
| `template <typename T> T pcl::io::MedianBuffer<T>::operator[] (std::size_t idx) const` | [`io/include/pcl/io/impl/buffers.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/buffers.hpp#L141) | — | 一次处理一组操作数，批次及访问次序由外层决定。 |
| `template <typename T> int pcl::io::MedianBuffer<T>::compare (T a, T b)` | [`io/include/pcl/io/impl/buffers.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/buffers.hpp#L212) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <typename T> pcl::io::AverageBuffer<T>::AverageBuffer (std::size_t size, unsigned char window_size)` | [`io/include/pcl/io/impl/buffers.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/buffers.hpp#L229) | — | 初始化窗口和累计数组，主体是分配和填充。 |
| `template <typename T> pcl::io::AverageBuffer<T>::~AverageBuffer () = default` | [`io/include/pcl/io/impl/buffers.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/buffers.hpp#L247) | — | 显式默认定义，未提供自有计算体。 |
| `template <typename T> T pcl::io::AverageBuffer<T>::operator[] (std::size_t idx) const` | [`io/include/pcl/io/impl/buffers.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/buffers.hpp#L250) | — | 本层调用 `invalid`，没有独立的批量读写。 |

## io/include/pcl/io/impl/pcd_io.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> std::string pcl::PCDWriter::generateHeader (const pcl::PointCloud<PointT> &cloud, const int nr_points)` | [`io/include/pcl/io/impl/pcd_io.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/pcd_io.hpp#L56) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `template <typename PointT> int pcl::PCDWriter::writeASCII (const std::string &file_name, const pcl::PointCloud<PointT> &cloud, const int precision)` | [`io/include/pcl/io/impl/pcd_io.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/pcd_io.hpp#L438) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `template <typename PointT> int pcl::PCDWriter::writeASCII (const std::string &file_name, const pcl::PointCloud<PointT> &cloud, const pcl::Indices &indices, const int precision)` | [`io/include/pcl/io/impl/pcd_io.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/pcd_io.hpp#L732) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |

## io/include/pcl/io/impl/synchronized_queue.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::SynchronizedQueue::SynchronizedQueue ()` | [`io/include/pcl/io/impl/synchronized_queue.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/synchronized_queue.hpp#L55) | — | 函数体为空，仅保留接口或初始化列表。 |
| `void pcl::SynchronizedQueue::enqueue (const T& data)` | [`io/include/pcl/io/impl/synchronized_queue.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/synchronized_queue.hpp#L58) | — | 本层调用 `lock`，没有独立的批量读写。 |
| `bool pcl::SynchronizedQueue::dequeue (T& result)` | [`io/include/pcl/io/impl/synchronized_queue.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/synchronized_queue.hpp#L70) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `void pcl::SynchronizedQueue::stopQueue ()` | [`io/include/pcl/io/impl/synchronized_queue.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/synchronized_queue.hpp#L92) | — | 本层调用 `lock`，没有独立的批量读写。 |
| `unsigned int pcl::SynchronizedQueue::size ()` | [`io/include/pcl/io/impl/synchronized_queue.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/synchronized_queue.hpp#L100) | — | 本层调用 `lock`，没有独立的批量读写。 |
| `bool pcl::SynchronizedQueue::isEmpty () const` | [`io/include/pcl/io/impl/synchronized_queue.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/synchronized_queue.hpp#L107) | — | 本层调用 `lock`，没有独立的批量读写。 |
| `void pcl::SynchronizedQueue::doEndActions ()` | [`io/include/pcl/io/impl/synchronized_queue.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/synchronized_queue.hpp#L115) | — | 循环围绕 `pop` 的逐项结果组织，未识别出可单独合批的后处理。 |

## io/include/pcl/io/io_exception.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline void pcl::io::throwIOException (const char* function, const char* file, unsigned line, const char* format, ...)` | [`io/include/pcl/io/io_exception.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/io_exception.h#L95) | — | 本层调用 `va_start`，没有独立的批量读写。 |

## io/include/pcl/io/low_level_io.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline int pcl::io::raw_open(const char * pathname, int flags, int mode) 〔ifdef _WIN32〕` | [`io/include/pcl/io/low_level_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/low_level_io.h#L75) | — | 本层调用 `_open`，没有独立的批量读写。 |
| `inline int pcl::io::raw_open(const char * pathname, int flags) 〔ifdef _WIN32〕` | [`io/include/pcl/io/low_level_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/low_level_io.h#L80) | — | 本层调用 `_open`，没有独立的批量读写。 |
| `inline int pcl::io::raw_close(int fd) 〔ifdef _WIN32〕` | [`io/include/pcl/io/low_level_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/low_level_io.h#L85) | — | 本层调用 `_close`，没有独立的批量读写。 |
| `inline int pcl::io::raw_lseek(int fd, long offset, int whence)` | [`io/include/pcl/io/low_level_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/low_level_io.h#L90) | — | 本层调用 `_lseek`，没有独立的批量读写。 |
| `inline int pcl::io::raw_read(int fd, void * buffer, std::size_t count)` | [`io/include/pcl/io/low_level_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/low_level_io.h#L95) | — | 本层调用 `_read`，没有独立的批量读写。 |
| `inline int pcl::io::raw_write(int fd, const void * buffer, std::size_t count)` | [`io/include/pcl/io/low_level_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/low_level_io.h#L100) | — | 本层调用 `_write`，没有独立的批量读写。 |
| `inline int pcl::io::raw_ftruncate(int fd, long length)` | [`io/include/pcl/io/low_level_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/low_level_io.h#L105) | — | 本层调用 `_chsize`，没有独立的批量读写。 |
| `inline int pcl::io::raw_fallocate(int fd, long length)` | [`io/include/pcl/io/low_level_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/low_level_io.h#L110) | — | 本层调用 `raw_ftruncate`，没有独立的批量读写。 |
| `inline int pcl::io::raw_open(const char * pathname, int flags, int mode) 〔else〕` | [`io/include/pcl/io/low_level_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/low_level_io.h#L116) | — | 本层调用 `open`，没有独立的批量读写。 |
| `inline int pcl::io::raw_open(const char * pathname, int flags) 〔else〕` | [`io/include/pcl/io/low_level_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/low_level_io.h#L121) | — | 本层调用 `open`，没有独立的批量读写。 |
| `inline int pcl::io::raw_close(int fd) 〔else〕` | [`io/include/pcl/io/low_level_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/low_level_io.h#L126) | — | 本层调用 `close`，没有独立的批量读写。 |
| `inline off_t pcl::io::raw_lseek(int fd, off_t offset, int whence)` | [`io/include/pcl/io/low_level_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/low_level_io.h#L131) | — | 本层调用 `lseek`，没有独立的批量读写。 |
| `inline ssize_t pcl::io::raw_read(int fd, void * buffer, std::size_t count)` | [`io/include/pcl/io/low_level_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/low_level_io.h#L136) | — | 本层调用 `read`，没有独立的批量读写。 |
| `inline ssize_t pcl::io::raw_write(int fd, const void * buffer, std::size_t count)` | [`io/include/pcl/io/low_level_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/low_level_io.h#L141) | — | 本层调用 `write`，没有独立的批量读写。 |
| `inline int pcl::io::raw_ftruncate(int fd, off_t length)` | [`io/include/pcl/io/low_level_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/low_level_io.h#L146) | — | 本层调用 `ftruncate`，没有独立的批量读写。 |
| `inline int pcl::io::raw_fallocate(int fd, off_t length) 〔 ifdef __APPLE__〕` | [`io/include/pcl/io/low_level_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/low_level_io.h#L152) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `inline int pcl::io::raw_fallocate(int fd, off_t length) 〔 else // __APPLE__〕` | [`io/include/pcl/io/low_level_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/low_level_io.h#L172) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## io/include/pcl/io/lzf_image_io.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `virtual pcl::io::LZFImageReader::~LZFImageReader () = default` | [`io/include/pcl/io/lzf_image_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/lzf_image_io.h#L91) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::io::LZFImageReader::setParameters (const CameraParameters &parameters)` | [`io/include/pcl/io/lzf_image_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/lzf_image_io.h#L101) | — | 仅更新 `parameters_`，无逐项遍历。 |
| `inline CameraParameters pcl::io::LZFImageReader::getParameters () const` | [`io/include/pcl/io/lzf_image_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/lzf_image_io.h#L109) | — | 仅返回 `parameters_` 的当前值。 |
| `inline std::uint32_t pcl::io::LZFImageReader::getWidth () const` | [`io/include/pcl/io/lzf_image_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/lzf_image_io.h#L116) | — | 仅返回 `width_` 的当前值。 |
| `inline std::uint32_t pcl::io::LZFImageReader::getHeight () const` | [`io/include/pcl/io/lzf_image_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/lzf_image_io.h#L123) | — | 仅返回 `height_` 的当前值。 |
| `inline std::string pcl::io::LZFImageReader::getImageType () const` | [`io/include/pcl/io/lzf_image_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/lzf_image_io.h#L130) | — | 仅返回 `image_type_identifier_` 的当前值。 |
| `virtual bool pcl::io::LZFImageReader::readParameters (std::istream&)` | [`io/include/pcl/io/lzf_image_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/lzf_image_io.h#L140) | — | 仅返回 `false` 的当前值。 |
| `pcl::io::LZFDepth16ImageReader::LZFDepth16ImageReader () = default` | [`io/include/pcl/io/lzf_image_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/lzf_image_io.h#L192) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::io::LZFDepth16ImageReader::~LZFDepth16ImageReader () override = default` | [`io/include/pcl/io/lzf_image_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/lzf_image_io.h#L195) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::io::LZFRGB24ImageReader::LZFRGB24ImageReader () = default` | [`io/include/pcl/io/lzf_image_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/lzf_image_io.h#L243) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::io::LZFRGB24ImageReader::~LZFRGB24ImageReader () override = default` | [`io/include/pcl/io/lzf_image_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/lzf_image_io.h#L245) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::io::LZFYUV422ImageReader::LZFYUV422ImageReader () = default` | [`io/include/pcl/io/lzf_image_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/lzf_image_io.h#L290) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::io::LZFYUV422ImageReader::~LZFYUV422ImageReader () override = default` | [`io/include/pcl/io/lzf_image_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/lzf_image_io.h#L292) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::io::LZFBayer8ImageReader::LZFBayer8ImageReader () = default` | [`io/include/pcl/io/lzf_image_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/lzf_image_io.h#L328) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::io::LZFBayer8ImageReader::~LZFBayer8ImageReader () override = default` | [`io/include/pcl/io/lzf_image_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/lzf_image_io.h#L330) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::io::LZFImageWriter::LZFImageWriter () = default` | [`io/include/pcl/io/lzf_image_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/lzf_image_io.h#L378) | — | 显式默认定义，未提供自有计算体。 |
| `virtual pcl::io::LZFImageWriter::~LZFImageWriter () = default` | [`io/include/pcl/io/lzf_image_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/lzf_image_io.h#L380) | — | 显式默认定义，未提供自有计算体。 |
| `virtual bool pcl::io::LZFImageWriter::write (const char* data, std::uint32_t width, std::uint32_t height, const CameraParameters &parameters, const std::string &filename_data, const std::string &filename_xml)` | [`io/include/pcl/io/lzf_image_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/lzf_image_io.h#L412) | — | 本层调用 `write`，没有独立的批量读写。 |
| `pcl::io::LZFDepth16ImageWriter::LZFDepth16ImageWriter () = default` | [`io/include/pcl/io/lzf_image_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/lzf_image_io.h#L481) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::io::LZFDepth16ImageWriter::~LZFDepth16ImageWriter () override = default` | [`io/include/pcl/io/lzf_image_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/lzf_image_io.h#L484) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::io::LZFRGB24ImageWriter::LZFRGB24ImageWriter () = default` | [`io/include/pcl/io/lzf_image_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/lzf_image_io.h#L535) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::io::LZFRGB24ImageWriter::~LZFRGB24ImageWriter () override = default` | [`io/include/pcl/io/lzf_image_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/lzf_image_io.h#L537) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::io::LZFYUV422ImageWriter::LZFYUV422ImageWriter () = default` | [`io/include/pcl/io/lzf_image_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/lzf_image_io.h#L577) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::io::LZFYUV422ImageWriter::~LZFYUV422ImageWriter () override = default` | [`io/include/pcl/io/lzf_image_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/lzf_image_io.h#L579) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::io::LZFBayer8ImageWriter::LZFBayer8ImageWriter () = default` | [`io/include/pcl/io/lzf_image_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/lzf_image_io.h#L608) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::io::LZFBayer8ImageWriter::~LZFBayer8ImageWriter () override = default` | [`io/include/pcl/io/lzf_image_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/lzf_image_io.h#L610) | — | 显式默认定义，未提供自有计算体。 |

## io/include/pcl/io/obj_io.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `virtual pcl::MTLReader::~MTLReader() = default` | [`io/include/pcl/io/obj_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/obj_io.h#L54) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::OBJReader::OBJReader() = default` | [`io/include/pcl/io/obj_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/obj_io.h#L97) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::OBJReader::~OBJReader() override = default` | [`io/include/pcl/io/obj_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/obj_io.h#L99) | — | 显式默认定义，未提供自有计算体。 |
| `template<typename PointT> inline int pcl::OBJReader::read (const std::string &file_name, pcl::PointCloud<PointT> &cloud, const int offset =0)` | [`io/include/pcl/io/obj_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/obj_io.h#L231) | — | 本层调用 `read`，没有独立的批量读写。 |
| `inline int pcl::io::loadOBJFile (const std::string &file_name, pcl::PCLPointCloud2 &cloud, Eigen::Vector4f &origin, Eigen::Quaternionf &orientation)` | [`io/include/pcl/io/obj_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/obj_io.h#L260) | — | 本层调用 `read`，没有独立的批量读写。 |
| `inline int pcl::io::loadOBJFile (const std::string &file_name, pcl::PCLPointCloud2 &cloud)` | [`io/include/pcl/io/obj_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/obj_io.h#L276) | — | 本层调用 `read`，没有独立的批量读写。 |
| `template<typename PointT> inline int pcl::io::loadOBJFile (const std::string &file_name, pcl::PointCloud<PointT> &cloud)` | [`io/include/pcl/io/obj_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/obj_io.h#L288) | — | 本层调用 `read`，没有独立的批量读写。 |
| `inline int pcl::io::loadOBJFile (const std::string &file_name, pcl::PolygonMesh &mesh)` | [`io/include/pcl/io/obj_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/obj_io.h#L302) | — | 本层调用 `read`，没有独立的批量读写。 |
| `inline int pcl::io::loadOBJFile (const std::string &file_name, pcl::TextureMesh &mesh)` | [`io/include/pcl/io/obj_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/obj_io.h#L316) | — | 本层调用 `read`，没有独立的批量读写。 |

## io/include/pcl/io/oni_grabber.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline bool pcl::ONIGrabber::hasDataLeft ()` | [`io/include/pcl/io/oni_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/oni_grabber.h#L120) | — | 本层调用 `hasDataLeft`，没有独立的批量读写。 |

## io/include/pcl/io/openni2/openni2_device.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline bool pcl::io::openni2::OpenNI2Device::isSynchronized ()` | [`io/include/pcl/io/openni2/openni2_device.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2/openni2_device.h#L206) | — | 本层调用 `getDepthColorSyncEnabled`，没有独立的批量读写。 |
| `inline bool pcl::io::openni2::OpenNI2Device::isSynchronizationSupported ()` | [`io/include/pcl/io/openni2/openni2_device.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2/openni2_device.h#L212) | — | 仅返回 `true` 的当前值。 |
| `inline bool pcl::io::openni2::OpenNI2Device::isFile()` | [`io/include/pcl/io/openni2/openni2_device.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2/openni2_device.h#L218) | — | 本层调用 `isFile`，没有独立的批量读写。 |

## io/include/pcl/io/openni2/openni2_device_manager.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `static shared_ptr<OpenNI2DeviceManager> pcl::io::openni2::OpenNI2DeviceManager::getInstance ()` | [`io/include/pcl/io/openni2/openni2_device_manager.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2/openni2_device_manager.h#L61) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |

## io/include/pcl/io/openni2/openni2_frame_listener.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::io::openni2::OpenNI2FrameListener::OpenNI2FrameListener () = default` | [`io/include/pcl/io/openni2/openni2_frame_listener.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2/openni2_frame_listener.h#L59) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::io::openni2::OpenNI2FrameListener::OpenNI2FrameListener (StreamCallbackFunction cb)` | [`io/include/pcl/io/openni2/openni2_frame_listener.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2/openni2_frame_listener.h#L61) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::io::openni2::OpenNI2FrameListener::~OpenNI2FrameListener () override = default` | [`io/include/pcl/io/openni2/openni2_frame_listener.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2/openni2_frame_listener.h#L64) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::io::openni2::OpenNI2FrameListener::onNewFrame (openni::VideoStream& stream) override` | [`io/include/pcl/io/openni2/openni2_frame_listener.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2/openni2_frame_listener.h#L66) | — | 本层调用 `callback_`，没有独立的批量读写。 |
| `void pcl::io::openni2::OpenNI2FrameListener::setCallback (StreamCallbackFunction cb)` | [`io/include/pcl/io/openni2/openni2_frame_listener.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2/openni2_frame_listener.h#L73) | — | 仅更新 `callback_`，无逐项遍历。 |

## io/include/pcl/io/openni2/openni2_metadata_wrapper.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::io::openni2::Openni2FrameWrapper::Openni2FrameWrapper (const openni::VideoFrameRef& metadata)` | [`io/include/pcl/io/openni2/openni2_metadata_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2/openni2_metadata_wrapper.h#L58) | — | 函数体为空，仅保留接口或初始化列表。 |
| `inline const void* pcl::io::openni2::Openni2FrameWrapper::getData () const override` | [`io/include/pcl/io/openni2/openni2_metadata_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2/openni2_metadata_wrapper.h#L62) | — | 本层调用 `getData`，没有独立的批量读写。 |
| `inline unsigned pcl::io::openni2::Openni2FrameWrapper::getDataSize () const override` | [`io/include/pcl/io/openni2/openni2_metadata_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2/openni2_metadata_wrapper.h#L68) | — | 本层调用 `getDataSize`，没有独立的批量读写。 |
| `inline unsigned pcl::io::openni2::Openni2FrameWrapper::getWidth () const override` | [`io/include/pcl/io/openni2/openni2_metadata_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2/openni2_metadata_wrapper.h#L74) | — | 本层调用 `getWidth`，没有独立的批量读写。 |
| `inline unsigned pcl::io::openni2::Openni2FrameWrapper::getHeight () const override` | [`io/include/pcl/io/openni2/openni2_metadata_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2/openni2_metadata_wrapper.h#L80) | — | 本层调用 `getHeight`，没有独立的批量读写。 |
| `inline unsigned pcl::io::openni2::Openni2FrameWrapper::getFrameID () const override` | [`io/include/pcl/io/openni2/openni2_metadata_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2/openni2_metadata_wrapper.h#L86) | — | 本层调用 `getFrameIndex`，没有独立的批量读写。 |
| `inline std::uint64_t pcl::io::openni2::Openni2FrameWrapper::getTimestamp () const override` | [`io/include/pcl/io/openni2/openni2_metadata_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2/openni2_metadata_wrapper.h#L92) | — | 本层调用 `getTimestamp`，没有独立的批量读写。 |
| `const inline openni::VideoFrameRef& pcl::io::openni2::Openni2FrameWrapper::getMetaData () const` | [`io/include/pcl/io/openni2/openni2_metadata_wrapper.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2/openni2_metadata_wrapper.h#L99) | — | 仅返回 `metadata_` 的当前值。 |

## io/include/pcl/io/openni2/openni2_video_mode.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::io::openni2::OpenNI2VideoMode::OpenNI2VideoMode ()` | [`io/include/pcl/io/openni2/openni2_video_mode.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2/openni2_video_mode.h#L64) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::io::openni2::OpenNI2VideoMode::OpenNI2VideoMode (int xResolution, int yResolution, int frameRate)` | [`io/include/pcl/io/openni2/openni2_video_mode.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2/openni2_video_mode.h#L68) | — | 函数体为空，仅保留接口或初始化列表。 |

## io/include/pcl/io/openni2/openni_shift_to_depth_conversion.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `openni_wrapper::ShiftToDepthConverter::ShiftToDepthConverter () = default` | [`io/include/pcl/io/openni2/openni_shift_to_depth_conversion.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2/openni_shift_to_depth_conversion.h#L56) | — | 显式默认定义，未提供自有计算体。 |
| `inline float openni_wrapper::ShiftToDepthConverter::shiftToDepth (std::uint16_t shift_val)` | [`io/include/pcl/io/openni2/openni_shift_to_depth_conversion.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2/openni_shift_to_depth_conversion.h#L90) | — | 本层调用 `quiet_NaN`，没有独立的批量读写。 |
| `inline bool openni_wrapper::ShiftToDepthConverter::isInitialized() const` | [`io/include/pcl/io/openni2/openni_shift_to_depth_conversion.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2/openni_shift_to_depth_conversion.h#L106) | — | 仅返回 `init_` 的当前值。 |

## io/include/pcl/io/openni2_grabber.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::io::OpenNI2Grabber::CameraParameters::CameraParameters (double initValue)` | [`io/include/pcl/io/openni2_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2_grabber.h#L96) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::io::OpenNI2Grabber::CameraParameters::CameraParameters (double fx, double fy, double cx, double cy)` | [`io/include/pcl/io/openni2_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2_grabber.h#L101) | — | 函数体为空，仅保留接口或初始化列表。 |
| `inline void pcl::io::OpenNI2Grabber::setRGBCameraIntrinsics (const double rgb_focal_length_x, const double rgb_focal_length_y, const double rgb_principal_point_x, const double rgb_principal_point_y)` | [`io/include/pcl/io/openni2_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2_grabber.h#L189) | — | 仅更新 `rgb_parameters_`，无逐项遍历。 |
| `inline void pcl::io::OpenNI2Grabber::getRGBCameraIntrinsics (double &rgb_focal_length_x, double &rgb_focal_length_y, double &rgb_principal_point_x, double &rgb_principal_point_y) const` | [`io/include/pcl/io/openni2_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2_grabber.h#L206) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::io::OpenNI2Grabber::setRGBFocalLength (const double rgb_focal_length)` | [`io/include/pcl/io/openni2_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2_grabber.h#L225) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::io::OpenNI2Grabber::setRGBFocalLength (const double rgb_focal_length_x, const double rgb_focal_length_y)` | [`io/include/pcl/io/openni2_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2_grabber.h#L239) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::io::OpenNI2Grabber::getRGBFocalLength (double &rgb_focal_length_x, double &rgb_focal_length_y) const` | [`io/include/pcl/io/openni2_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2_grabber.h#L250) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::io::OpenNI2Grabber::setDepthCameraIntrinsics (const double depth_focal_length_x, const double depth_focal_length_y, const double depth_principal_point_x, const double depth_principal_point_y)` | [`io/include/pcl/io/openni2_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2_grabber.h#L265) | — | 仅更新 `depth_parameters_`，无逐项遍历。 |
| `inline void pcl::io::OpenNI2Grabber::getDepthCameraIntrinsics (double &depth_focal_length_x, double &depth_focal_length_y, double &depth_principal_point_x, double &depth_principal_point_y) const` | [`io/include/pcl/io/openni2_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2_grabber.h#L282) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::io::OpenNI2Grabber::setDepthFocalLength (const double depth_focal_length)` | [`io/include/pcl/io/openni2_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2_grabber.h#L299) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::io::OpenNI2Grabber::setDepthFocalLength (const double depth_focal_length_x, const double depth_focal_length_y)` | [`io/include/pcl/io/openni2_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2_grabber.h#L313) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::io::OpenNI2Grabber::getDepthFocalLength (double &depth_focal_length_x, double &depth_focal_length_y) const` | [`io/include/pcl/io/openni2_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2_grabber.h#L324) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `bool pcl::io::OpenNI2Grabber::modeComp::operator () (const openni::VideoMode& mode1, const openni::VideoMode & mode2) const` | [`io/include/pcl/io/openni2_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2_grabber.h#L469) | — | 一次处理一组操作数，批次及访问次序由外层决定。 |
| `pcl::io::openni2::OpenNI2Device::Ptr pcl::io::OpenNI2Grabber::getDevice () const` | [`io/include/pcl/io/openni2_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2_grabber.h#L498) | — | 仅返回 `device_` 的当前值。 |

## io/include/pcl/io/openni_camera/openni_depth_image.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `openni_wrapper::DepthImage::DepthImage (pcl::shared_ptr<xn::DepthMetaData> depth_meta_data, float baseline, float focal_length, XnUInt64 shadow_value, XnUInt64 no_sample_value) noexcept` | [`io/include/pcl/io/openni_camera/openni_depth_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_depth_image.h#L165) | — | 函数体为空，仅保留接口或初始化列表。 |
| `openni_wrapper::DepthImage::~DepthImage () noexcept = default` | [`io/include/pcl/io/openni_camera/openni_depth_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_depth_image.h#L172) | — | 显式默认定义，未提供自有计算体。 |
| `const xn::DepthMetaData& openni_wrapper::DepthImage::getDepthMetaData () const noexcept` | [`io/include/pcl/io/openni_camera/openni_depth_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_depth_image.h#L174) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `float openni_wrapper::DepthImage::getBaseline () const noexcept` | [`io/include/pcl/io/openni_camera/openni_depth_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_depth_image.h#L180) | — | 仅返回 `baseline_` 的当前值。 |
| `float openni_wrapper::DepthImage::getFocalLength () const noexcept` | [`io/include/pcl/io/openni_camera/openni_depth_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_depth_image.h#L186) | — | 仅返回 `focal_length_` 的当前值。 |
| `XnUInt64 openni_wrapper::DepthImage::getShadowValue () const noexcept` | [`io/include/pcl/io/openni_camera/openni_depth_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_depth_image.h#L192) | — | 仅返回 `shadow_value_` 的当前值。 |
| `XnUInt64 openni_wrapper::DepthImage::getNoSampleValue () const noexcept` | [`io/include/pcl/io/openni_camera/openni_depth_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_depth_image.h#L198) | — | 仅返回 `no_sample_value_` 的当前值。 |
| `unsigned openni_wrapper::DepthImage::getWidth () const noexcept` | [`io/include/pcl/io/openni_camera/openni_depth_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_depth_image.h#L204) | — | 本层调用 `XRes`，没有独立的批量读写。 |
| `unsigned openni_wrapper::DepthImage::getHeight () const noexcept` | [`io/include/pcl/io/openni_camera/openni_depth_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_depth_image.h#L210) | — | 本层调用 `YRes`，没有独立的批量读写。 |
| `unsigned openni_wrapper::DepthImage::getFrameID () const noexcept` | [`io/include/pcl/io/openni_camera/openni_depth_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_depth_image.h#L216) | — | 本层调用 `FrameID`，没有独立的批量读写。 |
| `unsigned long openni_wrapper::DepthImage::getTimeStamp () const noexcept` | [`io/include/pcl/io/openni_camera/openni_depth_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_depth_image.h#L222) | — | 本层调用 `Timestamp`，没有独立的批量读写。 |

## io/include/pcl/io/openni_camera/openni_device.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline void openni_wrapper::OpenNIDevice::setRGBFocalLength (float focal_length)` | [`io/include/pcl/io/openni_camera/openni_device.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_device.h#L403) | — | 仅更新 `rgb_focal_length_SXGA_`，无逐项遍历。 |
| `inline void openni_wrapper::OpenNIDevice::setDepthFocalLength (float focal_length)` | [`io/include/pcl/io/openni_camera/openni_device.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_device.h#L412) | — | 仅更新 `depth_focal_length_SXGA_`，无逐项遍历。 |
| `std::uint16_t openni_wrapper::OpenNIDevice::shiftToDepth (std::uint16_t shift_value) const` | [`io/include/pcl/io/openni_camera/openni_device.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_device.h#L430) | — | 本层调用 `size`，没有独立的批量读写。 |
| `openni_wrapper::OpenNIDevice::ShiftConversion::ShiftConversion() = default` | [`io/include/pcl/io/openni_camera/openni_device.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_device.h#L488) | — | 显式默认定义，未提供自有计算体。 |
| `float openni_wrapper::OpenNIDevice::getImageFocalLength (int output_x_resolution) const noexcept` | [`io/include/pcl/io/openni_camera/openni_device.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_device.h#L562) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `float openni_wrapper::OpenNIDevice::getDepthFocalLength (int output_x_resolution) const noexcept` | [`io/include/pcl/io/openni_camera/openni_device.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_device.h#L573) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `float openni_wrapper::OpenNIDevice::getBaseline () const noexcept` | [`io/include/pcl/io/openni_camera/openni_device.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_device.h#L586) | — | 仅返回 `baseline_` 的当前值。 |
| `template<typename T> OpenNIDevice::CallbackHandle openni_wrapper::OpenNIDevice::registerImageCallback (void (T::*callback)(Image::Ptr, void* cookie), T& instance, void* custom_data) noexcept` | [`io/include/pcl/io/openni_camera/openni_device.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_device.h#L593) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template<typename T> OpenNIDevice::CallbackHandle openni_wrapper::OpenNIDevice::registerDepthCallback (void (T::*callback)(DepthImage::Ptr, void* cookie), T& instance, void* custom_data) noexcept` | [`io/include/pcl/io/openni_camera/openni_device.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_device.h#L601) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template<typename T> OpenNIDevice::CallbackHandle openni_wrapper::OpenNIDevice::registerIRCallback (void (T::*callback)(IRImage::Ptr, void* cookie), T& instance, void* custom_data) noexcept` | [`io/include/pcl/io/openni_camera/openni_device.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_device.h#L609) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## io/include/pcl/io/openni_camera/openni_device_kinect.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `void openni_wrapper::DeviceKinect::setDebayeringMethod (const ImageBayerGRBG::DebayeringMethod& debayering_method) noexcept` | [`io/include/pcl/io/openni_camera/openni_device_kinect.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_device_kinect.h#L75) | — | 仅更新 `debayering_method_`，无逐项遍历。 |
| `const ImageBayerGRBG::DebayeringMethod& openni_wrapper::DeviceKinect::getDebayeringMethod () const noexcept` | [`io/include/pcl/io/openni_camera/openni_device_kinect.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_device_kinect.h#L81) | — | 仅返回 `debayering_method_` 的当前值。 |

## io/include/pcl/io/openni_camera/openni_device_oni.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline bool openni_wrapper::DeviceONI::hasDataLeft ()` | [`io/include/pcl/io/openni_camera/openni_device_oni.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_device_oni.h#L95) | — | 本层调用 `IsEOF`，没有独立的批量读写。 |

## io/include/pcl/io/openni_camera/openni_driver.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `OpenNIDriver& openni_wrapper::OpenNIDriver::getInstance ()` | [`io/include/pcl/io/openni_camera/openni_driver.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_driver.h#L240) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `unsigned openni_wrapper::OpenNIDriver::getNumberDevices () const noexcept` | [`io/include/pcl/io/openni_camera/openni_driver.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_driver.h#L247) | — | 本层调用 `size`，没有独立的批量读写。 |

## io/include/pcl/io/openni_camera/openni_exception.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline void openni_wrapper::throwOpenNIException (const char* function_name, const char* file_name, unsigned line_number, const char* format, ...)` | [`io/include/pcl/io/openni_camera/openni_exception.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_exception.h#L128) | — | 本层调用 `va_start`，没有独立的批量读写。 |

## io/include/pcl/io/openni_camera/openni_image.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline void openni_wrapper::Image::fillRaw (unsigned char* rgb_buffer) const noexcept` | [`io/include/pcl/io/openni_camera/openni_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_image.h#L118) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `openni_wrapper::Image::Image (pcl::shared_ptr<xn::ImageMetaData> image_meta_data) noexcept` | [`io/include/pcl/io/openni_camera/openni_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_image.h#L171) | — | 函数体为空，仅保留接口或初始化列表。 |
| `openni_wrapper::Image::~Image () noexcept = default` | [`io/include/pcl/io/openni_camera/openni_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_image.h#L176) | — | 显式默认定义，未提供自有计算体。 |
| `unsigned openni_wrapper::Image::getWidth () const noexcept` | [`io/include/pcl/io/openni_camera/openni_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_image.h#L178) | — | 本层调用 `XRes`，没有独立的批量读写。 |
| `unsigned openni_wrapper::Image::getHeight () const noexcept` | [`io/include/pcl/io/openni_camera/openni_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_image.h#L184) | — | 本层调用 `YRes`，没有独立的批量读写。 |
| `unsigned openni_wrapper::Image::getFrameID () const noexcept` | [`io/include/pcl/io/openni_camera/openni_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_image.h#L190) | — | 本层调用 `FrameID`，没有独立的批量读写。 |
| `unsigned long openni_wrapper::Image::getTimeStamp () const noexcept` | [`io/include/pcl/io/openni_camera/openni_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_image.h#L196) | — | 本层调用 `Timestamp`，没有独立的批量读写。 |
| `const xn::ImageMetaData& openni_wrapper::Image::getMetaData () const noexcept` | [`io/include/pcl/io/openni_camera/openni_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_image.h#L202) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |

## io/include/pcl/io/openni_camera/openni_image_bayer_grbg.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline Encoding openni_wrapper::ImageBayerGRBG::getEncoding () const override` | [`io/include/pcl/io/openni_camera/openni_image_bayer_grbg.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_image_bayer_grbg.h#L67) | — | 仅返回 `BAYER_GRBG` 的当前值。 |
| `void openni_wrapper::ImageBayerGRBG::setDebayeringMethod (const ImageBayerGRBG::DebayeringMethod& method) noexcept` | [`io/include/pcl/io/openni_camera/openni_image_bayer_grbg.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_image_bayer_grbg.h#L85) | — | 仅更新 `debayering_method_`，无逐项遍历。 |
| `ImageBayerGRBG::DebayeringMethod openni_wrapper::ImageBayerGRBG::getDebayeringMethod () const noexcept` | [`io/include/pcl/io/openni_camera/openni_image_bayer_grbg.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_image_bayer_grbg.h#L91) | — | 仅返回 `debayering_method_` 的当前值。 |
| `bool openni_wrapper::ImageBayerGRBG::resizingSupported (unsigned input_width, unsigned input_height, unsigned output_width, unsigned output_height)` | [`io/include/pcl/io/openni_camera/openni_image_bayer_grbg.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_image_bayer_grbg.h#L97) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## io/include/pcl/io/openni_camera/openni_image_rgb24.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline Encoding openni_wrapper::ImageRGB24::getEncoding () const override` | [`io/include/pcl/io/openni_camera/openni_image_rgb24.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_image_rgb24.h#L62) | — | 仅返回 `RGB` 的当前值。 |
| `bool openni_wrapper::ImageRGB24::resizingSupported (unsigned input_width, unsigned input_height, unsigned output_width, unsigned output_height)` | [`io/include/pcl/io/openni_camera/openni_image_rgb24.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_image_rgb24.h#L74) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## io/include/pcl/io/openni_camera/openni_image_yuv_422.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline Encoding openni_wrapper::ImageYUV422::getEncoding () const override` | [`io/include/pcl/io/openni_camera/openni_image_yuv_422.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_image_yuv_422.h#L61) | — | 仅返回 `YUV422` 的当前值。 |
| `bool openni_wrapper::ImageYUV422::resizingSupported (unsigned input_width, unsigned input_height, unsigned output_width, unsigned output_height)` | [`io/include/pcl/io/openni_camera/openni_image_yuv_422.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_image_yuv_422.h#L73) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## io/include/pcl/io/openni_camera/openni_ir_image.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `openni_wrapper::IRImage::IRImage (pcl::shared_ptr<xn::IRMetaData> ir_meta_data) noexcept` | [`io/include/pcl/io/openni_camera/openni_ir_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_ir_image.h#L72) | — | 函数体为空，仅保留接口或初始化列表。 |
| `openni_wrapper::IRImage::~IRImage () noexcept = default` | [`io/include/pcl/io/openni_camera/openni_ir_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_ir_image.h#L77) | — | 显式默认定义，未提供自有计算体。 |
| `unsigned openni_wrapper::IRImage::getWidth () const noexcept` | [`io/include/pcl/io/openni_camera/openni_ir_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_ir_image.h#L79) | — | 本层调用 `XRes`，没有独立的批量读写。 |
| `unsigned openni_wrapper::IRImage::getHeight () const noexcept` | [`io/include/pcl/io/openni_camera/openni_ir_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_ir_image.h#L84) | — | 本层调用 `YRes`，没有独立的批量读写。 |
| `unsigned openni_wrapper::IRImage::getFrameID () const noexcept` | [`io/include/pcl/io/openni_camera/openni_ir_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_ir_image.h#L89) | — | 本层调用 `FrameID`，没有独立的批量读写。 |
| `unsigned long openni_wrapper::IRImage::getTimeStamp () const noexcept` | [`io/include/pcl/io/openni_camera/openni_ir_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_ir_image.h#L94) | — | 本层调用 `Timestamp`，没有独立的批量读写。 |
| `const xn::IRMetaData& openni_wrapper::IRImage::getMetaData () const noexcept` | [`io/include/pcl/io/openni_camera/openni_ir_image.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_ir_image.h#L99) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |

## io/include/pcl/io/openni_camera/openni_shift_to_depth_conversion.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `openni_wrapper::ShiftToDepthConverter::ShiftToDepthConverter () = default` | [`io/include/pcl/io/openni_camera/openni_shift_to_depth_conversion.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_shift_to_depth_conversion.h#L57) | — | 显式默认定义，未提供自有计算体。 |
| `virtual openni_wrapper::ShiftToDepthConverter::~ShiftToDepthConverter () = default` | [`io/include/pcl/io/openni_camera/openni_shift_to_depth_conversion.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_shift_to_depth_conversion.h#L60) | — | 显式默认定义，未提供自有计算体。 |
| `inline float openni_wrapper::ShiftToDepthConverter::shiftToDepth (std::uint16_t shift_val)` | [`io/include/pcl/io/openni_camera/openni_shift_to_depth_conversion.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_shift_to_depth_conversion.h#L94) | — | 本层调用 `quiet_NaN`，没有独立的批量读写。 |
| `inline bool openni_wrapper::ShiftToDepthConverter::isInitialized() const` | [`io/include/pcl/io/openni_camera/openni_shift_to_depth_conversion.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_shift_to_depth_conversion.h#L110) | — | 仅返回 `init_` 的当前值。 |

## io/include/pcl/io/openni_grabber.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline void pcl::OpenNIGrabber::setRGBCameraIntrinsics (const double rgb_focal_length_x, const double rgb_focal_length_y, const double rgb_principal_point_x, const double rgb_principal_point_y)` | [`io/include/pcl/io/openni_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_grabber.h#L152) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::OpenNIGrabber::getRGBCameraIntrinsics (double &rgb_focal_length_x, double &rgb_focal_length_y, double &rgb_principal_point_x, double &rgb_principal_point_y) const` | [`io/include/pcl/io/openni_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_grabber.h#L170) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::OpenNIGrabber::setRGBFocalLength (const double rgb_focal_length)` | [`io/include/pcl/io/openni_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_grabber.h#L189) | — | 仅更新 `rgb_focal_length_x_`，无逐项遍历。 |
| `inline void pcl::OpenNIGrabber::setRGBFocalLength (const double rgb_focal_length_x, const double rgb_focal_length_y)` | [`io/include/pcl/io/openni_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_grabber.h#L202) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::OpenNIGrabber::getRGBFocalLength (double &rgb_focal_length_x, double &rgb_focal_length_y) const` | [`io/include/pcl/io/openni_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_grabber.h#L213) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::OpenNIGrabber::setDepthCameraIntrinsics (const double depth_focal_length_x, const double depth_focal_length_y, const double depth_principal_point_x, const double depth_principal_point_y)` | [`io/include/pcl/io/openni_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_grabber.h#L228) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::OpenNIGrabber::getDepthCameraIntrinsics (double &depth_focal_length_x, double &depth_focal_length_y, double &depth_principal_point_x, double &depth_principal_point_y) const` | [`io/include/pcl/io/openni_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_grabber.h#L246) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::OpenNIGrabber::setDepthFocalLength (const double depth_focal_length)` | [`io/include/pcl/io/openni_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_grabber.h#L263) | — | 仅更新 `depth_focal_length_x_`，无逐项遍历。 |
| `inline void pcl::OpenNIGrabber::setDepthFocalLength (const double depth_focal_length_x, const double depth_focal_length_y)` | [`io/include/pcl/io/openni_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_grabber.h#L276) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::OpenNIGrabber::getDepthFocalLength (double &depth_focal_length_x, double &depth_focal_length_y) const` | [`io/include/pcl/io/openni_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_grabber.h#L287) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `bool pcl::OpenNIGrabber::modeComp::operator () (const XnMapOutputMode& mode1, const XnMapOutputMode & mode2) const` | [`io/include/pcl/io/openni_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_grabber.h#L448) | — | 一次处理一组操作数，批次及访问次序由外层决定。 |
| `openni_wrapper::OpenNIDevice::Ptr pcl::OpenNIGrabber::getDevice () const` | [`io/include/pcl/io/openni_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_grabber.h#L495) | — | 仅返回 `device_` 的当前值。 |

## io/include/pcl/io/pcd_grabber.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::PCDGrabber::~PCDGrabber () noexcept override` | [`io/include/pcl/io/pcd_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/pcd_grabber.h#L150) | — | 释放对象资源，未承担逐元素数值变换。 |
| `template<typename PointT> pcl::PCDGrabber<PointT>::PCDGrabber (const std::string& pcd_path, float frames_per_second, bool repeat)` | [`io/include/pcl/io/pcd_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/pcd_grabber.h#L179) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `template<typename PointT> pcl::PCDGrabber<PointT>::PCDGrabber (const std::vector<std::string>& pcd_files, float frames_per_second, bool repeat)` | [`io/include/pcl/io/pcd_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/pcd_grabber.h#L193) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `template<typename PointT> const typename pcl::PointCloud<PointT>::ConstPtr pcl::PCDGrabber<PointT>::operator[] (std::size_t idx) const` | [`io/include/pcl/io/pcd_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/pcd_grabber.h#L206) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template <typename PointT> std::size_t pcl::PCDGrabber<PointT>::size () const` | [`io/include/pcl/io/pcd_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/pcd_grabber.h#L221) | — | 本层调用 `numFrames`，没有独立的批量读写。 |
| `template<typename PointT> void pcl::PCDGrabber<PointT>::publish (const pcl::PCLPointCloud2& blob, const Eigen::Vector4f& origin, const Eigen::Quaternionf& orientation, const std::string& file_name) const` | [`io/include/pcl/io/pcd_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/pcd_grabber.h#L228) | — | 已有库级复制或填充，剩余部分主要安排区间和容器。 |

## io/include/pcl/io/pcd_io.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::PCDReader::PCDReader () = default` | [`io/include/pcl/io/pcd_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/pcd_io.h#L58) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::PCDReader::~PCDReader () override = default` | [`io/include/pcl/io/pcd_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/pcd_io.h#L60) | — | 显式默认定义，未提供自有计算体。 |
| `template<typename PointT> int pcl::PCDReader::read (const std::string &file_name, pcl::PointCloud<PointT> &cloud, const int offset = 0)` | [`io/include/pcl/io/pcd_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/pcd_io.h#L276) | — | 本层调用 `read`，没有独立的批量读写。 |
| `pcl::PCDWriter::PCDWriter() = default` | [`io/include/pcl/io/pcd_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/pcd_io.h#L301) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::PCDWriter::~PCDWriter() override = default` | [`io/include/pcl/io/pcd_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/pcd_io.h#L302) | — | 显式默认定义，未提供自有计算体。 |
| `void pcl::PCDWriter::setMapSynchronization (bool sync)` | [`io/include/pcl/io/pcd_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/pcd_io.h#L312) | — | 仅更新 `map_synchronization_`，无逐项遍历。 |
| `inline int pcl::PCDWriter::write (const std::string &file_name, const pcl::PCLPointCloud2 &cloud, const Eigen::Vector4f &origin = Eigen::Vector4f::Zero (), const Eigen::Quaternionf &orientation = Eigen::Quaternionf::Identity (), const bool binary = false) override` | [`io/include/pcl/io/pcd_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/pcd_io.h#L464) | — | 本层调用 `writeBinary`，没有独立的批量读写。 |
| `inline int pcl::PCDWriter::write (const std::string &file_name, const pcl::PCLPointCloud2::ConstPtr &cloud, const Eigen::Vector4f &origin = Eigen::Vector4f::Zero (), const Eigen::Quaternionf &orientation = Eigen::Quaternionf::Identity (), const bool binary = false)` | [`io/include/pcl/io/pcd_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/pcd_io.h#L490) | — | 本层调用 `write`，没有独立的批量读写。 |
| `template<typename PointT> inline int pcl::PCDWriter::write (const std::string &file_name, const pcl::PointCloud<PointT> &cloud, const bool binary = false)` | [`io/include/pcl/io/pcd_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/pcd_io.h#L564) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template<typename PointT> inline int pcl::PCDWriter::write (const std::string &file_name, const pcl::PointCloud<PointT> &cloud, const pcl::Indices &indices, bool binary = false)` | [`io/include/pcl/io/pcd_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/pcd_io.h#L588) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `inline int pcl::io::loadPCDFile (const std::string &file_name, pcl::PCLPointCloud2 &cloud)` | [`io/include/pcl/io/pcd_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/pcd_io.h#L632) | — | 本层调用 `read`，没有独立的批量读写。 |
| `inline int pcl::io::loadPCDFile (const std::string &file_name, pcl::PCLPointCloud2 &cloud, Eigen::Vector4f &origin, Eigen::Quaternionf &orientation)` | [`io/include/pcl/io/pcd_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/pcd_io.h#L647) | — | 本层调用 `read`，没有独立的批量读写。 |
| `template<typename PointT> inline int pcl::io::loadPCDFile (const std::string &file_name, pcl::PointCloud<PointT> &cloud)` | [`io/include/pcl/io/pcd_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/pcd_io.h#L661) | — | 本层调用 `read`，没有独立的批量读写。 |
| `inline int pcl::io::savePCDFile (const std::string &file_name, const pcl::PCLPointCloud2 &cloud, const Eigen::Vector4f &origin = Eigen::Vector4f::Zero (), const Eigen::Quaternionf &orientation = Eigen::Quaternionf::Identity (), const bool binary_mode = false)` | [`io/include/pcl/io/pcd_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/pcd_io.h#L683) | — | 本层调用 `write`，没有独立的批量读写。 |
| `template<typename PointT> inline int pcl::io::savePCDFile (const std::string &file_name, const pcl::PointCloud<PointT> &cloud, bool binary_mode = false)` | [`io/include/pcl/io/pcd_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/pcd_io.h#L707) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template<typename PointT> inline int pcl::io::savePCDFileASCII (const std::string &file_name, const pcl::PointCloud<PointT> &cloud)` | [`io/include/pcl/io/pcd_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/pcd_io.h#L730) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template<typename PointT> inline int pcl::io::savePCDFileBinary (const std::string &file_name, const pcl::PointCloud<PointT> &cloud)` | [`io/include/pcl/io/pcd_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/pcd_io.h#L746) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template<typename PointT> int pcl::io::savePCDFile (const std::string &file_name, const pcl::PointCloud<PointT> &cloud, const pcl::Indices &indices, const bool binary_mode = false)` | [`io/include/pcl/io/pcd_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/pcd_io.h#L770) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template<typename PointT> inline int pcl::io::savePCDFileBinaryCompressed (const std::string &file_name, const pcl::PointCloud<PointT> &cloud)` | [`io/include/pcl/io/pcd_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/pcd_io.h#L791) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## io/include/pcl/io/ply/byte_order.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <> inline void pcl::io::ply::swap_byte_order<1> (char*)` | [`io/include/pcl/io/ply/byte_order.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/byte_order.h#L77) | — | 函数体为空，仅保留接口或初始化列表。 |
| `template <> inline void pcl::io::ply::swap_byte_order<2> (char* bytes)` | [`io/include/pcl/io/ply/byte_order.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/byte_order.h#L80) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <> inline void pcl::io::ply::swap_byte_order<4> (char* bytes)` | [`io/include/pcl/io/ply/byte_order.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/byte_order.h#L86) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <> inline void pcl::io::ply::swap_byte_order<8> (char* bytes)` | [`io/include/pcl/io/ply/byte_order.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/byte_order.h#L93) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename T> void pcl::io::ply::swap_byte_order (T& value)` | [`io/include/pcl/io/ply/byte_order.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/byte_order.h#L102) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## io/include/pcl/io/ply/io_operators.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline std::istream& pcl::io::ply::io_operators::operator>> (std::istream& istream, int8 &value)` | [`io/include/pcl/io/ply/io_operators.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/io_operators.h#L60) | — | 本层调用 `setstate`，没有独立的批量读写。 |
| `inline std::istream& pcl::io::ply::io_operators::operator>> (std::istream& istream, uint8 &value)` | [`io/include/pcl/io/ply/io_operators.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/io_operators.h#L73) | — | 本层调用 `setstate`，没有独立的批量读写。 |
| `inline std::ostream& pcl::io::ply::io_operators::operator<<(std::ostream& ostream, int8 value)` | [`io/include/pcl/io/ply/io_operators.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/io_operators.h#L86) | — | 按流或文件接口处理单次输入输出，顺序由格式约定决定。 |
| `inline std::ostream& pcl::io::ply::io_operators::operator<<(std::ostream& ostream, uint8 value)` | [`io/include/pcl/io/ply/io_operators.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/io_operators.h#L91) | — | 按流或文件接口处理单次输入输出，顺序由格式约定决定。 |

## io/include/pcl/io/ply/ply.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `static const char* pcl::io::ply::type_traits<int8>::name()` | [`io/include/pcl/io/ply/ply.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply.h#L85) | — | 宏展开后只返回一个类型名常量。 |
| `static const char* pcl::io::ply::type_traits<int8>::old_name()` | [`io/include/pcl/io/ply/ply.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply.h#L85) | — | 宏展开后只返回一个类型名常量。 |
| `static const char* pcl::io::ply::type_traits<int16>::name()` | [`io/include/pcl/io/ply/ply.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply.h#L86) | — | 宏展开后只返回一个类型名常量。 |
| `static const char* pcl::io::ply::type_traits<int16>::old_name()` | [`io/include/pcl/io/ply/ply.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply.h#L86) | — | 宏展开后只返回一个类型名常量。 |
| `static const char* pcl::io::ply::type_traits<int32>::name()` | [`io/include/pcl/io/ply/ply.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply.h#L87) | — | 宏展开后只返回一个类型名常量。 |
| `static const char* pcl::io::ply::type_traits<int32>::old_name()` | [`io/include/pcl/io/ply/ply.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply.h#L87) | — | 宏展开后只返回一个类型名常量。 |
| `static const char* pcl::io::ply::type_traits<uint8>::name()` | [`io/include/pcl/io/ply/ply.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply.h#L88) | — | 宏展开后只返回一个类型名常量。 |
| `static const char* pcl::io::ply::type_traits<uint8>::old_name()` | [`io/include/pcl/io/ply/ply.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply.h#L88) | — | 宏展开后只返回一个类型名常量。 |
| `static const char* pcl::io::ply::type_traits<uint16>::name()` | [`io/include/pcl/io/ply/ply.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply.h#L89) | — | 宏展开后只返回一个类型名常量。 |
| `static const char* pcl::io::ply::type_traits<uint16>::old_name()` | [`io/include/pcl/io/ply/ply.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply.h#L89) | — | 宏展开后只返回一个类型名常量。 |
| `static const char* pcl::io::ply::type_traits<uint32>::name()` | [`io/include/pcl/io/ply/ply.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply.h#L90) | — | 宏展开后只返回一个类型名常量。 |
| `static const char* pcl::io::ply::type_traits<uint32>::old_name()` | [`io/include/pcl/io/ply/ply.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply.h#L90) | — | 宏展开后只返回一个类型名常量。 |
| `static const char* pcl::io::ply::type_traits<float32>::name()` | [`io/include/pcl/io/ply/ply.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply.h#L91) | — | 宏展开后只返回一个类型名常量。 |
| `static const char* pcl::io::ply::type_traits<float32>::old_name()` | [`io/include/pcl/io/ply/ply.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply.h#L91) | — | 宏展开后只返回一个类型名常量。 |
| `static const char* pcl::io::ply::type_traits<float64>::name()` | [`io/include/pcl/io/ply/ply.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply.h#L92) | — | 宏展开后只返回一个类型名常量。 |
| `static const char* pcl::io::ply::type_traits<float64>::old_name()` | [`io/include/pcl/io/ply/ply.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply.h#L92) | — | 宏展开后只返回一个类型名常量。 |

## io/include/pcl/io/ply/ply_parser.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename ScalarType> const typename scalar_property_definition_callback_type<ScalarType>::type& pcl::io::ply::ply_parser::scalar_property_definition_callbacks_type::get () const` | [`io/include/pcl/io/ply/ply_parser.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply_parser.h#L129) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename ScalarType> typename scalar_property_definition_callback_type<ScalarType>::type& pcl::io::ply::ply_parser::scalar_property_definition_callbacks_type::get ()` | [`io/include/pcl/io/ply/ply_parser.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply_parser.h#L136) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename ScalarType> static typename scalar_property_definition_callback_type<ScalarType>::type& pcl::io::ply::ply_parser::at (scalar_property_definition_callbacks_type& scalar_property_definition_callbacks)` | [`io/include/pcl/io/ply/ply_parser.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply_parser.h#L151) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <typename ScalarType> static const typename scalar_property_definition_callback_type<ScalarType>::type& pcl::io::ply::ply_parser::at (const scalar_property_definition_callbacks_type& scalar_property_definition_callbacks)` | [`io/include/pcl/io/ply/ply_parser.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply_parser.h#L159) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <typename SizeType, typename ScalarType> typename list_property_definition_callback_type<SizeType, ScalarType>::type& pcl::io::ply::ply_parser::list_property_definition_callbacks_type::get ()` | [`io/include/pcl/io/ply/ply_parser.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply_parser.h#L224) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename SizeType, typename ScalarType> const typename list_property_definition_callback_type<SizeType, ScalarType>::type& pcl::io::ply::ply_parser::list_property_definition_callbacks_type::get () const` | [`io/include/pcl/io/ply/ply_parser.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply_parser.h#L231) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename SizeType, typename ScalarType> static typename list_property_definition_callback_type<SizeType, ScalarType>::type& pcl::io::ply::ply_parser::at (list_property_definition_callbacks_type& list_property_definition_callbacks)` | [`io/include/pcl/io/ply/ply_parser.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply_parser.h#L246) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <typename SizeType, typename ScalarType> static const typename list_property_definition_callback_type<SizeType, ScalarType>::type& pcl::io::ply::ply_parser::at (const list_property_definition_callbacks_type& list_property_definition_callbacks)` | [`io/include/pcl/io/ply/ply_parser.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply_parser.h#L253) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `pcl::io::ply::ply_parser::ply_parser () = default` | [`io/include/pcl/io/ply/ply_parser.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply_parser.h#L297) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::io::ply::ply_parser::property::property (const std::string& name)` | [`io/include/pcl/io/ply/ply_parser.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply_parser.h#L306) | — | 函数体为空，仅保留接口或初始化列表。 |
| `virtual pcl::io::ply::ply_parser::property::~property () = default` | [`io/include/pcl/io/ply/ply_parser.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply_parser.h#L307) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::io::ply::ply_parser::scalar_property::scalar_property (const std::string& name, callback_type callback)` | [`io/include/pcl/io/ply/ply_parser.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply_parser.h#L317) | — | 函数体为空，仅保留接口或初始化列表。 |
| `bool parse (class ply_parser& ply_pcl::io::ply::ply_parser::scalar_property::parser, format_type format, std::istream& istream) override` | [`io/include/pcl/io/ply/ply_parser.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply_parser.h#L321) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `pcl::io::ply::ply_parser::list_property::list_property (const std::string& name, begin_callback_type begin_callback, element_callback_type element_callback, end_callback_type end_callback)` | [`io/include/pcl/io/ply/ply_parser.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply_parser.h#L338) | — | 函数体为空，仅保留接口或初始化列表。 |
| `bool parse (class ply_parser& ply_pcl::io::ply::ply_parser::list_property::parser, format_type format, std::istream& istream) override` | [`io/include/pcl/io/ply/ply_parser.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply_parser.h#L347) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `element (const std::string& name, std::size_t count, const begin_element_callback_type& begin_element_callback, const end_element_callback_type& end_pcl::io::ply::ply_parser::element::element_callback)` | [`io/include/pcl/io/ply/ply_parser.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply_parser.h#L364) | — | 函数体为空，仅保留接口或初始化列表。 |
| `inline void pcl::io::ply::ply_parser::info_callback (const info_callback_type& info_callback)` | [`io/include/pcl/io/ply/ply_parser.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply_parser.h#L429) | — | 仅更新 `info_callback_`，无逐项遍历。 |
| `inline void pcl::io::ply::ply_parser::warning_callback (const warning_callback_type& warning_callback)` | [`io/include/pcl/io/ply/ply_parser.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply_parser.h#L434) | — | 仅更新 `warning_callback_`，无逐项遍历。 |
| `inline void pcl::io::ply::ply_parser::error_callback (const error_callback_type& error_callback)` | [`io/include/pcl/io/ply/ply_parser.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply_parser.h#L439) | — | 仅更新 `error_callback_`，无逐项遍历。 |
| `inline void pcl::io::ply::ply_parser::magic_callback (const magic_callback_type& magic_callback)` | [`io/include/pcl/io/ply/ply_parser.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply_parser.h#L444) | — | 仅更新 `magic_callback_`，无逐项遍历。 |
| `inline void pcl::io::ply::ply_parser::format_callback (const format_callback_type& format_callback)` | [`io/include/pcl/io/ply/ply_parser.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply_parser.h#L449) | — | 仅更新 `format_callback_`，无逐项遍历。 |
| `inline void pcl::io::ply::ply_parser::element_definition_callback (const element_definition_callback_type& element_definition_callback)` | [`io/include/pcl/io/ply/ply_parser.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply_parser.h#L454) | — | 仅更新 `element_definition_callbacks_`，无逐项遍历。 |
| `inline void pcl::io::ply::ply_parser::scalar_property_definition_callbacks (const scalar_property_definition_callbacks_type& scalar_property_definition_callbacks)` | [`io/include/pcl/io/ply/ply_parser.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply_parser.h#L459) | — | 仅更新 `scalar_property_definition_callbacks_`，无逐项遍历。 |
| `inline void pcl::io::ply::ply_parser::list_property_definition_callbacks (const list_property_definition_callbacks_type& list_property_definition_callbacks)` | [`io/include/pcl/io/ply/ply_parser.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply_parser.h#L464) | — | 仅更新 `list_property_definition_callbacks_`，无逐项遍历。 |
| `inline void pcl::io::ply::ply_parser::comment_callback (const comment_callback_type& comment_callback)` | [`io/include/pcl/io/ply/ply_parser.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply_parser.h#L469) | — | 仅更新 `comment_callback_`，无逐项遍历。 |
| `inline void pcl::io::ply::ply_parser::obj_info_callback (const obj_info_callback_type& obj_info_callback)` | [`io/include/pcl/io/ply/ply_parser.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply_parser.h#L474) | — | 仅更新 `obj_info_callback_`，无逐项遍历。 |
| `inline void pcl::io::ply::ply_parser::end_header_callback (const end_header_callback_type& end_header_callback)` | [`io/include/pcl/io/ply/ply_parser.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply_parser.h#L479) | — | 仅更新 `end_header_callback_`，无逐项遍历。 |
| `template <typename ScalarType> inline void pcl::io::ply::ply_parser::parse_scalar_property_definition (const std::string& property_name)` | [`io/include/pcl/io/ply/ply_parser.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply_parser.h#L485) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <typename SizeType, typename ScalarType> inline void pcl::io::ply::ply_parser::parse_list_property_definition (const std::string& property_name)` | [`io/include/pcl/io/ply/ply_parser.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply_parser.h#L508) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <typename ScalarType> inline bool pcl::io::ply::ply_parser::parse_scalar_property (format_type format, std::istream& istream, const typename scalar_property_callback_type<ScalarType>::type& scalar_property_callback)` | [`io/include/pcl/io/ply/ply_parser.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply_parser.h#L541) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <typename SizeType, typename ScalarType> inline bool pcl::io::ply::ply_parser::parse_list_property (format_type format, std::istream& istream, const typename list_property_begin_callback_type<SizeType, ScalarType>::type& list_property_begin_callback, const typename list_property_element_callback_type<SizeType, ScalarType>::type& list_property_element_callback, const typename list_property_end_callback_type<SizeType, ScalarType>::type& list_property_end_callback)` | [`io/include/pcl/io/ply/ply_parser.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply/ply_parser.h#L591) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |

## io/include/pcl/io/ply_io.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::PLYReader::PLYReader ()` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L89) | — | 函数体为空，仅保留接口或初始化列表。 |
| `PLYReader (const pcl::PLYReader::PLYReader &p)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L94) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `PLYReader& pcl::PLYReader::operator = (const PLYReader &p)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L101) | — | 逐成员复制单个对象，容器成员沿用原赋值操作。 |
| `pcl::PLYReader::~PLYReader () override` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L113) | — | 释放对象资源，未承担逐元素数值变换。 |
| `inline int pcl::PLYReader::read (const std::string &file_name, pcl::PCLPointCloud2 &cloud, const int offset = 0)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L167) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template<typename PointT> inline int pcl::PLYReader::read (const std::string &file_name, pcl::PointCloud<PointT> &cloud, const int offset = 0)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L185) | — | 本层调用 `read`，没有独立的批量读写。 |
| `void pcl::PLYReader::infoCallback (const std::string& filename, std::size_t line_number, const std::string& message)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L242) | — | 本层调用 `c_str`，没有独立的批量读写。 |
| `void pcl::PLYReader::warningCallback (const std::string& filename, std::size_t line_number, const std::string& message)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L253) | — | 本层调用 `c_str`，没有独立的批量读写。 |
| `void pcl::PLYReader::errorCallback (const std::string& filename, std::size_t line_number, const std::string& message)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L264) | — | 本层调用 `c_str`，没有独立的批量读写。 |
| `inline void pcl::PLYReader::originXCallback (const float& value)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L344) | — | 仅更新 `origin_[0]`，无逐项遍历。 |
| `inline void pcl::PLYReader::originYCallback (const float& value)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L350) | — | 仅更新 `origin_[1]`，无逐项遍历。 |
| `inline void pcl::PLYReader::originZCallback (const float& value)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L356) | — | 仅更新 `origin_[2]`，无逐项遍历。 |
| `inline void pcl::PLYReader::orientationXaxisXCallback (const float& value)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L362) | — | 本层调用 `orientation_`，没有独立的批量读写。 |
| `inline void pcl::PLYReader::orientationXaxisYCallback (const float& value)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L368) | — | 本层调用 `orientation_`，没有独立的批量读写。 |
| `inline void pcl::PLYReader::orientationXaxisZCallback (const float& value)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L374) | — | 本层调用 `orientation_`，没有独立的批量读写。 |
| `inline void pcl::PLYReader::orientationYaxisXCallback (const float& value)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L380) | — | 本层调用 `orientation_`，没有独立的批量读写。 |
| `inline void pcl::PLYReader::orientationYaxisYCallback (const float& value)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L386) | — | 本层调用 `orientation_`，没有独立的批量读写。 |
| `inline void pcl::PLYReader::orientationYaxisZCallback (const float& value)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L392) | — | 本层调用 `orientation_`，没有独立的批量读写。 |
| `inline void pcl::PLYReader::orientationZaxisXCallback (const float& value)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L398) | — | 本层调用 `orientation_`，没有独立的批量读写。 |
| `inline void pcl::PLYReader::orientationZaxisYCallback (const float& value)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L404) | — | 本层调用 `orientation_`，没有独立的批量读写。 |
| `inline void pcl::PLYReader::orientationZaxisZCallback (const float& value)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L410) | — | 本层调用 `orientation_`，没有独立的批量读写。 |
| `inline void pcl::PLYReader::cloudHeightCallback (const int &height)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L416) | — | 仅更新 `cloud_->height`，无逐项遍历。 |
| `inline void pcl::PLYReader::cloudWidthCallback (const int &width)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L422) | — | 仅更新 `cloud_->width`，无逐项遍历。 |
| `pcl::PLYWriter::PLYWriter () = default` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L538) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::PLYWriter::~PLYWriter () override = default` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L541) | — | 显式默认定义，未提供自有计算体。 |
| `inline std::string pcl::PLYWriter::generateHeaderBinary (const pcl::PCLPointCloud2 &cloud, const Eigen::Vector4f &origin, const Eigen::Quaternionf &orientation, int valid_points, bool use_camera = true)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L552) | — | 本层调用 `generateHeader`，没有独立的批量读写。 |
| `inline std::string pcl::PLYWriter::generateHeaderASCII (const pcl::PCLPointCloud2 &cloud, const Eigen::Vector4f &origin, const Eigen::Quaternionf &orientation, int valid_points, bool use_camera = true)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L571) | — | 本层调用 `generateHeader`，没有独立的批量读写。 |
| `inline int pcl::PLYWriter::write (const std::string &file_name, const pcl::PCLPointCloud2 &cloud, const Eigen::Vector4f &origin = Eigen::Vector4f::Zero (), const Eigen::Quaternionf &orientation = Eigen::Quaternionf::Identity (), const bool binary = false) override` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L631) | — | 本层调用 `writeBinary`，没有独立的批量读写。 |
| `inline int pcl::PLYWriter::write (const std::string &file_name, const pcl::PCLPointCloud2 &cloud, const Eigen::Vector4f &origin = Eigen::Vector4f::Zero (), const Eigen::Quaternionf &orientation = Eigen::Quaternionf::Identity (), bool binary = false, bool use_camera = true)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L652) | — | 本层调用 `writeBinary`，没有独立的批量读写。 |
| `inline int pcl::PLYWriter::write (const std::string &file_name, const pcl::PCLPointCloud2::ConstPtr &cloud, const Eigen::Vector4f &origin = Eigen::Vector4f::Zero (), const Eigen::Quaternionf &orientation = Eigen::Quaternionf::Identity (), bool binary = false, bool use_camera = true)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L674) | — | 本层调用 `write`，没有独立的批量读写。 |
| `template<typename PointT> inline int pcl::PLYWriter::write (const std::string &file_name, const pcl::PointCloud<PointT> &cloud, bool binary = false, bool use_camera = true)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L692) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `inline int pcl::io::loadPLYFile (const std::string &file_name, pcl::PCLPointCloud2 &cloud)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L746) | — | 本层调用 `read`，没有独立的批量读写。 |
| `inline int pcl::io::loadPLYFile (const std::string &file_name, pcl::PCLPointCloud2 &cloud, Eigen::Vector4f &origin, Eigen::Quaternionf &orientation)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L761) | — | 本层调用 `read`，没有独立的批量读写。 |
| `template<typename PointT> inline int pcl::io::loadPLYFile (const std::string &file_name, pcl::PointCloud<PointT> &cloud)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L775) | — | 本层调用 `read`，没有独立的批量读写。 |
| `inline int pcl::io::loadPLYFile (const std::string &file_name, pcl::PolygonMesh &mesh)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L791) | — | 本层调用 `read`，没有独立的批量读写。 |
| `inline int pcl::io::savePLYFile (const std::string &file_name, const pcl::PCLPointCloud2 &cloud, const Eigen::Vector4f &origin = Eigen::Vector4f::Zero (), const Eigen::Quaternionf &orientation = Eigen::Quaternionf::Identity (), bool binary_mode = false, bool use_camera = true)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L807) | — | 本层调用 `write`，没有独立的批量读写。 |
| `template<typename PointT> inline int pcl::io::savePLYFile (const std::string &file_name, const pcl::PointCloud<PointT> &cloud, bool binary_mode = false)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L824) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template<typename PointT> inline int pcl::io::savePLYFileASCII (const std::string &file_name, const pcl::PointCloud<PointT> &cloud)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L837) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template<typename PointT> inline int pcl::io::savePLYFileBinary (const std::string &file_name, const pcl::PointCloud<PointT> &cloud)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L849) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template<typename PointT> int pcl::io::savePLYFile (const std::string &file_name, const pcl::PointCloud<PointT> &cloud, const pcl::Indices &indices, bool binary_mode = false)` | [`io/include/pcl/io/ply_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/ply_io.h#L863) | — | 本层调用 `copyPointCloud`，没有独立的批量读写。 |

## io/include/pcl/io/png_io.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> void pcl::io::savePNGFile (const std::string& file_name, const pcl::PointCloud<PointT>& cloud, const std::string& field_name)` | [`io/include/pcl/io/png_io.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/png_io.h#L115) | — | 本层调用 `PointCloudImageExtractorPtr`，没有独立的批量读写。 |

## io/include/pcl/io/point_cloud_image_extractors.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::io::PointCloudImageExtractor::PointCloudImageExtractor () = default` | [`io/include/pcl/io/point_cloud_image_extractors.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/point_cloud_image_extractors.h#L87) | — | 显式默认定义，未提供自有计算体。 |
| `virtual pcl::io::PointCloudImageExtractor::~PointCloudImageExtractor () = default` | [`io/include/pcl/io/point_cloud_image_extractors.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/point_cloud_image_extractors.h#L90) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::io::PointCloudImageExtractor::setPaintNaNsWithBlack (bool flag)` | [`io/include/pcl/io/point_cloud_image_extractors.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/point_cloud_image_extractors.h#L103) | — | 仅更新 `paint_nans_with_black_`，无逐项遍历。 |
| `pcl::io::PointCloudImageExtractorWithScaling::PointCloudImageExtractorWithScaling (const std::string& field_name, const ScalingMethod scaling_method)` | [`io/include/pcl/io/point_cloud_image_extractors.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/point_cloud_image_extractors.h#L152) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::io::PointCloudImageExtractorWithScaling::PointCloudImageExtractorWithScaling (const std::string& field_name, const float scaling_factor)` | [`io/include/pcl/io/point_cloud_image_extractors.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/point_cloud_image_extractors.h#L160) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::io::PointCloudImageExtractorWithScaling::~PointCloudImageExtractorWithScaling () override = default` | [`io/include/pcl/io/point_cloud_image_extractors.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/point_cloud_image_extractors.h#L168) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::io::PointCloudImageExtractorWithScaling::setScalingMethod (const ScalingMethod scaling_method)` | [`io/include/pcl/io/point_cloud_image_extractors.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/point_cloud_image_extractors.h#L171) | — | 仅更新 `scaling_method_`，无逐项遍历。 |
| `inline void pcl::io::PointCloudImageExtractorWithScaling::setScalingFactor (const float scaling_factor)` | [`io/include/pcl/io/point_cloud_image_extractors.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/point_cloud_image_extractors.h#L178) | — | 仅更新 `scaling_factor_`，无逐项遍历。 |
| `pcl::io::PointCloudImageExtractorFromNormalField::PointCloudImageExtractorFromNormalField () = default` | [`io/include/pcl/io/point_cloud_image_extractors.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/point_cloud_image_extractors.h#L210) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::io::PointCloudImageExtractorFromNormalField::~PointCloudImageExtractorFromNormalField () override = default` | [`io/include/pcl/io/point_cloud_image_extractors.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/point_cloud_image_extractors.h#L213) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::io::PointCloudImageExtractorFromRGBField::PointCloudImageExtractorFromRGBField () = default` | [`io/include/pcl/io/point_cloud_image_extractors.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/point_cloud_image_extractors.h#L237) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::io::PointCloudImageExtractorFromRGBField::~PointCloudImageExtractorFromRGBField () override = default` | [`io/include/pcl/io/point_cloud_image_extractors.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/point_cloud_image_extractors.h#L240) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::io::PointCloudImageExtractorFromLabelField::PointCloudImageExtractorFromLabelField (const ColorMode color_mode = COLORS_MONO)` | [`io/include/pcl/io/point_cloud_image_extractors.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/point_cloud_image_extractors.h#L279) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::io::PointCloudImageExtractorFromLabelField::~PointCloudImageExtractorFromLabelField () override = default` | [`io/include/pcl/io/point_cloud_image_extractors.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/point_cloud_image_extractors.h#L285) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::io::PointCloudImageExtractorFromLabelField::setColorMode (const ColorMode color_mode)` | [`io/include/pcl/io/point_cloud_image_extractors.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/point_cloud_image_extractors.h#L288) | — | 仅更新 `color_mode_`，无逐项遍历。 |
| `pcl::io::PointCloudImageExtractorFromZField::PointCloudImageExtractorFromZField (const float scaling_factor = 10000)` | [`io/include/pcl/io/point_cloud_image_extractors.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/point_cloud_image_extractors.h#L326) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::io::PointCloudImageExtractorFromZField::PointCloudImageExtractorFromZField (const ScalingMethod scaling_method)` | [`io/include/pcl/io/point_cloud_image_extractors.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/point_cloud_image_extractors.h#L334) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::io::PointCloudImageExtractorFromZField::~PointCloudImageExtractorFromZField () override = default` | [`io/include/pcl/io/point_cloud_image_extractors.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/point_cloud_image_extractors.h#L340) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::io::PointCloudImageExtractorFromCurvatureField::PointCloudImageExtractorFromCurvatureField (const ScalingMethod scaling_method = PointCloudImageExtractorWithScaling<PointT>::SCALING_FULL_RANGE)` | [`io/include/pcl/io/point_cloud_image_extractors.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/point_cloud_image_extractors.h#L368) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::io::PointCloudImageExtractorFromCurvatureField::PointCloudImageExtractorFromCurvatureField (const float scaling_factor)` | [`io/include/pcl/io/point_cloud_image_extractors.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/point_cloud_image_extractors.h#L376) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::io::PointCloudImageExtractorFromCurvatureField::~PointCloudImageExtractorFromCurvatureField () override = default` | [`io/include/pcl/io/point_cloud_image_extractors.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/point_cloud_image_extractors.h#L382) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::io::PointCloudImageExtractorFromIntensityField::PointCloudImageExtractorFromIntensityField (const ScalingMethod scaling_method = PointCloudImageExtractorWithScaling<PointT>::SCALING_NO)` | [`io/include/pcl/io/point_cloud_image_extractors.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/point_cloud_image_extractors.h#L410) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::io::PointCloudImageExtractorFromIntensityField::PointCloudImageExtractorFromIntensityField (const float scaling_factor)` | [`io/include/pcl/io/point_cloud_image_extractors.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/point_cloud_image_extractors.h#L418) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::io::PointCloudImageExtractorFromIntensityField::~PointCloudImageExtractorFromIntensityField () override = default` | [`io/include/pcl/io/point_cloud_image_extractors.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/point_cloud_image_extractors.h#L424) | — | 显式默认定义，未提供自有计算体。 |

## io/include/pcl/io/real_sense/real_sense_device_manager.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `static Ptr& pcl::io::real_sense::RealSenseDeviceManager::getInstance ()` | [`io/include/pcl/io/real_sense/real_sense_device_manager.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/real_sense/real_sense_device_manager.h#L74) | — | 本层调用 `lock`，没有独立的批量读写。 |
| `inline std::size_t pcl::io::real_sense::RealSenseDeviceManager::getNumDevices ()` | [`io/include/pcl/io/real_sense/real_sense_device_manager.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/real_sense/real_sense_device_manager.h#L87) | — | 本层调用 `size`，没有独立的批量读写。 |
| `inline bool pcl::io::real_sense::RealSenseDeviceManager::DeviceInfo::isCaptured ()` | [`io/include/pcl/io/real_sense/real_sense_device_manager.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/real_sense/real_sense_device_manager.h#L112) | — | 本层调用 `expired`，没有独立的批量读写。 |
| `inline const std::string& pcl::io::real_sense::RealSenseDevice::getSerialNumber ()` | [`io/include/pcl/io/real_sense/real_sense_device_manager.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/real_sense/real_sense_device_manager.h#L139) | — | 仅返回 `device_id_` 的当前值。 |
| `inline PXCCapture::Device& pcl::io::real_sense::RealSenseDevice::getPXCDevice ()` | [`io/include/pcl/io/real_sense/real_sense_device_manager.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/real_sense/real_sense_device_manager.h#L142) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `static void pcl::io::real_sense::RealSenseDevice::reset (RealSenseDevice::Ptr& device)` | [`io/include/pcl/io/real_sense/real_sense_device_manager.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/real_sense/real_sense_device_manager.h#L146) | — | 本层调用 `getSerialNumber`，没有独立的批量读写。 |
| `pcl::io::real_sense::RealSenseDevice::RealSenseDevice (const std::string& id)` | [`io/include/pcl/io/real_sense/real_sense_device_manager.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/real_sense/real_sense_device_manager.h#L162) | — | 函数体为空，仅保留接口或初始化列表。 |

## io/include/pcl/io/real_sense_2_grabber.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline void pcl::RealSense2Grabber::setDeviceOptions ( std::uint32_t width, std::uint32_t height, std::uint32_t fps = 30 )` | [`io/include/pcl/io/real_sense_2_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/real_sense_2_grabber.h#L76) | — | 本层调用 `reInitialize`，没有独立的批量读写。 |
| `std::string pcl::RealSense2Grabber::getName () const override` | [`io/include/pcl/io/real_sense_2_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/real_sense_2_grabber.h#L103) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |

## io/include/pcl/io/real_sense_grabber.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `virtual std::string pcl::RealSenseGrabber::getName () const` | [`io/include/pcl/io/real_sense_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/real_sense_grabber.h#L158) | — | 本层调用 `string`，没有独立的批量读写。 |
| `const Mode& pcl::RealSenseGrabber::getMode () const` | [`io/include/pcl/io/real_sense_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/real_sense_grabber.h#L213) | — | 仅返回 `mode_selected_` 的当前值。 |

## io/include/pcl/io/split.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename SequenceSequenceT> void pcl::split(SequenceSequenceT& result, std::string const& in, const char* const delimiters)` | [`io/include/pcl/io/split.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/split.h#L24) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |

## io/include/pcl/io/tar.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `unsigned int pcl::io::TARHeader::getFileSize ()` | [`io/include/pcl/io/tar.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/tar.h#L70) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `template <typename PointT> bool pcl::io::saveTARPointCloud (const std::string& , const PointCloud<PointT>& , const std::string& )` | [`io/include/pcl/io/tar.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/tar.h#L91) | — | 仅返回 `false` 的当前值。 |

## io/include/pcl/io/timestamp.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline std::string pcl::getTimestamp(const std::chrono::time_point<std::chrono::system_clock>& time = std::chrono::system_clock::now())` | [`io/include/pcl/io/timestamp.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/timestamp.h#L24) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline std::chrono::time_point<std::chrono::system_clock> pcl::parseTimestamp(std::string timestamp)` | [`io/include/pcl/io/timestamp.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/timestamp.h#L51) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## io/include/pcl/io/vlp_grabber.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template<typename IterT> void pcl::VLPGrabber::setLaserColorRGB (const IterT& begin, const IterT& end)` | [`io/include/pcl/io/vlp_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/vlp_grabber.h#L93) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |

## io/src/ascii_io.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::ASCIIReader::ASCIIReader ()` | [`io/src/ascii_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ascii_io.cpp#L50) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::ASCIIReader::~ASCIIReader () = default` | [`io/src/ascii_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ascii_io.cpp#L81) | — | 显式默认定义，未提供自有计算体。 |
| `int pcl::ASCIIReader::readHeader (const std::string& file_name, pcl::PCLPointCloud2& cloud, Eigen::Vector4f& origin, Eigen::Quaternionf& orientation, int& file_version, int& data_type, unsigned int& data_idx, const int offset)` | [`io/src/ascii_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ascii_io.cpp#L84) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `int pcl::ASCIIReader::read ( const std::string& file_name, pcl::PCLPointCloud2& cloud, Eigen::Vector4f& origin, Eigen::Quaternionf& orientation, int& file_version, const int offset)` | [`io/src/ascii_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ascii_io.cpp#L128) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `void pcl::ASCIIReader::setInputFields (const std::vector<pcl::PCLPointField>& fields)` | [`io/src/ascii_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ascii_io.cpp#L178) | — | 仅更新 `fields_`，无逐项遍历。 |
| `void pcl::ASCIIReader::setSepChars (const std::string &chars)` | [`io/src/ascii_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ascii_io.cpp#L185) | — | 仅更新 `sep_chars_`，无逐项遍历。 |
| `int pcl::ASCIIReader::parse ( const std::string& token, const pcl::PCLPointField& field, std::uint8_t* data_target)` | [`io/src/ascii_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ascii_io.cpp#L192) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `std::uint32_t pcl::ASCIIReader::typeSize (int type)` | [`io/src/ascii_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ascii_io.cpp#L223) | — | 本层调用 `getFieldSize`，没有独立的批量读写。 |

## io/src/auto_io.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `int pcl::io::load (const std::string& file_name, pcl::PCLPointCloud2& blob)` | [`io/src/auto_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/auto_io.cpp#L46) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `int pcl::io::load (const std::string& file_name, pcl::PolygonMesh& mesh)` | [`io/src/auto_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/auto_io.cpp#L68) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `int pcl::io::load (const std::string& file_name, pcl::TextureMesh& mesh)` | [`io/src/auto_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/auto_io.cpp#L88) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `int pcl::io::save (const std::string& file_name, const pcl::PCLPointCloud2& blob, unsigned precision)` | [`io/src/auto_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/auto_io.cpp#L104) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `int pcl::io::save (const std::string &file_name, const pcl::TextureMesh &tex_mesh, unsigned precision)` | [`io/src/auto_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/auto_io.cpp#L134) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `int pcl::io::save (const std::string &file_name, const pcl::PolygonMesh &poly_mesh, unsigned precision)` | [`io/src/auto_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/auto_io.cpp#L150) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## io/src/davidsdk_grabber.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::DavidSDKGrabber::DavidSDKGrabber ()` | [`io/src/davidsdk_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/davidsdk_grabber.cpp#L56) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::DavidSDKGrabber::~DavidSDKGrabber () noexcept` | [`io/src/davidsdk_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/davidsdk_grabber.cpp#L71) | — | 释放对象资源，未承担逐元素数值变换。 |
| `david::ServerInfo pcl::DavidSDKGrabber::connect (const std::string &address, std::uint16_t port)` | [`io/src/davidsdk_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/davidsdk_grabber.cpp#L90) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::DavidSDKGrabber::disconnect (const bool stop_server)` | [`io/src/davidsdk_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/davidsdk_grabber.cpp#L113) | — | 本层调用 `Disconnect`，没有独立的批量读写。 |
| `void pcl::DavidSDKGrabber::start ()` | [`io/src/davidsdk_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/davidsdk_grabber.cpp#L132) | — | 本层调用 `isRunning`，没有独立的批量读写。 |
| `void pcl::DavidSDKGrabber::stop ()` | [`io/src/davidsdk_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/davidsdk_grabber.cpp#L144) | — | 本层调用 `join`，没有独立的批量读写。 |
| `bool pcl::DavidSDKGrabber::isRunning () const` | [`io/src/davidsdk_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/davidsdk_grabber.cpp#L157) | — | 仅返回 `running_` 的当前值。 |
| `bool pcl::DavidSDKGrabber::isConnected () const` | [`io/src/davidsdk_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/davidsdk_grabber.cpp#L164) | — | 仅返回 `client_connected_` 的当前值。 |
| `std::string pcl::DavidSDKGrabber::getName () const` | [`io/src/davidsdk_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/davidsdk_grabber.cpp#L171) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `std::string pcl::DavidSDKGrabber::getLocalPath ()` | [`io/src/davidsdk_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/davidsdk_grabber.cpp#L178) | — | 仅返回 `local_path_` 的当前值。 |
| `std::string pcl::DavidSDKGrabber::getRemotePath ()` | [`io/src/davidsdk_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/davidsdk_grabber.cpp#L185) | — | 仅返回 `remote_path_` 的当前值。 |
| `void pcl::DavidSDKGrabber::setFileFormatToOBJ ()` | [`io/src/davidsdk_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/davidsdk_grabber.cpp#L192) | — | 仅更新 `file_format_`，无逐项遍历。 |
| `void pcl::DavidSDKGrabber::setFileFormatToPLY ()` | [`io/src/davidsdk_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/davidsdk_grabber.cpp#L199) | — | 仅更新 `file_format_`，无逐项遍历。 |
| `void pcl::DavidSDKGrabber::setFileFormatToSTL ()` | [`io/src/davidsdk_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/davidsdk_grabber.cpp#L206) | — | 仅更新 `file_format_`，无逐项遍历。 |
| `std::string pcl::DavidSDKGrabber::getFileFormat ()` | [`io/src/davidsdk_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/davidsdk_grabber.cpp#L213) | — | 仅返回 `file_format_` 的当前值。 |
| `void pcl::DavidSDKGrabber::setLocalPath (std::string path)` | [`io/src/davidsdk_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/davidsdk_grabber.cpp#L220) | — | 本层调用 `empty`，没有独立的批量读写。 |
| `void pcl::DavidSDKGrabber::setRemotePath (std::string path)` | [`io/src/davidsdk_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/davidsdk_grabber.cpp#L230) | — | 本层调用 `empty`，没有独立的批量读写。 |
| `void pcl::DavidSDKGrabber::setLocalAndRemotePaths (std::string local_path, std::string remote_path)` | [`io/src/davidsdk_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/davidsdk_grabber.cpp#L240) | — | 本层调用 `setLocalPath`，没有独立的批量读写。 |
| `bool pcl::DavidSDKGrabber::calibrate (double grid_size)` | [`io/src/davidsdk_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/davidsdk_grabber.cpp#L249) | — | 本层调用 `sls`，没有独立的批量读写。 |
| `bool pcl::DavidSDKGrabber::grabSingleCloud (pcl::PointCloud<pcl::PointXYZ> &cloud)` | [`io/src/davidsdk_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/davidsdk_grabber.cpp#L268) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool pcl::DavidSDKGrabber::grabSingleMesh (pcl::PolygonMesh &mesh)` | [`io/src/davidsdk_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/davidsdk_grabber.cpp#L311) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `float pcl::DavidSDKGrabber::getFramesPerSecond () const` | [`io/src/davidsdk_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/davidsdk_grabber.cpp#L352) | — | 本层调用 `lock`，没有独立的批量读写。 |
| `void pcl::DavidSDKGrabber::processGrabbing ()` | [`io/src/davidsdk_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/davidsdk_grabber.cpp#L360) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |

## io/src/depth_sense/depth_sense_device_manager.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::io::depth_sense::DepthSenseDeviceManager::DepthSenseDeviceManager ()` | [`io/src/depth_sense/depth_sense_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense/depth_sense_device_manager.cpp#L45) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::io::depth_sense::DepthSenseDeviceManager::~DepthSenseDeviceManager ()` | [`io/src/depth_sense/depth_sense_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense/depth_sense_device_manager.cpp#L58) | — | 释放对象资源，未承担逐元素数值变换。 |
| `std::string pcl::io::depth_sense::DepthSenseDeviceManager::captureDevice (DepthSenseGrabberImpl* grabber)` | [`io/src/depth_sense/depth_sense_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense/depth_sense_device_manager.cpp#L71) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `std::string pcl::io::depth_sense::DepthSenseDeviceManager::captureDevice (DepthSenseGrabberImpl* grabber, std::size_t index)` | [`io/src/depth_sense/depth_sense_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense/depth_sense_device_manager.cpp#L85) | — | 本层调用 `lock`，没有独立的批量读写。 |
| `std::string pcl::io::depth_sense::DepthSenseDeviceManager::captureDevice (DepthSenseGrabberImpl* grabber, const std::string& sn)` | [`io/src/depth_sense/depth_sense_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense/depth_sense_device_manager.cpp#L96) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `void pcl::io::depth_sense::DepthSenseDeviceManager::reconfigureDevice (const std::string& sn)` | [`io/src/depth_sense/depth_sense_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense/depth_sense_device_manager.cpp#L114) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::io::depth_sense::DepthSenseDeviceManager::startDevice (const std::string& sn)` | [`io/src/depth_sense/depth_sense_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense/depth_sense_device_manager.cpp#L127) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::io::depth_sense::DepthSenseDeviceManager::stopDevice (const std::string& sn)` | [`io/src/depth_sense/depth_sense_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense/depth_sense_device_manager.cpp#L143) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::io::depth_sense::DepthSenseDeviceManager::releaseDevice (const std::string& sn)` | [`io/src/depth_sense/depth_sense_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense/depth_sense_device_manager.cpp#L160) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `std::string pcl::io::depth_sense::DepthSenseDeviceManager::captureDevice (DepthSenseGrabberImpl* grabber, DepthSense::Device device)` | [`io/src/depth_sense/depth_sense_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense/depth_sense_device_manager.cpp#L170) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |

## io/src/depth_sense/depth_sense_grabber_impl.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::io::depth_sense::DepthSenseGrabberImpl::DepthSenseGrabberImpl (DepthSenseGrabber* parent, const std::string& device_id)` | [`io/src/depth_sense/depth_sense_grabber_impl.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense/depth_sense_grabber_impl.cpp#L43) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::io::depth_sense::DepthSenseGrabberImpl::~DepthSenseGrabberImpl () noexcept` | [`io/src/depth_sense/depth_sense_grabber_impl.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense/depth_sense_grabber_impl.cpp#L62) | — | 释放对象资源，未承担逐元素数值变换。 |
| `void pcl::io::depth_sense::DepthSenseGrabberImpl::start ()` | [`io/src/depth_sense/depth_sense_grabber_impl.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense/depth_sense_grabber_impl.cpp#L73) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::io::depth_sense::DepthSenseGrabberImpl::stop ()` | [`io/src/depth_sense/depth_sense_grabber_impl.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense/depth_sense_grabber_impl.cpp#L88) | — | 本层调用 `getInstance`，没有独立的批量读写。 |
| `float pcl::io::depth_sense::DepthSenseGrabberImpl::getFramesPerSecond () const` | [`io/src/depth_sense/depth_sense_grabber_impl.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense/depth_sense_grabber_impl.cpp#L98) | — | 本层调用 `lock`，没有独立的批量读写。 |
| `void pcl::io::depth_sense::DepthSenseGrabberImpl::setConfidenceThreshold (int threshold)` | [`io/src/depth_sense/depth_sense_grabber_impl.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense/depth_sense_grabber_impl.cpp#L105) | — | 本层调用 `getInstance`，没有独立的批量读写。 |
| `void pcl::io::depth_sense::DepthSenseGrabberImpl::enableTemporalFiltering (DepthSenseGrabber::TemporalFilteringType type, std::size_t window_size)` | [`io/src/depth_sense/depth_sense_grabber_impl.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense/depth_sense_grabber_impl.cpp#L112) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::io::depth_sense::DepthSenseGrabberImpl::setCameraParameters (const DepthSense::StereoCameraParameters& parameters)` | [`io/src/depth_sense/depth_sense_grabber_impl.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense/depth_sense_grabber_impl.cpp#L145) | — | 本层调用 `reset`，没有独立的批量读写。 |
| `void pcl::io::depth_sense::DepthSenseGrabberImpl::configureDepthNode (DepthSense::DepthNode node) const` | [`io/src/depth_sense/depth_sense_grabber_impl.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense/depth_sense_grabber_impl.cpp#L151) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::io::depth_sense::DepthSenseGrabberImpl::configureColorNode (DepthSense::ColorNode node) const` | [`io/src/depth_sense/depth_sense_grabber_impl.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense/depth_sense_grabber_impl.cpp#L165) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::io::depth_sense::DepthSenseGrabberImpl::onDepthDataReceived (DepthSense::DepthNode, DepthSense::DepthNode::NewSampleReceivedData data)` | [`io/src/depth_sense/depth_sense_grabber_impl.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense/depth_sense_grabber_impl.cpp#L177) | — | 循环围绕 `push` 的逐项结果组织，未识别出可单独合批的后处理。 |
| `void pcl::io::depth_sense::DepthSenseGrabberImpl::onColorDataReceived (DepthSense::ColorNode, DepthSense::ColorNode::NewSampleReceivedData data)` | [`io/src/depth_sense/depth_sense_grabber_impl.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense/depth_sense_grabber_impl.cpp#L230) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |

## io/src/depth_sense_grabber.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::DepthSenseGrabber::DepthSenseGrabber (const std::string& device_id)` | [`io/src/depth_sense_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense_grabber.cpp#L41) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::DepthSenseGrabber::~DepthSenseGrabber () noexcept` | [`io/src/depth_sense_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense_grabber.cpp#L47) | — | 释放对象资源，未承担逐元素数值变换。 |
| `void pcl::DepthSenseGrabber::start ()` | [`io/src/depth_sense_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense_grabber.cpp#L52) | — | 本层调用 `start`，没有独立的批量读写。 |
| `void pcl::DepthSenseGrabber::stop ()` | [`io/src/depth_sense_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense_grabber.cpp#L58) | — | 本层调用 `stop`，没有独立的批量读写。 |
| `bool pcl::DepthSenseGrabber::isRunning () const` | [`io/src/depth_sense_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense_grabber.cpp#L64) | — | 仅返回 `p_->is_running_` 的当前值。 |
| `float pcl::DepthSenseGrabber::getFramesPerSecond () const` | [`io/src/depth_sense_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense_grabber.cpp#L70) | — | 本层调用 `getFramesPerSecond`，没有独立的批量读写。 |
| `void pcl::DepthSenseGrabber::setConfidenceThreshold (int threshold)` | [`io/src/depth_sense_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense_grabber.cpp#L76) | — | 本层调用 `setConfidenceThreshold`，没有独立的批量读写。 |
| `void pcl::DepthSenseGrabber::enableTemporalFiltering (TemporalFilteringType type, std::size_t window_size)` | [`io/src/depth_sense_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense_grabber.cpp#L82) | — | 本层调用 `enableTemporalFiltering`，没有独立的批量读写。 |
| `void pcl::DepthSenseGrabber::disableTemporalFiltering ()` | [`io/src/depth_sense_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense_grabber.cpp#L88) | — | 本层调用 `enableTemporalFiltering`，没有独立的批量读写。 |
| `std::string pcl::DepthSenseGrabber::getDeviceSerialNumber () const` | [`io/src/depth_sense_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/depth_sense_grabber.cpp#L94) | — | 仅返回 `p_->device_id_` 的当前值。 |

## io/src/dinast_grabber.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::DinastGrabber::DinastGrabber (const int device_position)` | [`io/src/dinast_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/dinast_grabber.cpp#L44) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::DinastGrabber::~DinastGrabber () noexcept` | [`io/src/dinast_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/dinast_grabber.cpp#L53) | — | 释放对象资源，未承担逐元素数值变换。 |
| `bool pcl::DinastGrabber::isRunning () const` | [`io/src/dinast_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/dinast_grabber.cpp#L75) | — | 仅返回 `running_` 的当前值。 |
| `float pcl::DinastGrabber::getFramesPerSecond () const` | [`io/src/dinast_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/dinast_grabber.cpp#L82) | — | 本层调用 `getTime`，没有独立的批量读写。 |
| `void pcl::DinastGrabber::onInit (const int device_position)` | [`io/src/dinast_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/dinast_grabber.cpp#L94) | — | 本层调用 `setupDevice`，没有独立的批量读写。 |
| `void pcl::DinastGrabber::setupDevice (int device_position, const int id_vendor, const int id_product)` | [`io/src/dinast_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/dinast_grabber.cpp#L103) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `std::string pcl::DinastGrabber::getDeviceVersion ()` | [`io/src/dinast_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/dinast_grabber.cpp#L188) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::DinastGrabber::start ()` | [`io/src/dinast_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/dinast_grabber.cpp#L200) | — | 本层调用 `USBTxControlData`，没有独立的批量读写。 |
| `void pcl::DinastGrabber::stop ()` | [`io/src/dinast_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/dinast_grabber.cpp#L210) | — | 本层调用 `USBTxControlData`，没有独立的批量读写。 |
| `void pcl::DinastGrabber::readImage ()` | [`io/src/dinast_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/dinast_grabber.cpp#L220) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `bool pcl::DinastGrabber::USBRxControlData (const unsigned char req_code, unsigned char *buffer, int length)` | [`io/src/dinast_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/dinast_grabber.cpp#L350) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool pcl::DinastGrabber::USBTxControlData (const unsigned char req_code, unsigned char *buffer, int length)` | [`io/src/dinast_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/dinast_grabber.cpp#L374) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `int pcl::DinastGrabber::checkHeader ()` | [`io/src/dinast_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/dinast_grabber.cpp#L402) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `void pcl::DinastGrabber::captureThreadFunction ()` | [`io/src/dinast_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/dinast_grabber.cpp#L428) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |

## io/src/ensenso_grabber.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `void ensensoExceptionHandling (const NxLibException& ex, const std::string& func_nam)` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L51) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `pcl::EnsensoGrabber::EnsensoGrabber ()` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L65) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::EnsensoGrabber::~EnsensoGrabber () noexcept` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L85) | — | 释放对象资源，未承担逐元素数值变换。 |
| `int pcl::EnsensoGrabber::enumDevices () const` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L107) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `bool pcl::EnsensoGrabber::openDevice (const int device)` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L146) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool pcl::EnsensoGrabber::closeDevice ()` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L179) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::EnsensoGrabber::start ()` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L202) | — | 本层调用 `isRunning`，没有独立的批量读写。 |
| `void pcl::EnsensoGrabber::stop ()` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L217) | — | 本层调用 `join`，没有独立的批量读写。 |
| `bool pcl::EnsensoGrabber::isRunning () const` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L230) | — | 仅返回 `running_` 的当前值。 |
| `bool pcl::EnsensoGrabber::isTcpPortOpen () const` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L237) | — | 仅返回 `tcp_open_` 的当前值。 |
| `std::string pcl::EnsensoGrabber::getName () const` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L244) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `bool pcl::EnsensoGrabber::configureCapture (const bool auto_exposure, const bool auto_gain, const int bining, const float exposure, const bool front_light, const int gain, const bool gain_boost, const bool hardware_gamma, const bool hdr, const int pixel_clock, const bool projector, const int target_brightness, const std::string trigger_mode, const bool use_disparity_map_area_of_interest) const` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L251) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool pcl::EnsensoGrabber::initExtrinsicCalibration (const int grid_spacing) const` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L349) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool pcl::EnsensoGrabber::clearCalibrationPatternBuffer () const` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L378) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `int pcl::EnsensoGrabber::captureCalibrationPattern () const` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L400) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool pcl::EnsensoGrabber::estimateCalibrationPatternPose (Eigen::Affine3d &pattern_pose) const` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L424) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool pcl::EnsensoGrabber::computeCalibrationMatrix (const std::vector<Eigen::Affine3d, Eigen::aligned_allocator<Eigen::Affine3d> > &robot_poses, std::string &json, const std::string setup, const std::string target, const Eigen::Affine3d &guess_tf, const bool pretty_format) const` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L452) | — | 循环围绕 `erase` 的逐项结果组织，未识别出可单独合批的后处理。 |
| `bool pcl::EnsensoGrabber::storeEEPROMExtrinsicCalibration () const` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L544) | — | 本层调用 `store`，没有独立的批量读写。 |
| `bool pcl::EnsensoGrabber::clearEEPROMExtrinsicCalibration () const` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L561) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool pcl::EnsensoGrabber::setExtrinsicCalibration (const double euler_angle, Eigen::Vector3d &rotation_axis, const Eigen::Vector3d &translation, const std::string target) const` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L579) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `bool pcl::EnsensoGrabber::setExtrinsicCalibration (const std::string target) const` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L613) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `bool pcl::EnsensoGrabber::setExtrinsicCalibration (const Eigen::Affine3d &transformation, const std::string target) const` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L624) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `float pcl::EnsensoGrabber::getFramesPerSecond () const` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L643) | — | 本层调用 `lock`，没有独立的批量读写。 |
| `bool pcl::EnsensoGrabber::openTcpPort (const int port)` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L651) | — | 本层调用 `nxLibOpenTcpPort`，没有独立的批量读写。 |
| `bool pcl::EnsensoGrabber::closeTcpPort ()` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L668) | — | 本层调用 `nxLibCloseTcpPort`，没有独立的批量读写。 |
| `std::string pcl::EnsensoGrabber::getTreeAsJson (const bool pretty_format) const` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L685) | — | 本层调用 `asJson`，没有独立的批量读写。 |
| `std::string pcl::EnsensoGrabber::getResultAsJson (const bool pretty_format) const` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L700) | — | 本层调用 `cmd`，没有独立的批量读写。 |
| `bool pcl::EnsensoGrabber::jsonTransformationToEulerAngles (const std::string &json, double &x, double &y, double &z, double &w, double &p, double &r) const` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L717) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool pcl::EnsensoGrabber::jsonTransformationToAngleAxis (const std::string json, double &alpha, Eigen::Vector3d &axis, Eigen::Vector3d &translation) const` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L752) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool pcl::EnsensoGrabber::jsonTransformationToMatrix (const std::string transformation, Eigen::Affine3d &matrix) const` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L781) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `bool pcl::EnsensoGrabber::eulerAnglesTransformationToJson (const double x, const double y, const double z, const double w, const double p, const double r, std::string &json, const bool pretty_format) const` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L820) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool pcl::EnsensoGrabber::angleAxisTransformationToJson (const double x, const double y, const double z, const double rx, const double ry, const double rz, const double alpha, std::string &json, const bool pretty_format) const` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L859) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool pcl::EnsensoGrabber::matrixTransformationToJson (const Eigen::Affine3d &matrix, std::string &json, const bool pretty_format) const` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L895) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `std::uint64_t pcl::EnsensoGrabber::getPCLStamp (const double ensenso_stamp)` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L937) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `std::string pcl::EnsensoGrabber::getOpenCVType (const int channels, const int bpe, const bool isFlt)` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L948) | — | 本层调用 `str`，没有独立的批量读写。 |
| `void pcl::EnsensoGrabber::processGrabbing ()` | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L959) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |

## io/src/hdl_grabber.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::HDLGrabber::HDLGrabber (const std::string& correctionsFile, const std::string& pcapFile)` | [`io/src/hdl_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/hdl_grabber.cpp#L59) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::HDLGrabber::HDLGrabber (const boost::asio::ip::address& ipAddress, const std::uint16_t port, const std::string& correctionsFile)` | [`io/src/hdl_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/hdl_grabber.cpp#L88) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::HDLGrabber::~HDLGrabber () noexcept` | [`io/src/hdl_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/hdl_grabber.cpp#L118) | — | 释放对象资源，未承担逐元素数值变换。 |
| `void pcl::HDLGrabber::initialize (const std::string& correctionsFile)` | [`io/src/hdl_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/hdl_grabber.cpp#L131) | — | 按 `i < HDL_NUM_ROT_ANGLES` 调用 `reset`，暂未识别出可省去的独立数值操作或数据重排。 |
| `void pcl::HDLGrabber::loadCorrectionsFile (const std::string& correctionsFile)` | [`io/src/hdl_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/hdl_grabber.cpp#L193) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `void pcl::HDLGrabber::loadHDL32Corrections ()` | [`io/src/hdl_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/hdl_grabber.cpp#L259) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `boost::asio::ip::address pcl::HDLGrabber::getDefaultNetworkAddress ()` | [`io/src/hdl_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/hdl_grabber.cpp#L287) | — | 本层调用 `make_address`，没有独立的批量读写。 |
| `void pcl::HDLGrabber::processVelodynePackets ()` | [`io/src/hdl_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/hdl_grabber.cpp#L294) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `void pcl::HDLGrabber::toPointClouds (HDLDataPacket *dataPacket)` | [`io/src/hdl_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/hdl_grabber.cpp#L310) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `void pcl::HDLGrabber::computeXYZI (pcl::PointXYZI& point, std::uint16_t azimuth, HDLLaserReturn laserReturn, HDLLaserCorrection correction) const` | [`io/src/hdl_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/hdl_grabber.cpp#L394) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::HDLGrabber::fireCurrentSweep ()` | [`io/src/hdl_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/hdl_grabber.cpp#L437) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::HDLGrabber::fireCurrentScan (const std::uint16_t startAngle, const std::uint16_t endAngle)` | [`io/src/hdl_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/hdl_grabber.cpp#L451) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::HDLGrabber::enqueueHDLPacket (const std::uint8_t *data, std::size_t bytesReceived)` | [`io/src/hdl_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/hdl_grabber.cpp#L469) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `void pcl::HDLGrabber::start ()` | [`io/src/hdl_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/hdl_grabber.cpp#L483) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::HDLGrabber::stop ()` | [`io/src/hdl_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/hdl_grabber.cpp#L532) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool pcl::HDLGrabber::isRunning () const` | [`io/src/hdl_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/hdl_grabber.cpp#L571) | — | 本层调用 `isEmpty`，没有独立的批量读写。 |
| `std::string pcl::HDLGrabber::getName () const` | [`io/src/hdl_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/hdl_grabber.cpp#L578) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `float pcl::HDLGrabber::getFramesPerSecond () const` | [`io/src/hdl_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/hdl_grabber.cpp#L585) | — | 仅返回 `0.0f` 的当前值。 |
| `void pcl::HDLGrabber::filterPackets (const boost::asio::ip::address& ipAddress, const std::uint16_t port)` | [`io/src/hdl_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/hdl_grabber.cpp#L592) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::HDLGrabber::setLaserColorRGB (const pcl::RGB& color, const std::uint8_t laserNumber)` | [`io/src/hdl_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/hdl_grabber.cpp#L601) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `bool pcl::HDLGrabber::isAddressUnspecified (const boost::asio::ip::address& ipAddress)` | [`io/src/hdl_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/hdl_grabber.cpp#L612) | — | 本层调用 `is_unspecified`，没有独立的批量读写。 |
| `void pcl::HDLGrabber::setMaximumDistanceThreshold (float &maxThreshold)` | [`io/src/hdl_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/hdl_grabber.cpp#L619) | — | 仅更新 `max_distance_threshold_`，无逐项遍历。 |
| `void pcl::HDLGrabber::setMinimumDistanceThreshold (float &minThreshold)` | [`io/src/hdl_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/hdl_grabber.cpp#L626) | — | 仅更新 `min_distance_threshold_`，无逐项遍历。 |
| `float pcl::HDLGrabber::getMaximumDistanceThreshold () const` | [`io/src/hdl_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/hdl_grabber.cpp#L633) | — | 仅返回 `max_distance_threshold_` 的当前值。 |
| `float pcl::HDLGrabber::getMinimumDistanceThreshold () const` | [`io/src/hdl_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/hdl_grabber.cpp#L640) | — | 仅返回 `min_distance_threshold_` 的当前值。 |
| `std::uint8_t pcl::HDLGrabber::getMaximumNumberOfLasers () const` | [`io/src/hdl_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/hdl_grabber.cpp#L647) | — | 仅返回 `HDL_MAX_NUM_LASERS` 的当前值。 |
| `void pcl::HDLGrabber::readPacketsFromSocket ()` | [`io/src/hdl_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/hdl_grabber.cpp#L654) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `void pcl::HDLGrabber::readPacketsFromPcap ()` | [`io/src/hdl_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/hdl_grabber.cpp#L683) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |

## io/src/ifs_io.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `bool 匿名::readAndMatchString (std::istream &fs, const std::string &expected)` | [`io/src/ifs_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ifs_io.cpp#L58) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `int pcl::IFSReader::readHeader (const std::string &file_name, pcl::PCLPointCloud2 &cloud, int &ifs_version, unsigned int &data_idx)` | [`io/src/ifs_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ifs_io.cpp#L83) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `int pcl::IFSReader::read (const std::string &file_name, pcl::PCLPointCloud2 &cloud, int &ifs_version)` | [`io/src/ifs_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ifs_io.cpp#L202) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `int pcl::IFSReader::read (const std::string &file_name, pcl::PolygonMesh &mesh, int &ifs_version)` | [`io/src/ifs_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ifs_io.cpp#L254) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `int pcl::IFSWriter::write (const std::string &file_name, const pcl::PCLPointCloud2 &cloud, const std::string& cloud_name)` | [`io/src/ifs_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ifs_io.cpp#L346) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |

## io/src/image_depth.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::io::DepthImage::DepthImage (FrameWrapper::Ptr depth_metadata, float baseline, float focal_length, std::uint64_t shadow_value, std::uint64_t no_sample_value)` | [`io/src/image_depth.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_depth.cpp#L48) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::io::DepthImage::DepthImage (FrameWrapper::Ptr depth_metadata, float baseline, float focal_length, std::uint64_t shadow_value, std::uint64_t no_sample_value, Timestamp timestamp)` | [`io/src/image_depth.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_depth.cpp#L58) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::io::DepthImage::~DepthImage () = default` | [`io/src/image_depth.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_depth.cpp#L68) | — | 显式默认定义，未提供自有计算体。 |
| `const unsigned short* pcl::io::DepthImage::getData ()` | [`io/src/image_depth.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_depth.cpp#L70) | — | 本层调用 `getData`，没有独立的批量读写。 |
| `int pcl::io::DepthImage::getDataSize () const` | [`io/src/image_depth.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_depth.cpp#L77) | — | 本层调用 `getDataSize`，没有独立的批量读写。 |
| `const FrameWrapper::Ptr pcl::io::DepthImage::getMetaData () const` | [`io/src/image_depth.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_depth.cpp#L84) | — | 仅返回 `wrapper_` 的当前值。 |
| `float pcl::io::DepthImage::getBaseline () const` | [`io/src/image_depth.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_depth.cpp#L91) | — | 仅返回 `baseline_` 的当前值。 |
| `float pcl::io::DepthImage::getFocalLength () const` | [`io/src/image_depth.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_depth.cpp#L98) | — | 仅返回 `focal_length_` 的当前值。 |
| `std::uint64_t pcl::io::DepthImage::getShadowValue () const` | [`io/src/image_depth.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_depth.cpp#L105) | — | 仅返回 `shadow_value_` 的当前值。 |
| `std::uint64_t pcl::io::DepthImage::getNoSampleValue () const` | [`io/src/image_depth.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_depth.cpp#L112) | — | 仅返回 `no_sample_value_` 的当前值。 |
| `unsigned pcl::io::DepthImage::getWidth () const` | [`io/src/image_depth.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_depth.cpp#L119) | — | 本层调用 `getWidth`，没有独立的批量读写。 |
| `unsigned pcl::io::DepthImage::getHeight () const` | [`io/src/image_depth.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_depth.cpp#L126) | — | 本层调用 `getHeight`，没有独立的批量读写。 |
| `unsigned pcl::io::DepthImage::getFrameID () const` | [`io/src/image_depth.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_depth.cpp#L133) | — | 本层调用 `getFrameID`，没有独立的批量读写。 |
| `std::uint64_t pcl::io::DepthImage::getTimestamp () const` | [`io/src/image_depth.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_depth.cpp#L140) | — | 本层调用 `getTimestamp`，没有独立的批量读写。 |
| `pcl::io::DepthImage::Timestamp pcl::io::DepthImage::getSystemTimestamp () const` | [`io/src/image_depth.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_depth.cpp#L147) | — | 仅返回 `timestamp_` 的当前值。 |

## io/src/image_grabber.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::ImageGrabberBase::ImageGrabberImpl::ImageGrabberImpl (pcl::ImageGrabberBase& grabber, const std::string& dir, float frames_per_second, bool repeat, bool pclzf_mode)` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L176) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::ImageGrabberBase::ImageGrabberImpl::ImageGrabberImpl (pcl::ImageGrabberBase& grabber, const std::string& depth_dir, const std::string& rgb_dir, float frames_per_second, bool repeat)` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L198) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::ImageGrabberBase::ImageGrabberImpl::ImageGrabberImpl (pcl::ImageGrabberBase& grabber, const std::vector<std::string>& depth_image_files, float frames_per_second, bool repeat)` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L212) | — | 函数体为空，仅保留接口或初始化列表。 |
| `void pcl::ImageGrabberBase::ImageGrabberImpl::loadNextCloud ()` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L225) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::ImageGrabberBase::ImageGrabberImpl::trigger ()` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L244) | — | 本层调用 `publish`，没有独立的批量读写。 |
| `void pcl::ImageGrabberBase::ImageGrabberImpl::loadDepthAndRGBFiles (const std::string &dir)` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L256) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `void pcl::ImageGrabberBase::ImageGrabberImpl::loadDepthAndRGBFiles (const std::string &depth_dir, const std::string &rgb_dir)` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L292) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `void pcl::ImageGrabberBase::ImageGrabberImpl::loadPCLZFFiles (const std::string &dir)` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L355) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `bool pcl::ImageGrabberBase::ImageGrabberImpl::isValidExtension (const std::string &extension) const` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L401) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::ImageGrabberBase::ImageGrabberImpl::rewindOnce ()` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L418) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool pcl::ImageGrabberBase::ImageGrabberImpl::getTimestampFromFilepath ( const std::string &filepath, std::uint64_t &timestamp) const` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L426) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `bool pcl::ImageGrabberBase::ImageGrabberImpl::getCloudAt (std::size_t idx, pcl::PCLPointCloud2 &blob, Eigen::Vector4f &origin, Eigen::Quaternionf &orientation, double &fx, double &fy, double &cx, double &cy) const` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L446) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `bool pcl::ImageGrabberBase::ImageGrabberImpl::getCloudPCLZF (std::size_t idx, pcl::PCLPointCloud2 &blob, Eigen::Vector4f &origin, Eigen::Quaternionf &orientation, double &fx, double &fy, double &cx, double &cy) const` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L605) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `bool pcl::ImageGrabberBase::ImageGrabberImpl::getVtkImage ( const std::string &filename, vtkSmartPointer<vtkImageData> &image) const` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L734) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `size_t pcl::ImageGrabberBase::ImageGrabberImpl::numFrames () const` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L791) | — | 本层调用 `size`，没有独立的批量读写。 |
| `pcl::ImageGrabberBase::ImageGrabberBase (const std::string& directory, float frames_per_second, bool repeat, bool pclzf_mode)` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L800) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::ImageGrabberBase::ImageGrabberBase (const std::string& depth_directory, const std::string &rgb_directory, float frames_per_second, bool repeat)` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L806) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::ImageGrabberBase::ImageGrabberBase (const std::vector<std::string>& depth_image_files, float frames_per_second, bool repeat)` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L812) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::ImageGrabberBase::~ImageGrabberBase () noexcept` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L818) | — | 释放对象资源，未承担逐元素数值变换。 |
| `void pcl::ImageGrabberBase::start ()` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L825) | — | 本层调用 `start`，没有独立的批量读写。 |
| `void pcl::ImageGrabberBase::stop ()` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L838) | — | 本层调用 `stop`，没有独立的批量读写。 |
| `void pcl::ImageGrabberBase::trigger ()` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L849) | — | 本层调用 `trigger`，没有独立的批量读写。 |
| `bool pcl::ImageGrabberBase::isRunning () const` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L858) | — | 仅返回 `impl_->running_` 的当前值。 |
| `std::string pcl::ImageGrabberBase::getName () const` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L865) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::ImageGrabberBase::rewind ()` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L872) | — | 仅更新 `impl_->cur_frame_`，无逐项遍历。 |
| `float pcl::ImageGrabberBase::getFramesPerSecond () const` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L879) | — | 仅返回 `impl_->frames_per_second_` 的当前值。 |
| `bool pcl::ImageGrabberBase::isRepeatOn () const` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L886) | — | 仅返回 `impl_->repeat_` 的当前值。 |
| `void pcl::ImageGrabberBase::setRGBImageFiles (const std::vector<std::string>& rgb_image_files)` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L893) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::ImageGrabberBase::setCameraIntrinsics (const double focal_length_x, const double focal_length_y, const double principal_point_x, const double principal_point_y)` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L902) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::ImageGrabberBase::getCameraIntrinsics (double &focal_length_x, double &focal_length_y, double &principal_point_x, double &principal_point_y) const` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L921) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::ImageGrabberBase::setDepthImageUnits (const float units)` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L936) | — | 仅更新 `impl_->depth_image_units_`，无逐项遍历。 |
| `size_t pcl::ImageGrabberBase::numFrames () const` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L942) | — | 本层调用 `numFrames`，没有独立的批量读写。 |
| `bool pcl::ImageGrabberBase::getCloudAt (std::size_t idx, pcl::PCLPointCloud2 &blob, Eigen::Vector4f &origin, Eigen::Quaternionf &orientation) const` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L949) | — | 本层调用 `getCloudAt`，没有独立的批量读写。 |
| `bool pcl::ImageGrabberBase::atLastFrame () const` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L960) | — | 本层调用 `numFrames`，没有独立的批量读写。 |
| `std::string pcl::ImageGrabberBase::getCurrentDepthFileName () const` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L967) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `std::string pcl::ImageGrabberBase::getPrevDepthFileName () const` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L979) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `std::string pcl::ImageGrabberBase::getDepthFileNameAtIndex (std::size_t idx) const` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L992) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `bool pcl::ImageGrabberBase::getTimestampAtIndex (std::size_t idx, std::uint64_t &timestamp) const` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L1005) | — | 本层调用 `getTimestampFromFilepath`，没有独立的批量读写。 |
| `void pcl::ImageGrabberBase::setNumberOfThreads (unsigned int nr_threads)` | [`io/src/image_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_grabber.cpp#L1017) | — | 仅更新 `impl_->num_threads_`，无逐项遍历。 |

## io/src/image_ir.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::io::IRImage::IRImage (FrameWrapper::Ptr ir_metadata)` | [`io/src/image_ir.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_ir.cpp#L46) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::io::IRImage::IRImage (FrameWrapper::Ptr ir_metadata, Timestamp time)` | [`io/src/image_ir.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_ir.cpp#L52) | — | 函数体为空，仅保留接口或初始化列表。 |
| `const unsigned short* pcl::io::IRImage::getData ()` | [`io/src/image_ir.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_ir.cpp#L58) | — | 本层调用 `getData`，没有独立的批量读写。 |
| `int pcl::io::IRImage::getDataSize () const` | [`io/src/image_ir.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_ir.cpp#L65) | — | 本层调用 `getDataSize`，没有独立的批量读写。 |
| `const FrameWrapper::Ptr pcl::io::IRImage::getMetaData () const` | [`io/src/image_ir.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_ir.cpp#L72) | — | 仅返回 `wrapper_` 的当前值。 |
| `unsigned pcl::io::IRImage::getWidth () const` | [`io/src/image_ir.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_ir.cpp#L79) | — | 本层调用 `getWidth`，没有独立的批量读写。 |
| `unsigned pcl::io::IRImage::getHeight () const` | [`io/src/image_ir.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_ir.cpp#L86) | — | 本层调用 `getHeight`，没有独立的批量读写。 |
| `unsigned pcl::io::IRImage::getFrameID () const` | [`io/src/image_ir.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_ir.cpp#L93) | — | 本层调用 `getFrameID`，没有独立的批量读写。 |
| `std::uint64_t pcl::io::IRImage::getTimestamp () const` | [`io/src/image_ir.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_ir.cpp#L100) | — | 本层调用 `getTimestamp`，没有独立的批量读写。 |
| `pcl::io::IRImage::Timestamp pcl::io::IRImage::getSystemTimestamp () const` | [`io/src/image_ir.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_ir.cpp#L107) | — | 仅返回 `timestamp_` 的当前值。 |

## io/src/image_rgb24.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::io::ImageRGB24::ImageRGB24 (FrameWrapper::Ptr image_metadata)` | [`io/src/image_rgb24.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_rgb24.cpp#L48) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::io::ImageRGB24::ImageRGB24 (FrameWrapper::Ptr image_metadata, Timestamp timestamp)` | [`io/src/image_rgb24.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_rgb24.cpp#L53) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::io::ImageRGB24::~ImageRGB24 () noexcept = default` | [`io/src/image_rgb24.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_rgb24.cpp#L58) | — | 显式默认定义，未提供自有计算体。 |
| `bool pcl::io::ImageRGB24::isResizingSupported (unsigned input_width, unsigned input_height, unsigned output_width, unsigned output_height) const` | [`io/src/image_rgb24.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_rgb24.cpp#L60) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |

## io/src/image_yuv422.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::io::ImageYUV422::ImageYUV422 (FrameWrapper::Ptr image_metadata)` | [`io/src/image_yuv422.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_yuv422.cpp#L47) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::io::ImageYUV422::ImageYUV422 (FrameWrapper::Ptr image_metadata, Timestamp timestamp)` | [`io/src/image_yuv422.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_yuv422.cpp#L52) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::io::ImageYUV422::~ImageYUV422 () noexcept = default` | [`io/src/image_yuv422.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_yuv422.cpp#L57) | — | 显式默认定义，未提供自有计算体。 |
| `bool pcl::io::ImageYUV422::isResizingSupported (unsigned input_width, unsigned input_height, unsigned output_width, unsigned output_height) const` | [`io/src/image_yuv422.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_yuv422.cpp#L59) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |

## io/src/io_exception.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::io::IOException::IOException (const std::string& function_name, const std::string& file_name, unsigned line_number, const std::string& message)` | [`io/src/io_exception.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/io_exception.cpp#L39) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::io::IOException::~IOException () noexcept = default` | [`io/src/io_exception.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/io_exception.cpp#L50) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::io::IOException& pcl::io::IOException::operator = (const IOException& exception)` | [`io/src/io_exception.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/io_exception.cpp#L52) | — | 逐成员复制单个对象，容器成员沿用原赋值操作。 |
| `const char* pcl::io::IOException::what () const noexcept` | [`io/src/io_exception.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/io_exception.cpp#L59) | — | 本层调用 `c_str`，没有独立的批量读写。 |
| `const std::string& pcl::io::IOException::getFunctionName () const` | [`io/src/io_exception.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/io_exception.cpp#L65) | — | 仅返回 `function_name_` 的当前值。 |
| `const std::string& pcl::io::IOException::getFileName () const` | [`io/src/io_exception.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/io_exception.cpp#L71) | — | 仅返回 `file_name_` 的当前值。 |
| `unsigned pcl::io::IOException::getLineNumber () const` | [`io/src/io_exception.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/io_exception.cpp#L77) | — | 仅返回 `line_number_` 的当前值。 |

## io/src/libpng_wrapper.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `void 匿名::user_read_data (png_structp png_ptr, png_bytep data, png_size_t length)` | [`io/src/libpng_wrapper.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/libpng_wrapper.cpp#L55) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `void 匿名::user_write_data (png_structp png_ptr, png_bytep data, png_size_t length)` | [`io/src/libpng_wrapper.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/libpng_wrapper.cpp#L65) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `void 匿名::user_flush_data (png_structp)` | [`io/src/libpng_wrapper.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/libpng_wrapper.cpp#L73) | — | 函数体为空，仅保留接口或初始化列表。 |
| `template<typename T> void pcl::io::encodeImageToPNG (typename std::vector<T>& image_arg, std::size_t width_arg, std::size_t height_arg, int image_format_arg, typename std::vector<std::uint8_t>& pngData_arg, int png_level_arg)` | [`io/src/libpng_wrapper.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/libpng_wrapper.cpp#L84) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `template<typename T> void pcl::io::decodePNGImage (typename std::vector<std::uint8_t>& pngData_arg, typename std::vector<T>& imageData_arg, std::size_t& width_arg, std::size_t& height_arg, unsigned int& channels_arg)` | [`io/src/libpng_wrapper.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/libpng_wrapper.cpp#L176) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `void pcl::io::encodeMonoImageToPNG (std::vector<std::uint8_t>& image_arg, std::size_t width_arg, std::size_t height_arg, std::vector<std::uint8_t>& pngData_arg, int png_level_arg)` | [`io/src/libpng_wrapper.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/libpng_wrapper.cpp#L261) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::io::encodeMonoImageToPNG (std::vector<std::uint16_t>& image_arg, std::size_t width_arg, std::size_t height_arg, std::vector<std::uint8_t>& pngData_arg, int png_level_arg)` | [`io/src/libpng_wrapper.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/libpng_wrapper.cpp#L274) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::io::encodeRGBImageToPNG (std::vector<std::uint8_t>& image_arg, std::size_t width_arg, std::size_t height_arg, std::vector<std::uint8_t>& pngData_arg, int png_level_arg)` | [`io/src/libpng_wrapper.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/libpng_wrapper.cpp#L287) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::io::encodeRGBImageToPNG (std::vector<std::uint16_t>& image_arg, std::size_t width_arg, std::size_t height_arg, std::vector<std::uint8_t>& pngData_arg, int png_level_arg)` | [`io/src/libpng_wrapper.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/libpng_wrapper.cpp#L300) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::io::decodePNGToImage (std::vector<std::uint8_t>& pngData_arg, std::vector<std::uint8_t>& imageData_arg, std::size_t& width_arg, std::size_t& height_arg, unsigned int& channels_arg)` | [`io/src/libpng_wrapper.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/libpng_wrapper.cpp#L313) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::io::decodePNGToImage (std::vector<std::uint8_t>& pngData_arg, std::vector<std::uint16_t>& imageData_arg, std::size_t& width_arg, std::size_t& height_arg, unsigned int& channels_arg)` | [`io/src/libpng_wrapper.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/libpng_wrapper.cpp#L324) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## io/src/lzf.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `unsigned int pcl::lzfCompress (const void *const in_data, unsigned int in_len, void *out_data, unsigned int out_len)` | [`io/src/lzf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/lzf.cpp#L89) | — | LZF 的字节流位置受此前匹配或控制字决定，重叠回拷与令牌顺序须保持。 |
| `unsigned int pcl::lzfDecompress (const void *const in_data, unsigned int in_len, void *out_data, unsigned int out_len)` | [`io/src/lzf.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/lzf.cpp#L276) | — | LZF 的字节流位置受此前匹配或控制字决定，重叠回拷与令牌顺序须保持。 |

## io/src/lzf_image_io.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `bool pcl::io::LZFImageWriter::saveImageBlob (const char* data, std::size_t data_size, const std::string &filename)` | [`io/src/lzf_image_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/lzf_image_io.cpp#L62) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `std::uint32_t pcl::io::LZFImageWriter::compress (const char* input, std::uint32_t uncompressed_size, std::uint32_t width, std::uint32_t height, const std::string &image_type, char *output)` | [`io/src/lzf_image_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/lzf_image_io.cpp#L111) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `bool pcl::io::LZFDepth16ImageWriter::write (const char* data, std::uint32_t width, std::uint32_t height, const std::string &filename)` | [`io/src/lzf_image_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/lzf_image_io.cpp#L154) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool pcl::io::LZFImageWriter::writeParameter (const double &parameter, const std::string &tag, const std::string &filename)` | [`io/src/lzf_image_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/lzf_image_io.cpp#L181) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool pcl::io::LZFDepth16ImageWriter::writeParameters (const pcl::io::CameraParameters &parameters, const std::string &filename)` | [`io/src/lzf_image_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/lzf_image_io.cpp#L201) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool pcl::io::LZFRGB24ImageWriter::writeParameters (const pcl::io::CameraParameters &parameters, const std::string &filename)` | [`io/src/lzf_image_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/lzf_image_io.cpp#L261) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool pcl::io::LZFBayer8ImageWriter::write (const char *data, std::uint32_t width, std::uint32_t height, const std::string &filename)` | [`io/src/lzf_image_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/lzf_image_io.cpp#L322) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `pcl::io::LZFImageReader::LZFImageReader ()` | [`io/src/lzf_image_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/lzf_image_io.cpp#L350) | — | 函数体为空，仅保留接口或初始化列表。 |
| `bool pcl::io::LZFImageReader::loadImageBlob (const std::string &filename, std::vector<char> &data, std::uint32_t &uncompressed_size)` | [`io/src/lzf_image_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/lzf_image_io.cpp#L356) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `bool pcl::io::LZFImageReader::decompress (const std::vector<char> &input, std::vector<char> &output)` | [`io/src/lzf_image_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/lzf_image_io.cpp#L459) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `bool pcl::io::LZFImageReader::readParameters (const std::string &filename)` | [`io/src/lzf_image_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/lzf_image_io.cpp#L482) | — | 本层调用 `open`，没有独立的批量读写。 |
| `bool pcl::io::LZFRGB24ImageReader::readParameters (std::istream& is)` | [`io/src/lzf_image_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/lzf_image_io.cpp#L496) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool pcl::io::LZFDepth16ImageReader::readParameters (std::istream& is)` | [`io/src/lzf_image_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/lzf_image_io.cpp#L517) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## io/src/obj_io.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::MTLReader::MTLReader ()` | [`io/src/obj_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/obj_io.cpp#L49) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `inline void pcl::MTLReader::cie2rgb (const Eigen::Vector3f &xyz, pcl::TexMaterial::RGB& rgb) const` | [`io/src/obj_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/obj_io.cpp#L56) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `int pcl::MTLReader::fillRGBfromXYZ (const std::vector<std::string>& split_line, pcl::TexMaterial::RGB& rgb)` | [`io/src/obj_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/obj_io.cpp#L63) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `int pcl::MTLReader::fillRGBfromRGB (const std::vector<std::string>& split_line, pcl::TexMaterial::RGB& rgb)` | [`io/src/obj_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/obj_io.cpp#L100) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `std::vector<pcl::TexMaterial>::const_iterator pcl::MTLReader::getMaterial (const std::string& material_name) const` | [`io/src/obj_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/obj_io.cpp#L136) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `int pcl::MTLReader::read (const std::string& obj_file_name, const std::string& mtl_file_name)` | [`io/src/obj_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/obj_io.cpp#L146) | — | 本层调用 `empty`，没有独立的批量读写。 |
| `int pcl::MTLReader::read (const std::string& mtl_file_path)` | [`io/src/obj_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/obj_io.cpp#L175) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `int pcl::OBJReader::readHeader (const std::string &file_name, pcl::PCLPointCloud2 &cloud, Eigen::Vector4f &origin, Eigen::Quaternionf &orientation, int &file_version, int &data_type, unsigned int &data_idx, const int offset)` | [`io/src/obj_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/obj_io.cpp#L345) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `int pcl::OBJReader::read (const std::string &file_name, pcl::PCLPointCloud2 &cloud, const int offset)` | [`io/src/obj_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/obj_io.cpp#L510) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `int pcl::OBJReader::read (const std::string &file_name, pcl::PCLPointCloud2 &cloud, Eigen::Vector4f &origin, Eigen::Quaternionf &orientation, int &file_version, const int offset)` | [`io/src/obj_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/obj_io.cpp#L519) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `int pcl::OBJReader::read (const std::string &file_name, pcl::TextureMesh &mesh, const int offset)` | [`io/src/obj_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/obj_io.cpp#L739) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `int pcl::OBJReader::read (const std::string &file_name, pcl::TextureMesh &mesh, Eigen::Vector4f &origin, Eigen::Quaternionf &orientation, int &file_version, const int offset)` | [`io/src/obj_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/obj_io.cpp#L748) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `int pcl::OBJReader::read (const std::string &file_name, pcl::PolygonMesh &mesh, const int offset)` | [`io/src/obj_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/obj_io.cpp#L1024) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `int pcl::OBJReader::read (const std::string &file_name, pcl::PolygonMesh &mesh, Eigen::Vector4f &origin, Eigen::Quaternionf &orientation, int &file_version, const int offset)` | [`io/src/obj_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/obj_io.cpp#L1033) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `int pcl::io::saveOBJFile (const std::string &file_name, const pcl::TextureMesh &tex_mesh, unsigned precision)` | [`io/src/obj_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/obj_io.cpp#L1252) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `int pcl::io::saveOBJFile (const std::string &file_name, const pcl::PolygonMesh &mesh, unsigned precision)` | [`io/src/obj_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/obj_io.cpp#L1436) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |

## io/src/oni_grabber.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::ONIGrabber::ONIGrabber (const std::string& file_name, bool repeat, bool stream)` | [`io/src/oni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/oni_grabber.cpp#L71) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::ONIGrabber::~ONIGrabber() noexcept` | [`io/src/oni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/oni_grabber.cpp#L134) | — | 释放对象资源，未承担逐元素数值变换。 |
| `void pcl::ONIGrabber::start ()` | [`io/src/oni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/oni_grabber.cpp#L161) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::ONIGrabber::stop ()` | [`io/src/oni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/oni_grabber.cpp#L199) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool pcl::ONIGrabber::isRunning() const` | [`io/src/oni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/oni_grabber.cpp#L225) | — | 仅返回 `running_` 的当前值。 |
| `std::string pcl::ONIGrabber::getName () const` | [`io/src/oni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/oni_grabber.cpp#L232) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `float pcl::ONIGrabber::getFramesPerSecond () const` | [`io/src/oni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/oni_grabber.cpp#L239) | — | 本层调用 `isStreaming`，没有独立的批量读写。 |
| `void pcl::ONIGrabber::imageCallback(openni_wrapper::Image::Ptr image, void*)` | [`io/src/oni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/oni_grabber.cpp#L248) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::ONIGrabber::depthCallback(openni_wrapper::DepthImage::Ptr depth_image, void*)` | [`io/src/oni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/oni_grabber.cpp#L263) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::ONIGrabber::irCallback(openni_wrapper::IRImage::Ptr ir_image, void*)` | [`io/src/oni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/oni_grabber.cpp#L285) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::ONIGrabber::imageDepthImageCallback(const openni_wrapper::Image::Ptr &image, const openni_wrapper::DepthImage::Ptr &depth_image)` | [`io/src/oni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/oni_grabber.cpp#L299) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::ONIGrabber::irDepthImageCallback(const openni_wrapper::IRImage::Ptr &ir_image, const openni_wrapper::DepthImage::Ptr &depth_image)` | [`io/src/oni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/oni_grabber.cpp#L320) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## io/src/openni2/openni2_convert.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `const OpenNI2DeviceInfo pcl::io::openni2::openni2_convert (const openni::DeviceInfo* pInfo)` | [`io/src/openni2/openni2_convert.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_convert.cpp#L46) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `const openni::VideoMode pcl::io::openni2::grabberModeToOpenniMode (const OpenNI2VideoMode& input)` | [`io/src/openni2/openni2_convert.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_convert.cpp#L63) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `const OpenNI2VideoMode pcl::io::openni2::openniModeToGrabberMode (const openni::VideoMode& input)` | [`io/src/openni2/openni2_convert.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_convert.cpp#L77) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `const std::vector<OpenNI2VideoMode> pcl::io::openni2::openniModeToGrabberMode (const openni::Array<openni::VideoMode>& input)` | [`io/src/openni2/openni2_convert.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_convert.cpp#L90) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |

## io/src/openni2/openni2_device.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::io::openni2::OpenNI2Device::OpenNI2Device (const std::string& device_URI)` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L51) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::io::openni2::OpenNI2Device::~OpenNI2Device ()` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L109) | — | 释放对象资源，未承担逐元素数值变换。 |
| `const std::string pcl::io::openni2::OpenNI2Device::getUri () const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L118) | — | 本层调用 `string`，没有独立的批量读写。 |
| `const std::string pcl::io::openni2::OpenNI2Device::getVendor () const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L124) | — | 本层调用 `string`，没有独立的批量读写。 |
| `const std::string pcl::io::openni2::OpenNI2Device::getName () const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L130) | — | 本层调用 `string`，没有独立的批量读写。 |
| `std::uint16_t pcl::io::openni2::OpenNI2Device::getUsbVendorId () const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L136) | — | 本层调用 `getUsbVendorId`，没有独立的批量读写。 |
| `std::uint16_t pcl::io::openni2::OpenNI2Device::getUsbProductId () const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L142) | — | 本层调用 `getUsbProductId`，没有独立的批量读写。 |
| `const std::string pcl::io::openni2::OpenNI2Device::getStringID () const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L148) | — | 本层调用 `getName`，没有独立的批量读写。 |
| `bool pcl::io::openni2::OpenNI2Device::isValid () const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L160) | — | 本层调用 `isValid`，没有独立的批量读写。 |
| `float pcl::io::openni2::OpenNI2Device::getIRFocalLength () const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L166) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `float pcl::io::openni2::OpenNI2Device::getColorFocalLength () const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L177) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `float pcl::io::openni2::OpenNI2Device::getDepthFocalLength () const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L188) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `float pcl::io::openni2::OpenNI2Device::getBaseline() const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L199) | — | 仅返回 `baseline_` 的当前值。 |
| `std::uint64_t pcl::io::openni2::OpenNI2Device::getShadowValue() const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L205) | — | 仅返回 `shadow_value_` 的当前值。 |
| `bool pcl::io::openni2::OpenNI2Device::isIRVideoModeSupported (const OpenNI2VideoMode& video_mode) const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L211) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `bool pcl::io::openni2::OpenNI2Device::isColorVideoModeSupported (const OpenNI2VideoMode& video_mode) const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L230) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `bool pcl::io::openni2::OpenNI2Device::isDepthVideoModeSupported (const OpenNI2VideoMode& video_mode) const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L249) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `bool pcl::io::openni2::OpenNI2Device::hasIRSensor () const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L268) | — | 本层调用 `hasSensor`，没有独立的批量读写。 |
| `bool pcl::io::openni2::OpenNI2Device::hasColorSensor () const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L274) | — | 本层调用 `hasSensor`，没有独立的批量读写。 |
| `bool pcl::io::openni2::OpenNI2Device::hasDepthSensor () const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L280) | — | 本层调用 `hasSensor`，没有独立的批量读写。 |
| `void pcl::io::openni2::OpenNI2Device::startIRStream ()` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L286) | — | 本层调用 `getIRVideoStream`，没有独立的批量读写。 |
| `void pcl::io::openni2::OpenNI2Device::startColorStream ()` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L298) | — | 本层调用 `getColorVideoStream`，没有独立的批量读写。 |
| `void pcl::io::openni2::OpenNI2Device::startDepthStream ()` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L309) | — | 本层调用 `getDepthVideoStream`，没有独立的批量读写。 |
| `void pcl::io::openni2::OpenNI2Device::stopAllStreams ()` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L321) | — | 本层调用 `stopIRStream`，没有独立的批量读写。 |
| `void pcl::io::openni2::OpenNI2Device::stopIRStream ()` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L329) | — | 本层调用 `stop`，没有独立的批量读写。 |
| `void pcl::io::openni2::OpenNI2Device::stopColorStream ()` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L338) | — | 本层调用 `stop`，没有独立的批量读写。 |
| `void pcl::io::openni2::OpenNI2Device::stopDepthStream ()` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L347) | — | 本层调用 `stop`，没有独立的批量读写。 |
| `void pcl::io::openni2::OpenNI2Device::shutdown ()` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L357) | — | 本层调用 `destroy`，没有独立的批量读写。 |
| `bool pcl::io::openni2::OpenNI2Device::isIRStreamStarted () const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L371) | — | 仅返回 `ir_video_started_` 的当前值。 |
| `bool pcl::io::openni2::OpenNI2Device::isColorStreamStarted () const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L376) | — | 仅返回 `color_video_started_` 的当前值。 |
| `bool pcl::io::openni2::OpenNI2Device::isDepthStreamStarted () const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L381) | — | 仅返回 `depth_video_started_` 的当前值。 |
| `bool pcl::io::openni2::OpenNI2Device::isImageRegistrationModeSupported () const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L387) | — | 本层调用 `isImageRegistrationModeSupported`，没有独立的批量读写。 |
| `void pcl::io::openni2::OpenNI2Device::setImageRegistrationMode (bool setEnable)` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L393) | — | 本层调用 `isImageRegistrationModeSupported`，没有独立的批量读写。 |
| `bool pcl::io::openni2::OpenNI2Device::isDepthRegistered () const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L414) | — | 本层调用 `getImageRegistrationMode`，没有独立的批量读写。 |
| `void pcl::io::openni2::OpenNI2Device::setSynchronization (bool enabled)` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L420) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `const OpenNI2VideoMode pcl::io::openni2::OpenNI2Device::getIRVideoMode ()` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L428) | — | 本层调用 `getIRVideoStream`，没有独立的批量读写。 |
| `const OpenNI2VideoMode pcl::io::openni2::OpenNI2Device::getColorVideoMode ()` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L437) | — | 本层调用 `getColorVideoStream`，没有独立的批量读写。 |
| `const OpenNI2VideoMode pcl::io::openni2::OpenNI2Device::getDepthVideoMode ()` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L446) | — | 本层调用 `getDepthVideoStream`，没有独立的批量读写。 |
| `void pcl::io::openni2::OpenNI2Device::setIRVideoMode (const OpenNI2VideoMode& video_mode)` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L455) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::io::openni2::OpenNI2Device::setColorVideoMode (const OpenNI2VideoMode& video_mode)` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L467) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::io::openni2::OpenNI2Device::setDepthVideoMode (const OpenNI2VideoMode& video_mode)` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L479) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `OpenNI2VideoMode pcl::io::openni2::OpenNI2Device::getDefaultIRMode () const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L491) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `OpenNI2VideoMode pcl::io::openni2::OpenNI2Device::getDefaultColorMode () const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L506) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `OpenNI2VideoMode pcl::io::openni2::OpenNI2Device::getDefaultDepthMode () const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L521) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `const std::vector<OpenNI2VideoMode>& pcl::io::openni2::OpenNI2Device::getSupportedIRVideoModes () const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L536) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `const std::vector<OpenNI2VideoMode>& pcl::io::openni2::OpenNI2Device::getSupportedColorVideoModes () const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L550) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `const std::vector<OpenNI2VideoMode>& pcl::io::openni2::OpenNI2Device::getSupportedDepthVideoModes () const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L564) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `bool pcl::io::openni2::OpenNI2Device::findCompatibleIRMode (const OpenNI2VideoMode& requested_mode, OpenNI2VideoMode& actual_mode) const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L578) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool pcl::io::openni2::OpenNI2Device::findCompatibleColorMode (const OpenNI2VideoMode& requested_mode, OpenNI2VideoMode& actual_mode) const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L592) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool pcl::io::openni2::OpenNI2Device::findCompatibleDepthMode (const OpenNI2VideoMode& requested_mode, OpenNI2VideoMode& actual_mode) const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L606) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool pcl::io::openni2::OpenNI2Device::findCompatibleVideoMode (const std::vector<OpenNI2VideoMode>& supportedModes, const OpenNI2VideoMode& requested_mode, OpenNI2VideoMode& actual_mode) const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L621) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `bool pcl::io::openni2::OpenNI2Device::resizingSupported (std::size_t input_width, std::size_t input_height, std::size_t output_width, std::size_t output_height) const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L645) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::io::openni2::OpenNI2Device::setAutoExposure (bool enable)` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L651) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::io::openni2::OpenNI2Device::setAutoWhiteBalance (bool enable)` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L667) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `bool pcl::io::openni2::OpenNI2Device::getAutoExposure () const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L682) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `bool pcl::io::openni2::OpenNI2Device::getAutoWhiteBalance () const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L697) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `int pcl::io::openni2::OpenNI2Device::getDepthFrameCount ()` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L712) | — | 本层调用 `isFile`，没有独立的批量读写。 |
| `int OpenNI2Device::getColorFrameCount ()` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L721) | — | 本层调用 `isFile`，没有独立的批量读写。 |
| `int OpenNI2Device::getIRFrameCount ()` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L730) | — | 本层调用 `isFile`，没有独立的批量读写。 |
| `bool OpenNI2Device::setPlaybackSpeed (double speed)` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L739) | — | 本层调用 `getPlaybackControl`，没有独立的批量读写。 |
| `std::shared_ptr<openni::VideoStream> pcl::io::openni2::OpenNI2Device::getIRVideoStream () const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L744) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `std::shared_ptr<openni::VideoStream> pcl::io::openni2::OpenNI2Device::getColorVideoStream () const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L761) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `std::shared_ptr<openni::VideoStream> pcl::io::openni2::OpenNI2Device::getDepthVideoStream () const` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L778) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `std::ostream& pcl::io::openni2::operator<< (std::ostream& stream, const OpenNI2Device& device)` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L795) | — | 按流或文件接口处理单次输入输出，顺序由格式约定决定。 |
| `void pcl::io::openni2::OpenNI2Device::setColorCallback (StreamCallbackFunction color_callback)` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L847) | — | 本层调用 `setCallback`，没有独立的批量读写。 |
| `void pcl::io::openni2::OpenNI2Device::setDepthCallback (StreamCallbackFunction depth_callback)` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L853) | — | 本层调用 `setCallback`，没有独立的批量读写。 |
| `void pcl::io::openni2::OpenNI2Device::setIRCallback (StreamCallbackFunction ir_callback)` | [`io/src/openni2/openni2_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device.cpp#L859) | — | 本层调用 `setCallback`，没有独立的批量读写。 |

## io/src/openni2/openni2_device_info.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `std::ostream& pcl::io::openni2::operator << (std::ostream& stream, const OpenNI2DeviceInfo& device_info)` | [`io/src/openni2/openni2_device_info.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device_info.cpp#L42) | — | 按流或文件接口处理单次输入输出，顺序由格式约定决定。 |

## io/src/openni2/openni2_device_manager.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `bool pcl::io::openni2::OpenNI2DeviceInfoComparator::operator ()(const OpenNI2DeviceInfo& di1, const OpenNI2DeviceInfo& di2) const` | [`io/src/openni2/openni2_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device_manager.cpp#L54) | — | 本层调用 `compare`，没有独立的批量读写。 |
| `pcl::io::openni2::OpenNI2DeviceListener::OpenNI2DeviceListener ()` | [`io/src/openni2/openni2_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device_manager.cpp#L69) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `pcl::io::openni2::OpenNI2DeviceListener::~OpenNI2DeviceListener () override` | [`io/src/openni2/openni2_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device_manager.cpp#L85) | — | 释放对象资源，未承担逐元素数值变换。 |
| `void pcl::io::openni2::OpenNI2DeviceListener::onDeviceStateChanged (const openni::DeviceInfo* pInfo, openni::DeviceState state) override` | [`io/src/openni2/openni2_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device_manager.cpp#L92) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::io::openni2::OpenNI2DeviceListener::onDeviceConnected (const openni::DeviceInfo* pInfo) override` | [`io/src/openni2/openni2_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device_manager.cpp#L109) | — | 本层调用 `l`，没有独立的批量读写。 |
| `void pcl::io::openni2::OpenNI2DeviceListener::onDeviceDisconnected (const openni::DeviceInfo* pInfo) override` | [`io/src/openni2/openni2_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device_manager.cpp#L121) | — | 本层调用 `l`，没有独立的批量读写。 |
| `std::shared_ptr<std::vector<std::string>> pcl::io::openni2::OpenNI2DeviceListener::getConnectedDeviceURIs ()` | [`io/src/openni2/openni2_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device_manager.cpp#L130) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `std::shared_ptr<std::vector<OpenNI2DeviceInfo>> pcl::io::openni2::OpenNI2DeviceListener::getConnectedDeviceInfos ()` | [`io/src/openni2/openni2_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device_manager.cpp#L146) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `std::size_t pcl::io::openni2::OpenNI2DeviceListener::getNumOfConnectedDevices ()` | [`io/src/openni2/openni2_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device_manager.cpp#L161) | — | 本层调用 `l`，没有独立的批量读写。 |
| `pcl::io::openni2::OpenNI2DeviceManager::OpenNI2DeviceManager ()` | [`io/src/openni2/openni2_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device_manager.cpp#L183) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::io::openni2::OpenNI2DeviceManager::~OpenNI2DeviceManager () = default` | [`io/src/openni2/openni2_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device_manager.cpp#L192) | — | 显式默认定义，未提供自有计算体。 |
| `std::shared_ptr<std::vector<OpenNI2DeviceInfo>> pcl::io::openni2::OpenNI2DeviceManager::getConnectedDeviceInfos () const` | [`io/src/openni2/openni2_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device_manager.cpp#L194) | — | 本层调用 `getConnectedDeviceInfos`，没有独立的批量读写。 |
| `std::shared_ptr<std::vector<std::string>> pcl::io::openni2::OpenNI2DeviceManager::getConnectedDeviceURIs () const` | [`io/src/openni2/openni2_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device_manager.cpp#L200) | — | 本层调用 `getConnectedDeviceURIs`，没有独立的批量读写。 |
| `std::size_t pcl::io::openni2::OpenNI2DeviceManager::getNumOfConnectedDevices () const` | [`io/src/openni2/openni2_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device_manager.cpp#L206) | — | 本层调用 `getNumOfConnectedDevices`，没有独立的批量读写。 |
| `OpenNI2Device::Ptr pcl::io::openni2::OpenNI2DeviceManager::getAnyDevice ()` | [`io/src/openni2/openni2_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device_manager.cpp#L212) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `OpenNI2Device::Ptr pcl::io::openni2::OpenNI2DeviceManager::getDevice (const std::string& device_URI)` | [`io/src/openni2/openni2_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device_manager.cpp#L218) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `OpenNI2Device::Ptr pcl::io::openni2::OpenNI2DeviceManager::getDeviceByIndex (int index) const` | [`io/src/openni2/openni2_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device_manager.cpp#L224) | — | 本层调用 `getConnectedDeviceURIs`，没有独立的批量读写。 |
| `OpenNI2Device::Ptr pcl::io::openni2::OpenNI2DeviceManager::getFileDevice (const std::string& path)` | [`io/src/openni2/openni2_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device_manager.cpp#L231) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `std::ostream& operator<< (std::ostream& stream, const OpenNI2DeviceManager& device_manager)` | [`io/src/openni2/openni2_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_device_manager.cpp#L237) | — | 按流或文件接口处理单次输入输出，顺序由格式约定决定。 |

## io/src/openni2/openni2_timer_filter.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::io::openni2::OpenNI2TimerFilter::OpenNI2TimerFilter (std::size_t filter_len)` | [`io/src/openni2/openni2_timer_filter.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_timer_filter.cpp#L43) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::io::openni2::OpenNI2TimerFilter::~OpenNI2TimerFilter () = default` | [`io/src/openni2/openni2_timer_filter.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_timer_filter.cpp#L47) | — | 显式默认定义，未提供自有计算体。 |
| `void pcl::io::openni2::OpenNI2TimerFilter::addSample (double sample)` | [`io/src/openni2/openni2_timer_filter.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_timer_filter.cpp#L49) | — | 本层调用 `push_back`，没有独立的批量读写。 |
| `double pcl::io::openni2::OpenNI2TimerFilter::getMedian ()` | [`io/src/openni2/openni2_timer_filter.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_timer_filter.cpp#L56) | — | 本层调用 `empty`，没有独立的批量读写。 |
| `double pcl::io::openni2::OpenNI2TimerFilter::getMovingAvg ()` | [`io/src/openni2/openni2_timer_filter.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_timer_filter.cpp#L69) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `void pcl::io::openni2::OpenNI2TimerFilter::clear ()` | [`io/src/openni2/openni2_timer_filter.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_timer_filter.cpp#L90) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |

## io/src/openni2/openni2_video_mode.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `std::ostream& pcl::io::openni2::operator<< (std::ostream& stream, const OpenNI2VideoMode& video_mode)` | [`io/src/openni2/openni2_video_mode.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_video_mode.cpp#L41) | — | 按流或文件接口处理单次输入输出，顺序由格式约定决定。 |
| `bool pcl::io::openni2::operator==(const OpenNI2VideoMode& video_mode_a, const OpenNI2VideoMode& video_mode_b)` | [`io/src/openni2/openni2_video_mode.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_video_mode.cpp#L85) | — | 一次处理一组操作数，批次及访问次序由外层决定。 |
| `bool pcl::io::openni2::operator!=(const OpenNI2VideoMode& video_mode_a, const OpenNI2VideoMode& video_mode_b)` | [`io/src/openni2/openni2_video_mode.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2/openni2_video_mode.cpp#L94) | — | 一次处理一组操作数，批次及访问次序由外层决定。 |

## io/src/openni2_grabber.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::io::OpenNI2Grabber::OpenNI2Grabber (const std::string& device_id, const Mode& depth_mode, const Mode& image_mode)` | [`io/src/openni2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L75) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::io::OpenNI2Grabber::~OpenNI2Grabber () noexcept` | [`io/src/openni2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L124) | — | 释放对象资源，未承担逐元素数值变换。 |
| `void pcl::io::OpenNI2Grabber::checkImageAndDepthSynchronizationRequired ()` | [`io/src/openni2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L150) | — | 仅更新 `sync_required_`，无逐项遍历。 |
| `void pcl::io::OpenNI2Grabber::checkImageStreamRequired ()` | [`io/src/openni2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L160) | — | 仅更新 `image_required_`，无逐项遍历。 |
| `void pcl::io::OpenNI2Grabber::checkDepthStreamRequired ()` | [`io/src/openni2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L171) | — | 仅更新 `depth_required_`，无逐项遍历。 |
| `void pcl::io::OpenNI2Grabber::checkIRStreamRequired ()` | [`io/src/openni2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L185) | — | 仅更新 `ir_required_`，无逐项遍历。 |
| `void pcl::io::OpenNI2Grabber::start ()` | [`io/src/openni2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L194) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::io::OpenNI2Grabber::stop ()` | [`io/src/openni2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L234) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool pcl::io::OpenNI2Grabber::isRunning () const` | [`io/src/openni2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L257) | — | 仅返回 `running_` 的当前值。 |
| `void pcl::io::OpenNI2Grabber::signalsChanged ()` | [`io/src/openni2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L264) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `std::string pcl::io::OpenNI2Grabber::getName () const` | [`io/src/openni2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L280) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::io::OpenNI2Grabber::setupDevice (const std::string& device_id, const Mode& depth_mode, const Mode& image_mode)` | [`io/src/openni2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L287) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::io::OpenNI2Grabber::startSynchronization ()` | [`io/src/openni2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L375) | — | 按流或文件接口处理单次输入输出，顺序由格式约定决定。 |
| `void pcl::io::OpenNI2Grabber::stopSynchronization ()` | [`io/src/openni2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L391) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::io::OpenNI2Grabber::imageCallback (Image::Ptr image, void*)` | [`io/src/openni2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L406) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::io::OpenNI2Grabber::depthCallback (DepthImage::Ptr depth_image, void*)` | [`io/src/openni2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L420) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::io::OpenNI2Grabber::irCallback (IRImage::Ptr ir_image, void*)` | [`io/src/openni2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L440) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::io::OpenNI2Grabber::imageDepthImageCallback (const Image::Ptr &image, const DepthImage::Ptr &depth_image)` | [`io/src/openni2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L452) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::io::OpenNI2Grabber::irDepthImageCallback (const IRImage::Ptr &ir_image, const DepthImage::Ptr &depth_image)` | [`io/src/openni2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L474) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::io::OpenNI2Grabber::updateModeMaps ()` | [`io/src/openni2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L785) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool pcl::io::OpenNI2Grabber::mapMode2XnMode (int mode, OpenNI2VideoMode &xnmode) const` | [`io/src/openni2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L807) | — | 本层调用 `find`，没有独立的批量读写。 |
| `std::vector<std::pair<int, pcl::io::openni2::OpenNI2VideoMode> > pcl::io::OpenNI2Grabber::getAvailableDepthModes () const` | [`io/src/openni2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L820) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `std::vector<std::pair<int, pcl::io::openni2::OpenNI2VideoMode> > pcl::io::OpenNI2Grabber::getAvailableImageModes () const` | [`io/src/openni2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L835) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `float pcl::io::OpenNI2Grabber::getFramesPerSecond () const` | [`io/src/openni2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L850) | — | 本层调用 `getColorVideoMode`，没有独立的批量读写。 |
| `void pcl::io::OpenNI2Grabber::processColorFrame (openni::VideoStream& stream)` | [`io/src/openni2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L859) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::io::OpenNI2Grabber::processDepthFrame (openni::VideoStream& stream)` | [`io/src/openni2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L880) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::io::OpenNI2Grabber::processIRFrame (openni::VideoStream& stream)` | [`io/src/openni2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L898) | — | 本层调用 `readFrame`，没有独立的批量读写。 |

## io/src/openni_camera/openni_device.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `openni_wrapper::OpenNIDevice::OpenNIDevice ( xn::Context& context, const xn::NodeInfo& device_node, const xn::NodeInfo&, const xn::NodeInfo&, const xn::NodeInfo& const xn::NodeInfo& image_node, const xn::NodeInfo& depth_node, const xn::NodeInfo& ir_node )` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L55) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `openni_wrapper::OpenNIDevice::OpenNIDevice (xn::Context& context, const xn::NodeInfo& device_node, const xn::NodeInfo&, const xn::NodeInfo& const xn::NodeInfo& depth_node, const xn::NodeInfo& ir_node )` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L164) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `openni_wrapper::OpenNIDevice::OpenNIDevice (xn::Context& context)` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L253) | — | 函数体为空，仅保留接口或初始化列表。 |
| `openni_wrapper::OpenNIDevice::~OpenNIDevice () noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L273) | — | 释放对象资源，未承担逐元素数值变换。 |
| `void openni_wrapper::OpenNIDevice::Init ()` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L323) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void openni_wrapper::OpenNIDevice::InitShiftToDepthConversion ()` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L377) | — | 按 `nIndex < shift_conversion_parameters_.device_max_shift_` 调用 `THROW_OPENNI_EXCEPTION`，暂未识别出可省去的独立数值操作或数据重排。 |
| `void openni_wrapper::OpenNIDevice::ReadDeviceParametersFromSensorNode ()` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L419) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void openni_wrapper::OpenNIDevice::startImageStream ()` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L499) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void openni_wrapper::OpenNIDevice::stopImageStream ()` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L517) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void openni_wrapper::OpenNIDevice::startDepthStream ()` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L535) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void openni_wrapper::OpenNIDevice::stopDepthStream ()` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L554) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void openni_wrapper::OpenNIDevice::startIRStream ()` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L573) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void openni_wrapper::OpenNIDevice::stopIRStream ()` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L594) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool openni_wrapper::OpenNIDevice::isImageStreamRunning () const noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L613) | — | 本层调用 `image_lock`，没有独立的批量读写。 |
| `bool openni_wrapper::OpenNIDevice::isDepthStreamRunning () const noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L621) | — | 本层调用 `depth_lock`，没有独立的批量读写。 |
| `bool openni_wrapper::OpenNIDevice::isIRStreamRunning () const noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L629) | — | 本层调用 `ir_lock`，没有独立的批量读写。 |
| `bool openni_wrapper::OpenNIDevice::hasImageStream () const noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L637) | — | 本层调用 `lock`，没有独立的批量读写。 |
| `bool openni_wrapper::OpenNIDevice::hasDepthStream () const noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L646) | — | 本层调用 `lock`，没有独立的批量读写。 |
| `bool openni_wrapper::OpenNIDevice::hasIRStream () const noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L655) | — | 本层调用 `ir_lock`，没有独立的批量读写。 |
| `void openni_wrapper::OpenNIDevice::setDepthRegistration (bool on_off)` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L663) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `bool openni_wrapper::OpenNIDevice::isDepthRegistered () const noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L694) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `bool openni_wrapper::OpenNIDevice::isDepthRegistrationSupported () const noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L710) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `bool openni_wrapper::OpenNIDevice::isSynchronizationSupported () const noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L720) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void openni_wrapper::OpenNIDevice::setSynchronization (bool on_off)` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L729) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `bool openni_wrapper::OpenNIDevice::isSynchronized () const noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L756) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `bool openni_wrapper::OpenNIDevice::isDepthCroppingSupported () const noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L771) | — | 本层调用 `depth_lock`，没有独立的批量读写。 |
| `bool openni_wrapper::OpenNIDevice::isDepthCropped () const` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L779) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void openni_wrapper::OpenNIDevice::setDepthCropping (unsigned x, unsigned y, unsigned width, unsigned height)` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L797) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void openni_wrapper::OpenNIDevice::ImageDataThreadFunction ()` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L819) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `void openni_wrapper::OpenNIDevice::DepthDataThreadFunction ()` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L848) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `void openni_wrapper::OpenNIDevice::IRDataThreadFunction ()` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L878) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `void __stdcall openni_wrapper::OpenNIDevice::NewDepthDataAvailable (xn::ProductionNode&, void* cookie) noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L908) | — | 本层调用 `notify_all`，没有独立的批量读写。 |
| `void __stdcall openni_wrapper::OpenNIDevice::NewImageDataAvailable (xn::ProductionNode&, void* cookie) noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L916) | — | 本层调用 `notify_all`，没有独立的批量读写。 |
| `void __stdcall openni_wrapper::OpenNIDevice::NewIRDataAvailable (xn::ProductionNode&, void* cookie) noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L924) | — | 本层调用 `notify_all`，没有独立的批量读写。 |
| `openni_wrapper::OpenNIDevice::CallbackHandle openni_wrapper::OpenNIDevice::registerImageCallback (const ImageCallbackFunction& callback, void* custom_data) noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L932) | — | 本层调用 `callback`，没有独立的批量读写。 |
| `bool openni_wrapper::OpenNIDevice::unregisterImageCallback (const OpenNIDevice::CallbackHandle& callbackHandle) noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L940) | — | 本层调用 `erase`，没有独立的批量读写。 |
| `openni_wrapper::OpenNIDevice::CallbackHandle openni_wrapper::OpenNIDevice::registerDepthCallback (const DepthImageCallbackFunction& callback, void* custom_data) noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L947) | — | 本层调用 `callback`，没有独立的批量读写。 |
| `bool openni_wrapper::OpenNIDevice::unregisterDepthCallback (const OpenNIDevice::CallbackHandle& callbackHandle) noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L955) | — | 本层调用 `erase`，没有独立的批量读写。 |
| `openni_wrapper::OpenNIDevice::CallbackHandle openni_wrapper::OpenNIDevice::registerIRCallback (const IRImageCallbackFunction& callback, void* custom_data) noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L962) | — | 本层调用 `callback`，没有独立的批量读写。 |
| `bool openni_wrapper::OpenNIDevice::unregisterIRCallback (const OpenNIDevice::CallbackHandle& callbackHandle) noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L970) | — | 本层调用 `erase`，没有独立的批量读写。 |
| `const char* openni_wrapper::OpenNIDevice::getSerialNumber () const noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L977) | — | 本层调用 `GetInstanceName`，没有独立的批量读写。 |
| `const char* openni_wrapper::OpenNIDevice::getConnectionString () const noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L984) | — | 本层调用 `GetCreationInfo`，没有独立的批量读写。 |
| `unsigned short openni_wrapper::OpenNIDevice::getVendorID () const noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L991) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `unsigned short openni_wrapper::OpenNIDevice::getProductID () const noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L1010) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `unsigned char openni_wrapper::OpenNIDevice::getBus () const noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L1027) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `unsigned char openni_wrapper::OpenNIDevice::getAddress () const noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L1041) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `const char* openni_wrapper::OpenNIDevice::getVendorName () const noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L1055) | — | 本层调用 `GetDescription`，没有独立的批量读写。 |
| `const char* openni_wrapper::OpenNIDevice::getProductName () const noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L1063) | — | 本层调用 `GetDescription`，没有独立的批量读写。 |
| `bool openni_wrapper::OpenNIDevice::findCompatibleImageMode (const XnMapOutputMode& output_mode, XnMapOutputMode& mode) const noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L1071) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `bool openni_wrapper::OpenNIDevice::findCompatibleDepthMode (const XnMapOutputMode& output_mode, XnMapOutputMode& mode) const noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L1100) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `bool openni_wrapper::OpenNIDevice::isImageModeSupported (const XnMapOutputMode& output_mode) const noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L1129) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `bool openni_wrapper::OpenNIDevice::isDepthModeSupported (const XnMapOutputMode& output_mode) const noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L1141) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `const XnMapOutputMode& openni_wrapper::OpenNIDevice::getDefaultImageMode () const noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L1153) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `const XnMapOutputMode& openni_wrapper::OpenNIDevice::getDefaultDepthMode () const noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L1160) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `const XnMapOutputMode& openni_wrapper::OpenNIDevice::getDefaultIRMode () const noexcept` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L1167) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void openni_wrapper::OpenNIDevice::setImageOutputMode (const XnMapOutputMode& output_mode)` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L1175) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void openni_wrapper::OpenNIDevice::setDepthOutputMode (const XnMapOutputMode& output_mode)` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L1190) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void openni_wrapper::OpenNIDevice::setDepthOutputFormat (const DepthMode& depth_mode)` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L1205) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `XnUInt64 openni_wrapper::OpenNIDevice::getDepthOutputFormat () const` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L1220) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void openni_wrapper::OpenNIDevice::setIROutputMode (const XnMapOutputMode& output_mode)` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L1235) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `XnMapOutputMode openni_wrapper::OpenNIDevice::getImageOutputMode () const` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L1252) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `XnMapOutputMode openni_wrapper::OpenNIDevice::getDepthOutputMode () const` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L1267) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `XnMapOutputMode openni_wrapper::OpenNIDevice::getIROutputMode () const` | [`io/src/openni_camera/openni_device.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device.cpp#L1282) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |

## io/src/openni_camera/openni_device_kinect.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `bool openni_wrapper::openni_wrapper::DeviceKinect::isSynchronizationSupported () const noexcept` | [`io/src/openni_camera/openni_device_kinect.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_kinect.cpp#L55) | — | 仅返回 `false` 的当前值。 |
| `openni_wrapper::openni_wrapper::DeviceKinect::DeviceKinect (xn::Context& context, const xn::NodeInfo& device_node, const xn::NodeInfo& image_node, const xn::NodeInfo& depth_node, const xn::NodeInfo& ir_node)` | [`io/src/openni_camera/openni_device_kinect.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_kinect.cpp#L62) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `openni_wrapper::openni_wrapper::DeviceKinect::~DeviceKinect () noexcept` | [`io/src/openni_camera/openni_device_kinect.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_kinect.cpp#L94) | — | 释放对象资源，未承担逐元素数值变换。 |
| `bool openni_wrapper::openni_wrapper::DeviceKinect::isImageResizeSupported (unsigned input_width, unsigned input_height, unsigned output_width, unsigned output_height) const noexcept` | [`io/src/openni_camera/openni_device_kinect.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_kinect.cpp#L106) | — | 本层调用 `resizingSupported`，没有独立的批量读写。 |
| `void openni_wrapper::openni_wrapper::DeviceKinect::enumAvailableModes () noexcept` | [`io/src/openni_camera/openni_device_kinect.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_kinect.cpp#L113) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `openni_wrapper::Image::Ptr openni_wrapper::openni_wrapper::DeviceKinect::getCurrentImage (pcl::shared_ptr<xn::ImageMetaData> image_data) const noexcept` | [`io/src/openni_camera/openni_device_kinect.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_kinect.cpp#L133) | — | 本层调用 `Ptr`，没有独立的批量读写。 |

## io/src/openni_camera/openni_device_oni.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `openni_wrapper::DeviceONI::DeviceONI ( xn::Context& context, const std::string& file_name, bool repeat, bool streaming)` | [`io/src/openni_camera/openni_device_oni.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_oni.cpp#L50) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `openni_wrapper::DeviceONI::~DeviceONI() noexcept` | [`io/src/openni_camera/openni_device_oni.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_oni.cpp#L102) | — | 释放对象资源，未承担逐元素数值变换。 |
| `void openni_wrapper::DeviceONI::startImageStream ()` | [`io/src/openni_camera/openni_device_oni.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_oni.cpp#L112) | — | 本层调用 `hasImageStream`，没有独立的批量读写。 |
| `void openni_wrapper::DeviceONI::stopImageStream ()` | [`io/src/openni_camera/openni_device_oni.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_oni.cpp#L120) | — | 本层调用 `hasImageStream`，没有独立的批量读写。 |
| `void openni_wrapper::DeviceONI::startDepthStream ()` | [`io/src/openni_camera/openni_device_oni.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_oni.cpp#L128) | — | 本层调用 `hasDepthStream`，没有独立的批量读写。 |
| `void openni_wrapper::DeviceONI::stopDepthStream ()` | [`io/src/openni_camera/openni_device_oni.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_oni.cpp#L136) | — | 本层调用 `hasDepthStream`，没有独立的批量读写。 |
| `void openni_wrapper::DeviceONI::startIRStream ()` | [`io/src/openni_camera/openni_device_oni.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_oni.cpp#L144) | — | 本层调用 `hasIRStream`，没有独立的批量读写。 |
| `void openni_wrapper::DeviceONI::stopIRStream ()` | [`io/src/openni_camera/openni_device_oni.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_oni.cpp#L152) | — | 本层调用 `hasIRStream`，没有独立的批量读写。 |
| `bool openni_wrapper::DeviceONI::isImageStreamRunning () const noexcept` | [`io/src/openni_camera/openni_device_oni.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_oni.cpp#L160) | — | 仅返回 `image_stream_running_` 的当前值。 |
| `bool openni_wrapper::DeviceONI::isDepthStreamRunning () const noexcept` | [`io/src/openni_camera/openni_device_oni.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_oni.cpp#L167) | — | 仅返回 `depth_stream_running_` 的当前值。 |
| `bool openni_wrapper::DeviceONI::isIRStreamRunning () const noexcept` | [`io/src/openni_camera/openni_device_oni.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_oni.cpp#L174) | — | 仅返回 `ir_stream_running_` 的当前值。 |
| `bool openni_wrapper::DeviceONI::trigger (int relative_offset)` | [`io/src/openni_camera/openni_device_oni.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_oni.cpp#L181) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool openni_wrapper::DeviceONI::isStreaming () const noexcept` | [`io/src/openni_camera/openni_device_oni.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_oni.cpp#L204) | — | 仅返回 `streaming_` 的当前值。 |
| `void openni_wrapper::DeviceONI::PlayerThreadFunction ()` | [`io/src/openni_camera/openni_device_oni.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_oni.cpp#L211) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `void __stdcall openni_wrapper::DeviceONI::NewONIDepthDataAvailable (xn::ProductionNode&, void* cookie) noexcept` | [`io/src/openni_camera/openni_device_oni.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_oni.cpp#L220) | — | 本层调用 `notify_all`，没有独立的批量读写。 |
| `void __stdcall openni_wrapper::DeviceONI::NewONIImageDataAvailable (xn::ProductionNode&, void* cookie) noexcept` | [`io/src/openni_camera/openni_device_oni.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_oni.cpp#L229) | — | 本层调用 `notify_all`，没有独立的批量读写。 |
| `void __stdcall openni_wrapper::DeviceONI::NewONIIRDataAvailable (xn::ProductionNode&, void* cookie) noexcept` | [`io/src/openni_camera/openni_device_oni.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_oni.cpp#L238) | — | 本层调用 `notify_all`，没有独立的批量读写。 |
| `openni_wrapper::Image::Ptr openni_wrapper::DeviceONI::getCurrentImage(pcl::shared_ptr<xn::ImageMetaData> image_meta_data) const noexcept` | [`io/src/openni_camera/openni_device_oni.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_oni.cpp#L247) | — | 本层调用 `Ptr`，没有独立的批量读写。 |
| `bool openni_wrapper::DeviceONI::isImageResizeSupported(unsigned input_width, unsigned input_height, unsigned output_width, unsigned output_height) const noexcept` | [`io/src/openni_camera/openni_device_oni.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_oni.cpp#L254) | — | 本层调用 `resizingSupported`，没有独立的批量读写。 |

## io/src/openni_camera/openni_device_primesense.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `openni_wrapper::DevicePrimesense::DevicePrimesense ( xn::Context& context, const xn::NodeInfo& device_node, const xn::NodeInfo& image_node, const xn::NodeInfo& depth_node, const xn::NodeInfo& ir_node)` | [`io/src/openni_camera/openni_device_primesense.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_primesense.cpp#L54) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `openni_wrapper::DevicePrimesense::~DevicePrimesense () noexcept` | [`io/src/openni_camera/openni_device_primesense.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_primesense.cpp#L85) | — | 释放对象资源，未承担逐元素数值变换。 |
| `bool openni_wrapper::DevicePrimesense::isImageResizeSupported ( unsigned input_width, unsigned input_height, unsigned output_width, unsigned output_height) const noexcept` | [`io/src/openni_camera/openni_device_primesense.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_primesense.cpp#L100) | — | 本层调用 `resizingSupported`，没有独立的批量读写。 |
| `void openni_wrapper::DevicePrimesense::enumAvailableModes () noexcept` | [`io/src/openni_camera/openni_device_primesense.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_primesense.cpp#L111) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `openni_wrapper::Image::Ptr openni_wrapper::DevicePrimesense::getCurrentImage (pcl::shared_ptr<xn::ImageMetaData> image_data) const noexcept` | [`io/src/openni_camera/openni_device_primesense.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_primesense.cpp#L172) | — | 本层调用 `Ptr`，没有独立的批量读写。 |
| `void openni_wrapper::DevicePrimesense::startImageStream ()` | [`io/src/openni_camera/openni_device_primesense.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_primesense.cpp#L179) | — | 本层调用 `isDepthStreamRunning`，没有独立的批量读写。 |
| `void openni_wrapper::DevicePrimesense::startDepthStream ()` | [`io/src/openni_camera/openni_device_primesense.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_primesense.cpp#L221) | — | 本层调用 `isDepthRegistered`，没有独立的批量读写。 |

## io/src/openni_camera/openni_device_xtion.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `openni_wrapper::DeviceXtionPro::DeviceXtionPro (xn::Context& context, const xn::NodeInfo& device_node, const xn::NodeInfo& depth_node, const xn::NodeInfo& ir_node)` | [`io/src/openni_camera/openni_device_xtion.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_xtion.cpp#L52) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `openni_wrapper::DeviceXtionPro::~DeviceXtionPro () noexcept` | [`io/src/openni_camera/openni_device_xtion.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_xtion.cpp#L67) | — | 释放对象资源，未承担逐元素数值变换。 |
| `bool openni_wrapper::DeviceXtionPro::isImageResizeSupported (unsigned, unsigned, unsigned, unsigned) const noexcept` | [`io/src/openni_camera/openni_device_xtion.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_xtion.cpp#L75) | — | 仅返回 `false` 的当前值。 |
| `void openni_wrapper::DeviceXtionPro::enumAvailableModes () noexcept` | [`io/src/openni_camera/openni_device_xtion.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_xtion.cpp#L82) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `openni_wrapper::Image::Ptr openni_wrapper::DeviceXtionPro::getCurrentImage (pcl::shared_ptr<xn::ImageMetaData>) const noexcept` | [`io/src/openni_camera/openni_device_xtion.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_xtion.cpp#L117) | — | 本层调用 `Ptr`，没有独立的批量读写。 |
| `void openni_wrapper::DeviceXtionPro::startDepthStream ()` | [`io/src/openni_camera/openni_device_xtion.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_device_xtion.cpp#L124) | — | 本层调用 `isDepthRegistered`，没有独立的批量读写。 |

## io/src/openni_camera/openni_driver.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `openni_wrapper::OpenNIDriver::OpenNIDriver ()` | [`io/src/openni_camera/openni_driver.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_driver.cpp#L66) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `unsigned openni_wrapper::OpenNIDriver::updateDeviceList ()` | [`io/src/openni_camera/openni_driver.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_driver.cpp#L77) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `void openni_wrapper::OpenNIDriver::stopAll ()` | [`io/src/openni_camera/openni_driver.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_driver.cpp#L214) | — | 本层调用 `StopGeneratingAll`，没有独立的批量读写。 |
| `openni_wrapper::OpenNIDriver::~OpenNIDriver () noexcept` | [`io/src/openni_camera/openni_driver.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_driver.cpp#L222) | — | 释放对象资源，未承担逐元素数值变换。 |
| `openni_wrapper::OpenNIDevice::Ptr openni_wrapper::OpenNIDriver::createVirtualDevice (const std::string& path, bool repeat, bool stream) const` | [`io/src/openni_camera/openni_driver.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_driver.cpp#L241) | — | 本层调用 `Ptr`，没有独立的批量读写。 |
| `openni_wrapper::OpenNIDevice::Ptr openni_wrapper::OpenNIDriver::getDeviceByIndex (unsigned index) const` | [`io/src/openni_camera/openni_driver.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_driver.cpp#L248) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `openni_wrapper::OpenNIDevice::Ptr openni_wrapper::OpenNIDriver::getDeviceBySerialNumber (const std::string& serial_number) const` | [`io/src/openni_camera/openni_driver.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_driver.cpp#L294) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `openni_wrapper::OpenNIDevice::Ptr openni_wrapper::OpenNIDriver::getDeviceByAddress (unsigned char bus, unsigned char address) const` | [`io/src/openni_camera/openni_driver.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_driver.cpp#L312) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void openni_wrapper::OpenNIDriver::getDeviceInfos () noexcept` | [`io/src/openni_camera/openni_driver.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_driver.cpp#L332) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `const char* openni_wrapper::OpenNIDriver::getSerialNumber (unsigned index) const noexcept` | [`io/src/openni_camera/openni_driver.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_driver.cpp#L408) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void openni_wrapper::OpenNIDriver::getDeviceType (const std::string& connectionString, unsigned short& vendorId, unsigned short& productId)` | [`io/src/openni_camera/openni_driver.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_driver.cpp#L427) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `const char* openni_wrapper::OpenNIDriver::getConnectionString (unsigned index) const noexcept` | [`io/src/openni_camera/openni_driver.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_driver.cpp#L459) | — | 本层调用 `GetCreationInfo`，没有独立的批量读写。 |
| `const char* openni_wrapper::OpenNIDriver::getVendorName (unsigned index) const noexcept` | [`io/src/openni_camera/openni_driver.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_driver.cpp#L466) | — | 本层调用 `GetDescription`，没有独立的批量读写。 |
| `const char* openni_wrapper::OpenNIDriver::getProductName (unsigned index) const noexcept` | [`io/src/openni_camera/openni_driver.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_driver.cpp#L473) | — | 本层调用 `GetDescription`，没有独立的批量读写。 |
| `unsigned short openni_wrapper::OpenNIDriver::getVendorID (unsigned index) const noexcept` | [`io/src/openni_camera/openni_driver.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_driver.cpp#L480) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `unsigned short openni_wrapper::OpenNIDriver::getProductID (unsigned index) const noexcept` | [`io/src/openni_camera/openni_driver.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_driver.cpp#L497) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `unsigned char openni_wrapper::OpenNIDriver::getBus (unsigned index) const noexcept` | [`io/src/openni_camera/openni_driver.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_driver.cpp#L514) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `unsigned char openni_wrapper::OpenNIDriver::getAddress (unsigned index) const noexcept` | [`io/src/openni_camera/openni_driver.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_driver.cpp#L528) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `openni_wrapper::OpenNIDriver::DeviceContext::DeviceContext (const xn::NodeInfo& device, xn::NodeInfo* image, xn::NodeInfo* depth, xn::NodeInfo* ir)` | [`io/src/openni_camera/openni_driver.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_driver.cpp#L542) | — | 函数体为空，仅保留接口或初始化列表。 |
| `openni_wrapper::OpenNIDriver::DeviceContext::DeviceContext (const xn::NodeInfo& device)` | [`io/src/openni_camera/openni_driver.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_driver.cpp#L551) | — | 函数体为空，仅保留接口或初始化列表。 |
| `openni_wrapper::OpenNIDriver::DeviceContext::DeviceContext (const DeviceContext& other) = default` | [`io/src/openni_camera/openni_driver.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_driver.cpp#L560) | — | 显式默认定义，未提供自有计算体。 |

## io/src/openni_camera/openni_exception.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `openni_wrapper::OpenNIException::OpenNIException (const std::string& function_name, const std::string& file_name, unsigned line_number, const std::string& message) noexcept` | [`io/src/openni_camera/openni_exception.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_exception.cpp#L46) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `openni_wrapper::OpenNIException::~OpenNIException () noexcept = default` | [`io/src/openni_camera/openni_exception.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_exception.cpp#L57) | — | 显式默认定义，未提供自有计算体。 |
| `OpenNIException& openni_wrapper::OpenNIException::operator = (const OpenNIException& exception) noexcept` | [`io/src/openni_camera/openni_exception.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_exception.cpp#L59) | — | 逐成员复制单个对象，容器成员沿用原赋值操作。 |
| `const char* openni_wrapper::OpenNIException::what () const noexcept` | [`io/src/openni_camera/openni_exception.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_exception.cpp#L65) | — | 本层调用 `c_str`，没有独立的批量读写。 |
| `const std::string& openni_wrapper::OpenNIException::getFunctionName () const noexcept` | [`io/src/openni_camera/openni_exception.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_exception.cpp#L70) | — | 仅返回 `function_name_` 的当前值。 |
| `const std::string& openni_wrapper::OpenNIException::getFileName () const noexcept` | [`io/src/openni_camera/openni_exception.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_exception.cpp#L75) | — | 仅返回 `file_name_` 的当前值。 |
| `unsigned openni_wrapper::OpenNIException::getLineNumber () const noexcept` | [`io/src/openni_camera/openni_exception.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_exception.cpp#L80) | — | 仅返回 `line_number_` 的当前值。 |

## io/src/openni_camera/openni_image_bayer_grbg.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `openni_wrapper::ImageBayerGRBG::ImageBayerGRBG (pcl::shared_ptr<xn::ImageMetaData> image_meta_data, DebayeringMethod method) noexcept` | [`io/src/openni_camera/openni_image_bayer_grbg.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_image_bayer_grbg.cpp#L51) | — | 函数体为空，仅保留接口或初始化列表。 |
| `openni_wrapper::ImageBayerGRBG::~ImageBayerGRBG () noexcept = default` | [`io/src/openni_camera/openni_image_bayer_grbg.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_image_bayer_grbg.cpp#L58) | — | 显式默认定义，未提供自有计算体。 |
| `bool openni_wrapper::ImageBayerGRBG::isResizingSupported ( unsigned input_width, unsigned input_height, unsigned output_width, unsigned output_height) const` | [`io/src/openni_camera/openni_image_bayer_grbg.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_image_bayer_grbg.cpp#L61) | — | 本层调用 `resizingSupported`，没有独立的批量读写。 |

## io/src/openni_camera/openni_image_rgb24.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `openni_wrapper::ImageRGB24::ImageRGB24 (pcl::shared_ptr<xn::ImageMetaData> image_meta_data) noexcept` | [`io/src/openni_camera/openni_image_rgb24.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_image_rgb24.cpp#L9) | — | 函数体为空，仅保留接口或初始化列表。 |
| `openni_wrapper::ImageRGB24::~ImageRGB24 () noexcept = default` | [`io/src/openni_camera/openni_image_rgb24.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_image_rgb24.cpp#L14) | — | 显式默认定义，未提供自有计算体。 |
| `bool openni_wrapper::ImageRGB24::isResizingSupported (unsigned input_width, unsigned input_height, unsigned output_width, unsigned output_height) const` | [`io/src/openni_camera/openni_image_rgb24.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_image_rgb24.cpp#L106) | — | 本层调用 `resizingSupported`，没有独立的批量读写。 |

## io/src/openni_camera/openni_image_yuv_422.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `openni_wrapper::ImageYUV422::ImageYUV422 (pcl::shared_ptr<xn::ImageMetaData> image_meta_data) noexcept` | [`io/src/openni_camera/openni_image_yuv_422.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_image_yuv_422.cpp#L50) | — | 函数体为空，仅保留接口或初始化列表。 |
| `openni_wrapper::ImageYUV422::~ImageYUV422 () noexcept = default` | [`io/src/openni_camera/openni_image_yuv_422.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_image_yuv_422.cpp#L55) | — | 显式默认定义，未提供自有计算体。 |
| `bool openni_wrapper::ImageYUV422::isResizingSupported (unsigned input_width, unsigned input_height, unsigned output_width, unsigned output_height) const` | [`io/src/openni_camera/openni_image_yuv_422.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_image_yuv_422.cpp#L57) | — | 本层调用 `resizingSupported`，没有独立的批量读写。 |

## io/src/openni_grabber.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::OpenNIGrabber::OpenNIGrabber (const std::string& device_id, const Mode& depth_mode, const Mode& image_mode)` | [`io/src/openni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L55) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::OpenNIGrabber::~OpenNIGrabber () noexcept` | [`io/src/openni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L110) | — | 释放对象资源，未承担逐元素数值变换。 |
| `void pcl::OpenNIGrabber::checkImageAndDepthSynchronizationRequired ()` | [`io/src/openni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L148) | — | 仅更新 `sync_required_`，无逐项遍历。 |
| `void pcl::OpenNIGrabber::checkImageStreamRequired ()` | [`io/src/openni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L158) | — | 仅更新 `image_required_`，无逐项遍历。 |
| `void pcl::OpenNIGrabber::checkDepthStreamRequired ()` | [`io/src/openni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L169) | — | 仅更新 `depth_required_`，无逐项遍历。 |
| `void pcl::OpenNIGrabber::checkIRStreamRequired ()` | [`io/src/openni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L183) | — | 仅更新 `ir_required_`，无逐项遍历。 |
| `void pcl::OpenNIGrabber::start ()` | [`io/src/openni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L192) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::OpenNIGrabber::stop ()` | [`io/src/openni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L233) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool pcl::OpenNIGrabber::isRunning () const` | [`io/src/openni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L256) | — | 仅返回 `running_` 的当前值。 |
| `void pcl::OpenNIGrabber::onInit (const std::string& device_id, const Mode& depth_mode, const Mode& image_mode)` | [`io/src/openni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L263) | — | 本层调用 `updateModeMaps`，没有独立的批量读写。 |
| `void pcl::OpenNIGrabber::signalsChanged ()` | [`io/src/openni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L275) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `std::string pcl::OpenNIGrabber::getName () const` | [`io/src/openni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L291) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::OpenNIGrabber::setupDevice (const std::string& device_id, const Mode& depth_mode, const Mode& image_mode)` | [`io/src/openni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L298) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::OpenNIGrabber::startSynchronization ()` | [`io/src/openni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L400) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::OpenNIGrabber::stopSynchronization ()` | [`io/src/openni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L417) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::OpenNIGrabber::imageCallback (openni_wrapper::Image::Ptr image, void*)` | [`io/src/openni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L432) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::OpenNIGrabber::depthCallback (openni_wrapper::DepthImage::Ptr depth_image, void*)` | [`io/src/openni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L445) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::OpenNIGrabber::irCallback (openni_wrapper::IRImage::Ptr ir_image, void*)` | [`io/src/openni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L465) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::OpenNIGrabber::imageDepthImageCallback (const openni_wrapper::Image::Ptr &image, const openni_wrapper::DepthImage::Ptr &depth_image)` | [`io/src/openni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L477) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::OpenNIGrabber::irDepthImageCallback (const openni_wrapper::IRImage::Ptr &ir_image, const openni_wrapper::DepthImage::Ptr &depth_image)` | [`io/src/openni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L499) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::OpenNIGrabber::updateModeMaps ()` | [`io/src/openni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L786) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool pcl::OpenNIGrabber::mapConfigMode2XnMode (int mode, XnMapOutputMode &xnmode) const` | [`io/src/openni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L823) | — | 本层调用 `find`，没有独立的批量读写。 |
| `std::vector<std::pair<int, XnMapOutputMode> > pcl::OpenNIGrabber::getAvailableDepthModes () const` | [`io/src/openni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L836) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `std::vector<std::pair<int, XnMapOutputMode> > pcl::OpenNIGrabber::getAvailableImageModes () const` | [`io/src/openni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L851) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `float pcl::OpenNIGrabber::getFramesPerSecond () const` | [`io/src/openni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L866) | — | 本层调用 `getDepthOutputMode`，没有独立的批量读写。 |

## io/src/pcd_grabber.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::PCDGrabberBase::PCDGrabberImpl::PCDGrabberImpl (pcl::PCDGrabberBase& grabber, const std::string& pcd_path, float frames_per_second, bool repeat)` | [`io/src/pcd_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_grabber.cpp#L106) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::PCDGrabberBase::PCDGrabberImpl::PCDGrabberImpl (pcl::PCDGrabberBase& grabber, const std::vector<std::string>& pcd_files, float frames_per_second, bool repeat)` | [`io/src/pcd_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_grabber.cpp#L125) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `void pcl::PCDGrabberBase::PCDGrabberImpl::readAhead ()` | [`io/src/pcd_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_grabber.cpp#L144) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool pcl::PCDGrabberBase::PCDGrabberImpl::readTARHeader ()` | [`io/src/pcd_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_grabber.cpp#L200) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::PCDGrabberBase::PCDGrabberImpl::closeTARFile ()` | [`io/src/pcd_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_grabber.cpp#L243) | — | 本层调用 `raw_close`，没有独立的批量读写。 |
| `int pcl::PCDGrabberBase::PCDGrabberImpl::openTARFile (const std::string &file_name)` | [`io/src/pcd_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_grabber.cpp#L253) | — | 本层调用 `raw_open`，没有独立的批量读写。 |
| `void pcl::PCDGrabberBase::PCDGrabberImpl::trigger ()` | [`io/src/pcd_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_grabber.cpp#L264) | — | 本层调用 `read_ahead_lock`，没有独立的批量读写。 |
| `void pcl::PCDGrabberBase::PCDGrabberImpl::scrapeForClouds (bool force)` | [`io/src/pcd_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_grabber.cpp#L276) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `bool pcl::PCDGrabberBase::PCDGrabberImpl::getCloudAt (std::size_t idx, pcl::PCLPointCloud2 &blob, Eigen::Vector4f &origin, Eigen::Quaternionf &orientation)` | [`io/src/pcd_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_grabber.cpp#L328) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `size_t pcl::PCDGrabberBase::PCDGrabberImpl::numFrames ()` | [`io/src/pcd_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_grabber.cpp#L345) | — | 本层调用 `scrapeForClouds`，没有独立的批量读写。 |
| `pcl::PCDGrabberBase::PCDGrabberBase (const std::string& pcd_path, float frames_per_second, bool repeat)` | [`io/src/pcd_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_grabber.cpp#L354) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::PCDGrabberBase::PCDGrabberBase (const std::vector<std::string>& pcd_files, float frames_per_second, bool repeat)` | [`io/src/pcd_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_grabber.cpp#L360) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::PCDGrabberBase::~PCDGrabberBase () noexcept` | [`io/src/pcd_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_grabber.cpp#L366) | — | 释放对象资源，未承担逐元素数值变换。 |
| `void pcl::PCDGrabberBase::start ()` | [`io/src/pcd_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_grabber.cpp#L372) | — | 本层调用 `start`，没有独立的批量读写。 |
| `void pcl::PCDGrabberBase::stop ()` | [`io/src/pcd_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_grabber.cpp#L387) | — | 本层调用 `stop`，没有独立的批量读写。 |
| `void pcl::PCDGrabberBase::trigger ()` | [`io/src/pcd_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_grabber.cpp#L398) | — | 本层调用 `non_blocking_call`，没有独立的批量读写。 |
| `bool pcl::PCDGrabberBase::isRunning () const` | [`io/src/pcd_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_grabber.cpp#L409) | — | 本层调用 `end`，没有独立的批量读写。 |
| `std::string pcl::PCDGrabberBase::getName () const` | [`io/src/pcd_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_grabber.cpp#L416) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::PCDGrabberBase::rewind ()` | [`io/src/pcd_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_grabber.cpp#L423) | — | 仅更新 `impl_->pcd_iterator_`，无逐项遍历。 |
| `float pcl::PCDGrabberBase::getFramesPerSecond () const` | [`io/src/pcd_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_grabber.cpp#L430) | — | 仅返回 `impl_->frames_per_second_` 的当前值。 |
| `bool pcl::PCDGrabberBase::isRepeatOn () const` | [`io/src/pcd_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_grabber.cpp#L437) | — | 仅返回 `impl_->repeat_` 的当前值。 |
| `bool pcl::PCDGrabberBase::getCloudAt (std::size_t idx, pcl::PCLPointCloud2 &blob, Eigen::Vector4f &origin, Eigen::Quaternionf &orientation) const` | [`io/src/pcd_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_grabber.cpp#L444) | — | 本层调用 `getCloudAt`，没有独立的批量读写。 |
| `size_t pcl::PCDGrabberBase::numFrames () const` | [`io/src/pcd_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_grabber.cpp#L454) | — | 本层调用 `numFrames`，没有独立的批量读写。 |

## io/src/pcd_io.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `void pcl::PCDWriter::setLockingPermissions (const std::string &file_name, boost::interprocess::file_lock &lock)` | [`io/src/pcd_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_io.cpp#L57) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::PCDWriter::resetLockingPermissions (const std::string &file_name, boost::interprocess::file_lock &lock)` | [`io/src/pcd_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_io.cpp#L89) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `int pcl::PCDReader::readHeader (std::istream &fs, pcl::PCLPointCloud2 &cloud, Eigen::Vector4f &origin, Eigen::Quaternionf &orientation, int &pcd_version, int &data_type, unsigned int &data_idx)` | [`io/src/pcd_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_io.cpp#L114) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `int pcl::PCDReader::readHeader (const std::string &file_name, pcl::PCLPointCloud2 &cloud, Eigen::Vector4f &origin, Eigen::Quaternionf &orientation, int &pcd_version, int &data_type, unsigned int &data_idx, const int offset)` | [`io/src/pcd_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_io.cpp#L393) | — | 本层调用 `empty`，没有独立的批量读写。 |
| `int pcl::PCDReader::readHeader (const std::string &file_name, pcl::PCLPointCloud2 &cloud, const int offset)` | [`io/src/pcd_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_io.cpp#L442) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `int pcl::PCDReader::readBodyASCII (std::istream &fs, pcl::PCLPointCloud2 &cloud, int )` | [`io/src/pcd_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_io.cpp#L455) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `int pcl::PCDReader::read (const std::string &file_name, pcl::PCLPointCloud2 &cloud, Eigen::Vector4f &origin, Eigen::Quaternionf &orientation, int &pcd_version, const int offset)` | [`io/src/pcd_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_io.cpp#L680) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `int pcl::PCDReader::read (const std::string &file_name, pcl::PCLPointCloud2 &cloud, const int offset)` | [`io/src/pcd_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_io.cpp#L835) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `std::string pcl::PCDWriter::generateHeaderASCII (const pcl::PCLPointCloud2 &cloud, const Eigen::Vector4f &origin, const Eigen::Quaternionf &orientation)` | [`io/src/pcd_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_io.cpp#L851) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `std::string pcl::PCDWriter::generateHeaderBinary (const pcl::PCLPointCloud2 &cloud, const Eigen::Vector4f &origin, const Eigen::Quaternionf &orientation)` | [`io/src/pcd_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_io.cpp#L961) | — | 循环围绕 `sort` 的逐项结果组织，未识别出可单独合批的后处理。 |
| `int pcl::PCDWriter::generateHeaderBinaryCompressed (std::ostream &os, const pcl::PCLPointCloud2 &cloud, const Eigen::Vector4f &origin, const Eigen::Quaternionf &orientation)` | [`io/src/pcd_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_io.cpp#L1048) | — | 按数据选择邻域或桶位置，同址更新和边界分支限制直接合批。 |
| `std::string pcl::PCDWriter::generateHeaderBinaryCompressed (const pcl::PCLPointCloud2 &cloud, const Eigen::Vector4f &origin, const Eigen::Quaternionf &orientation)` | [`io/src/pcd_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_io.cpp#L1101) | — | 本层调用 `generateHeaderBinaryCompressed`，没有独立的批量读写。 |
| `int pcl::PCDWriter::writeASCII (const std::string &file_name, const pcl::PCLPointCloud2 &cloud, const Eigen::Vector4f &origin, const Eigen::Quaternionf &orientation, const int precision)` | [`io/src/pcd_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_io.cpp#L1112) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `int pcl::PCDWriter::writeBinary (std::ostream &os, const pcl::PCLPointCloud2 &cloud, const Eigen::Vector4f &origin, const Eigen::Quaternionf &orientation)` | [`io/src/pcd_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_io.cpp#L1222) | — | 按流或文件接口处理单次输入输出，顺序由格式约定决定。 |
| `int pcl::PCDWriter::writeBinary (const std::string &file_name, const pcl::PCLPointCloud2 &cloud, const Eigen::Vector4f &origin, const Eigen::Quaternionf &orientation)` | [`io/src/pcd_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_io.cpp#L1245) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `int pcl::PCDWriter::writeBinaryCompressed (const std::string &file_name, const pcl::PCLPointCloud2 &cloud, const Eigen::Vector4f &origin, const Eigen::Quaternionf &orientation)` | [`io/src/pcd_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_io.cpp#L1476) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |

## io/src/ply/ply_parser.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `bool pcl::io::ply::ply_parser::parse (const std::string& filename)` | [`io/src/ply/ply_parser.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply/ply_parser.cpp#L47) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |

## io/src/ply_io.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `bool 匿名::requiresUint32FaceListSize(const pcl::PolygonMesh& mesh)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L53) | — | 本层调用 `any_of`，没有独立的批量读写。 |
| `std::tuple<std::function<void ()>, std::function<void ()> > pcl::PLYReader::elementDefinitionCallback (const std::string& element_name, std::size_t count)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L63) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `bool pcl::PLYReader::endHeaderCallback ()` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L100) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template<typename Scalar> void pcl::PLYReader::appendScalarProperty (const std::string& name, const std::size_t& size)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L107) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool pcl::PLYReader::amendProperty (const std::string& old_name, const std::string& new_name, std::uint8_t new_datatype)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L119) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <> std::function<void (pcl::io::ply::float32)> pcl::PLYReader::scalarPropertyDefinitionCallback (const std::string& element_name, const std::string& property_name)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L140) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <> std::function<void (pcl::io::ply::uint8)> pcl::PLYReader::scalarPropertyDefinitionCallback (const std::string& element_name, const std::string& property_name)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L202) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <> std::function<void (pcl::io::ply::int32)> pcl::PLYReader::scalarPropertyDefinitionCallback (const std::string& element_name, const std::string& property_name)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L238) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <typename Scalar> std::function<void (Scalar)> pcl::PLYReader::scalarPropertyDefinitionCallback (const std::string& element_name, const std::string& property_name)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L261) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template<typename T> inline std::enable_if_t<std::is_floating_point<T>::value> pcl::unsetDenseFlagIfNotFinite(T value, PCLPointCloud2* cloud)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L272) | — | 本层调用 `isfinite`，没有独立的批量读写。 |
| `template<typename T> inline std::enable_if_t<std::is_integral<T>::value> pcl::unsetDenseFlagIfNotFinite(T , PCLPointCloud2* )` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L281) | — | 函数体为空，仅保留接口或初始化列表。 |
| `template<typename Scalar> void pcl::PLYReader::vertexScalarPropertyCallback (Scalar value)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L287) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <typename SizeType> void pcl::PLYReader::vertexListPropertyBeginCallback (const std::string& name, SizeType size)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L303) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `template<typename ContentType> void pcl::PLYReader::vertexListPropertyContentCallback (ContentType value)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L318) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <typename SizeType, typename ContentType> std::tuple<std::function<void (SizeType)>, std::function<void (ContentType)>, std::function<void ()> > pcl::PLYReader::listPropertyDefinitionCallback (const std::string& element_name, const std::string& property_name)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L335) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::PLYReader::vertexColorCallback (const std::string& color_name, pcl::io::ply::uint8 color)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L378) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::PLYReader::vertexAlphaCallback (pcl::io::ply::uint8 alpha)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L407) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::PLYReader::vertexIntensityCallback (pcl::io::ply::uint8 intensity)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L419) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::PLYReader::vertexBeginCallback ()` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L435) | — | 仅更新 `vertex_offset_before_`，无逐项遍历。 |
| `void pcl::PLYReader::vertexEndCallback ()` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L441) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `void pcl::PLYReader::rangeGridBeginCallback ()` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L454) | — | 本层调用 `emplace_back`，没有独立的批量读写。 |
| `void pcl::PLYReader::rangeGridVertexIndicesBeginCallback (pcl::io::ply::uint8 size)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L460) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `void pcl::PLYReader::rangeGridVertexIndicesElementCallback (pcl::io::ply::int32 vertex_index)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L466) | — | 本层调用 `back`，没有独立的批量读写。 |
| `void pcl::PLYReader::rangeGridVertexIndicesEndCallback ()` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L472) | — | 函数体为空，仅保留接口或初始化列表。 |
| `void pcl::PLYReader::rangeGridEndCallback ()` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L475) | — | 函数体为空，仅保留接口或初始化列表。 |
| `void pcl::PLYReader::faceBeginCallback ()` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L478) | — | 本层调用 `emplace_back`，没有独立的批量读写。 |
| `void pcl::PLYReader::faceVertexIndicesBeginCallback (pcl::io::ply::uint8 size)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L484) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `void pcl::PLYReader::faceVertexIndicesElementCallback (pcl::io::ply::int32 vertex_index)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L490) | — | 本层调用 `back`，没有独立的批量读写。 |
| `void pcl::PLYReader::faceVertexIndicesEndCallback ()` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L496) | — | 函数体为空，仅保留接口或初始化列表。 |
| `void pcl::PLYReader::faceEndCallback ()` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L499) | — | 函数体为空，仅保留接口或初始化列表。 |
| `void pcl::PLYReader::objInfoCallback (const std::string& line)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L502) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::PLYReader::vertexListPropertyEndCallback ()` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L525) | — | 函数体为空，仅保留接口或初始化列表。 |
| `bool pcl::PLYReader::parse (const std::string& istream_filename)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L528) | — | 本层调用 `info_callback`，没有独立的批量读写。 |
| `int pcl::PLYReader::readHeader (const std::string &file_name, pcl::PCLPointCloud2 &cloud, Eigen::Vector4f &origin, Eigen::Quaternionf &orientation, int &, int &, unsigned int &, const int)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L569) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `int pcl::PLYReader::read (const std::string &file_name, pcl::PCLPointCloud2 &cloud, Eigen::Vector4f &origin, Eigen::Quaternionf &orientation, int &ply_version, const int)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L592) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `int pcl::PLYReader::read (const std::string &file_name, pcl::PolygonMesh &mesh, Eigen::Vector4f &origin, Eigen::Quaternionf &orientation, int &ply_version, const int offset)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L689) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `int pcl::PLYReader::read (const std::string &file_name, pcl::PolygonMesh &mesh, const int offset)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L789) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `std::string pcl::PLYWriter::generateHeader (const pcl::PCLPointCloud2 &cloud, const Eigen::Vector4f &origin, const Eigen::Quaternionf &, bool binary, bool use_camera, int valid_points)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L799) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `int pcl::PLYWriter::writeASCII (const std::string &file_name, const pcl::PCLPointCloud2 &cloud, const Eigen::Vector4f &origin, const Eigen::Quaternionf &orientation, int precision, bool use_camera)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L936) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::PLYWriter::writeContentWithCameraASCII (int nr_points, const pcl::PCLPointCloud2 &cloud, const Eigen::Vector4f &origin, const Eigen::Quaternionf &orientation, std::ofstream& fs)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L982) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `void pcl::PLYWriter::writeContentWithRangeGridASCII (int nr_points, const pcl::PCLPointCloud2 &cloud, std::ostringstream& fs, int& valid_points)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L1095) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `int pcl::PLYWriter::writeBinary (const std::string& file_name, const pcl::PCLPointCloud2& cloud, const Eigen::Vector4f& origin, const Eigen::Quaternionf& orientation, bool use_camera)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L1217) | — | 本层调用 `empty`，没有独立的批量读写。 |
| `int pcl::PLYWriter::writeBinary (std::ostream& os, const pcl::PCLPointCloud2& cloud, const Eigen::Vector4f& origin, const Eigen::Quaternionf& orientation, bool use_camera)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L1251) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `void pcl::io::writePLYHeader (std::ostream& fs, const pcl::PolygonMesh& mesh, const std::string& format)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L1503) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `int pcl::io::savePLYFile (const std::string &file_name, const pcl::PolygonMesh &mesh, unsigned precision)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L1547) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `int pcl::io::savePLYFileBinary (const std::string &file_name, const pcl::PolygonMesh &mesh)` | [`io/src/ply_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ply_io.cpp#L1637) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |

## io/src/png_io.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `void 匿名::flipAndWritePng(const std::string &file_name, vtkSmartPointer<vtkImageImport>& importer)` | [`io/src/png_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/png_io.cpp#L48) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::io::saveCharPNGFile (const std::string &file_name, const unsigned char *char_data, int width, int height, int channels)` | [`io/src/png_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/png_io.cpp#L65) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::io::saveShortPNGFile (const std::string &file_name, const unsigned short *short_image, int width, int height, int channels)` | [`io/src/png_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/png_io.cpp#L81) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::io::saveRgbPNGFile (const std::string& file_name, const unsigned char *rgb_image, int width, int height)` | [`io/src/png_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/png_io.cpp#L97) | — | 本层调用 `saveCharPNGFile`，没有独立的批量读写。 |
| `void pcl::io::savePNGFile (const std::string& file_name, const pcl::PointCloud<unsigned char>& cloud)` | [`io/src/png_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/png_io.cpp#L103) | — | 本层调用 `saveCharPNGFile`，没有独立的批量读写。 |
| `void pcl::io::savePNGFile (const std::string& file_name, const pcl::PointCloud<unsigned short>& cloud)` | [`io/src/png_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/png_io.cpp#L109) | — | 本层调用 `saveShortPNGFile`，没有独立的批量读写。 |
| `void pcl::io::savePNGFile (const std::string& file_name, const pcl::PCLImage& image)` | [`io/src/png_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/png_io.cpp#L115) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## io/src/real_sense/real_sense_device_manager.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename T> void releasePXCResource (T* resource)` | [`io/src/real_sense/real_sense_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense/real_sense_device_manager.cpp#L48) | — | 本层调用 `Release`，没有独立的批量读写。 |
| `template <typename T> std::shared_ptr<T> makePXCSharedPtr (T* resource)` | [`io/src/real_sense/real_sense_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense/real_sense_device_manager.cpp#L58) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `std::shared_ptr<PXCSession> createPXCSession ()` | [`io/src/real_sense/real_sense_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense/real_sense_device_manager.cpp#L64) | — | 本层调用 `CreateInstance`，没有独立的批量读写。 |
| `std::shared_ptr<PXCCaptureManager> createPXCCaptureManager (PXCSession& session)` | [`io/src/real_sense/real_sense_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense/real_sense_device_manager.cpp#L73) | — | 本层调用 `CreateCaptureManager`，没有独立的批量读写。 |
| `std::shared_ptr<PXCCapture> createPXCCapture (PXCSession& session, pxcUID iuid)` | [`io/src/real_sense/real_sense_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense/real_sense_device_manager.cpp#L82) | — | 本层调用 `CreateImpl`，没有独立的批量读写。 |
| `std::shared_ptr<PXCCapture::Device> createPXCCaptureDevice (PXCCapture& capture, pxcI32 didx)` | [`io/src/real_sense/real_sense_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense/real_sense_device_manager.cpp#L91) | — | 本层调用 `CreateDevice`，没有独立的批量读写。 |
| `std::string toString (const pxcCHAR* pxc_string, std::size_t max_length)` | [`io/src/real_sense/real_sense_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense/real_sense_device_manager.cpp#L103) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `pcl::io::real_sense::RealSenseDeviceManager::RealSenseDeviceManager ()` | [`io/src/real_sense/real_sense_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense/real_sense_device_manager.cpp#L116) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::io::real_sense::RealSenseDevice::Ptr pcl::io::real_sense::RealSenseDeviceManager::captureDevice ()` | [`io/src/real_sense/real_sense_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense/real_sense_device_manager.cpp#L122) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `pcl::io::real_sense::RealSenseDevice::Ptr pcl::io::real_sense::RealSenseDeviceManager::captureDevice (std::size_t index)` | [`io/src/real_sense/real_sense_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense/real_sense_device_manager.cpp#L135) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `pcl::io::real_sense::RealSenseDevice::Ptr pcl::io::real_sense::RealSenseDeviceManager::captureDevice (const std::string& sn)` | [`io/src/real_sense/real_sense_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense/real_sense_device_manager.cpp#L146) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `void pcl::io::real_sense::RealSenseDeviceManager::populateDeviceList ()` | [`io/src/real_sense/real_sense_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense/real_sense_device_manager.cpp#L163) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `pcl::io::real_sense::RealSenseDevice::Ptr pcl::io::real_sense::RealSenseDeviceManager::capture (DeviceInfo& device_info)` | [`io/src/real_sense/real_sense_device_manager.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense/real_sense_device_manager.cpp#L200) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## io/src/real_sense_2_grabber.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::RealSense2Grabber::RealSense2Grabber ( const std::string& file_name_or_serial_number, const bool repeat_playback )` | [`io/src/real_sense_2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_2_grabber.cpp#L52) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::RealSense2Grabber::~RealSense2Grabber ()` | [`io/src/real_sense_2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_2_grabber.cpp#L62) | — | 释放对象资源，未承担逐元素数值变换。 |
| `void pcl::RealSense2Grabber::start ()` | [`io/src/real_sense_2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_2_grabber.cpp#L76) | — | 本层调用 `isRunning`，没有独立的批量读写。 |
| `void pcl::RealSense2Grabber::stop ()` | [`io/src/real_sense_2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_2_grabber.cpp#L132) | — | 本层调用 `isRunning`，没有独立的批量读写。 |
| `bool pcl::RealSense2Grabber::isRunning () const` | [`io/src/real_sense_2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_2_grabber.cpp#L146) | — | 仅返回 `running_` 的当前值。 |
| `float pcl::RealSense2Grabber::getFramesPerSecond () const` | [`io/src/real_sense_2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_2_grabber.cpp#L152) | — | 仅返回 `fps_` 的当前值。 |
| `void pcl::RealSense2Grabber::signalsChanged ()` | [`io/src/real_sense_2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_2_grabber.cpp#L158) | — | 本层调用 `reInitialize`，没有独立的批量读写。 |
| `void pcl::RealSense2Grabber::threadFunction ()` | [`io/src/real_sense_2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_2_grabber.cpp#L164) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `void pcl::RealSense2Grabber::reInitialize ()` | [`io/src/real_sense_2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_2_grabber.cpp#L215) | — | 本层调用 `isRunning`，没有独立的批量读写。 |
| `pcl::PointCloud<pcl::PointXYZ>::Ptr pcl::RealSense2Grabber::convertDepthToPointXYZ ( const rs2::points& points )` | [`io/src/real_sense_2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_2_grabber.cpp#L224) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `pcl::PointCloud<pcl::PointXYZRGB>::Ptr pcl::RealSense2Grabber::convertRGBDepthToPointXYZRGB ( const rs2::points& points, const rs2::video_frame& texture )` | [`io/src/real_sense_2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_2_grabber.cpp#L230) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `pcl::PointCloud<pcl::PointXYZRGBA>::Ptr pcl::RealSense2Grabber::convertRGBADepthToPointXYZRGBA ( const rs2::points& points, const rs2::video_frame& texture )` | [`io/src/real_sense_2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_2_grabber.cpp#L243) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `pcl::PointCloud<pcl::PointXYZI>::Ptr pcl::RealSense2Grabber::convertIntensityDepthToPointXYZRGBI ( const rs2::points& points, const rs2::video_frame& texture )` | [`io/src/real_sense_2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_2_grabber.cpp#L256) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `size_t pcl::RealSense2Grabber::getTextureIdx (const rs2::video_frame & texture, float u, float v)` | [`io/src/real_sense_2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_2_grabber.cpp#L316) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `pcl::RGB pcl::RealSense2Grabber::getTextureColor ( const rs2::video_frame& texture, float u, float v )` | [`io/src/real_sense_2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_2_grabber.cpp#L325) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `std::uint8_t pcl::RealSense2Grabber::getTextureIntensity ( const rs2::video_frame& texture, float u, float v )` | [`io/src/real_sense_2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_2_grabber.cpp#L338) | — | 本层调用 `getTextureIdx`，没有独立的批量读写。 |

## io/src/real_sense_grabber.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename T> inline void convertPoint (const PXCPoint3DF32& src, T& tgt)` | [`io/src/real_sense_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_grabber.cpp#L57) | — | 本层调用 `quiet_NaN`，没有独立的批量读写。 |
| `pcl::RealSenseGrabber::Mode::Mode ()` | [`io/src/real_sense_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_grabber.cpp#L73) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::RealSenseGrabber::Mode::Mode (unsigned int f)` | [`io/src/real_sense_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_grabber.cpp#L78) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::RealSenseGrabber::Mode::Mode (unsigned int dw, unsigned int dh)` | [`io/src/real_sense_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_grabber.cpp#L83) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::RealSenseGrabber::Mode::Mode (unsigned int f, unsigned int dw, unsigned int dh)` | [`io/src/real_sense_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_grabber.cpp#L88) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::RealSenseGrabber::Mode::Mode (unsigned int dw, unsigned int dh, unsigned int cw, unsigned int ch)` | [`io/src/real_sense_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_grabber.cpp#L93) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::RealSenseGrabber::Mode::Mode (unsigned int f, unsigned int dw, unsigned int dh, unsigned int cw, unsigned int ch)` | [`io/src/real_sense_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_grabber.cpp#L98) | — | 函数体为空，仅保留接口或初始化列表。 |
| `bool pcl::RealSenseGrabber::Mode::operator== (const pcl::RealSenseGrabber::Mode& m) const` | [`io/src/real_sense_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_grabber.cpp#L103) | — | 一次处理一组操作数，批次及访问次序由外层决定。 |
| `pcl::RealSenseGrabber::RealSenseGrabber (const std::string& device_id, const Mode& mode, bool strict)` | [`io/src/real_sense_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_grabber.cpp#L113) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::RealSenseGrabber::~RealSenseGrabber () noexcept` | [`io/src/real_sense_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_grabber.cpp#L133) | — | 释放对象资源，未承担逐元素数值变换。 |
| `void pcl::RealSenseGrabber::start ()` | [`io/src/real_sense_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_grabber.cpp#L141) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::RealSenseGrabber::stop ()` | [`io/src/real_sense_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_grabber.cpp#L177) | — | 本层调用 `join`，没有独立的批量读写。 |
| `bool pcl::RealSenseGrabber::isRunning () const` | [`io/src/real_sense_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_grabber.cpp#L187) | — | 仅返回 `is_running_` 的当前值。 |
| `float pcl::RealSenseGrabber::getFramesPerSecond () const` | [`io/src/real_sense_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_grabber.cpp#L193) | — | 本层调用 `lock`，没有独立的批量读写。 |
| `void pcl::RealSenseGrabber::setConfidenceThreshold (unsigned int threshold)` | [`io/src/real_sense_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_grabber.cpp#L200) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::RealSenseGrabber::enableTemporalFiltering (TemporalFilteringType type, std::size_t window_size)` | [`io/src/real_sense_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_grabber.cpp#L214) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::RealSenseGrabber::disableTemporalFiltering ()` | [`io/src/real_sense_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_grabber.cpp#L230) | — | 本层调用 `enableTemporalFiltering`，没有独立的批量读写。 |
| `const std::string& pcl::RealSenseGrabber::getDeviceSerialNumber () const` | [`io/src/real_sense_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_grabber.cpp#L236) | — | 本层调用 `getSerialNumber`，没有独立的批量读写。 |
| `std::vector<pcl::RealSenseGrabber::Mode> pcl::RealSenseGrabber::getAvailableModes (bool only_depth) const` | [`io/src/real_sense_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_grabber.cpp#L242) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `void pcl::RealSenseGrabber::setMode (const Mode& mode, bool strict)` | [`io/src/real_sense_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_grabber.cpp#L276) | — | 本层调用 `stop`，没有独立的批量读写。 |
| `float pcl::RealSenseGrabber::computeModeScore (const Mode& mode)` | [`io/src/real_sense_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_grabber.cpp#L423) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::RealSenseGrabber::selectMode ()` | [`io/src/real_sense_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_grabber.cpp#L443) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `void pcl::RealSenseGrabber::createDepthBuffer ()` | [`io/src/real_sense_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/real_sense_grabber.cpp#L464) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## io/src/robot_eye_grabber.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::RobotEyeGrabber::RobotEyeGrabber ()` | [`io/src/robot_eye_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/robot_eye_grabber.cpp#L45) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::RobotEyeGrabber::RobotEyeGrabber (const boost::asio::ip::address& ipAddress, unsigned short port)` | [`io/src/robot_eye_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/robot_eye_grabber.cpp#L56) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::RobotEyeGrabber::~RobotEyeGrabber () noexcept` | [`io/src/robot_eye_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/robot_eye_grabber.cpp#L67) | — | 释放对象资源，未承担逐元素数值变换。 |
| `std::string pcl::RobotEyeGrabber::getName () const` | [`io/src/robot_eye_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/robot_eye_grabber.cpp#L74) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `float pcl::RobotEyeGrabber::getFramesPerSecond () const` | [`io/src/robot_eye_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/robot_eye_grabber.cpp#L81) | — | 仅返回 `0.0f` 的当前值。 |
| `bool pcl::RobotEyeGrabber::isRunning () const` | [`io/src/robot_eye_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/robot_eye_grabber.cpp#L88) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `unsigned short pcl::RobotEyeGrabber::getDataPort () const` | [`io/src/robot_eye_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/robot_eye_grabber.cpp#L95) | — | 仅返回 `data_port_` 的当前值。 |
| `void pcl::RobotEyeGrabber::setDataPort (const unsigned short port)` | [`io/src/robot_eye_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/robot_eye_grabber.cpp#L102) | — | 仅更新 `data_port_`，无逐项遍历。 |
| `const boost::asio::ip::address& pcl::RobotEyeGrabber::getSensorAddress () const` | [`io/src/robot_eye_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/robot_eye_grabber.cpp#L109) | — | 仅返回 `sensor_address_` 的当前值。 |
| `void pcl::RobotEyeGrabber::setSensorAddress (const boost::asio::ip::address& ipAddress)` | [`io/src/robot_eye_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/robot_eye_grabber.cpp#L116) | — | 仅更新 `sensor_address_`，无逐项遍历。 |
| `std::size_t pcl::RobotEyeGrabber::getSignalPointCloudSize () const` | [`io/src/robot_eye_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/robot_eye_grabber.cpp#L123) | — | 仅返回 `signal_point_cloud_size_` 的当前值。 |
| `void pcl::RobotEyeGrabber::setSignalPointCloudSize (std::size_t numberOfPoints)` | [`io/src/robot_eye_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/robot_eye_grabber.cpp#L130) | — | 仅更新 `signal_point_cloud_size_`，无逐项遍历。 |
| `pcl::PointCloud<pcl::PointXYZI>::Ptr pcl::RobotEyeGrabber::getPointCloud () const` | [`io/src/robot_eye_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/robot_eye_grabber.cpp#L137) | — | 仅返回 `point_cloud_xyzi_` 的当前值。 |
| `void pcl::RobotEyeGrabber::resetPointCloud ()` | [`io/src/robot_eye_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/robot_eye_grabber.cpp#L144) | — | 本层调用 `reset`，没有独立的批量读写。 |
| `void pcl::RobotEyeGrabber::consumerThreadLoop ()` | [`io/src/robot_eye_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/robot_eye_grabber.cpp#L152) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `void pcl::RobotEyeGrabber::convertPacketData (unsigned char *data_packet, std::size_t length)` | [`io/src/robot_eye_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/robot_eye_grabber.cpp#L165) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `void pcl::RobotEyeGrabber::computeXYZI (pcl::PointXYZI& point, unsigned char* point_data)` | [`io/src/robot_eye_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/robot_eye_grabber.cpp#L222) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::RobotEyeGrabber::computeTimestamp (std::uint32_t& timestamp, unsigned char* point_data)` | [`io/src/robot_eye_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/robot_eye_grabber.cpp#L254) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::RobotEyeGrabber::socketThreadLoop ()` | [`io/src/robot_eye_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/robot_eye_grabber.cpp#L268) | — | 本层调用 `asyncSocketReceive`，没有独立的批量读写。 |
| `void pcl::RobotEyeGrabber::asyncSocketReceive ()` | [`io/src/robot_eye_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/robot_eye_grabber.cpp#L277) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::RobotEyeGrabber::socketCallback (const boost::system::error_code&, std::size_t number_of_bytes)` | [`io/src/robot_eye_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/robot_eye_grabber.cpp#L288) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `void pcl::RobotEyeGrabber::start ()` | [`io/src/robot_eye_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/robot_eye_grabber.cpp#L307) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::RobotEyeGrabber::stop ()` | [`io/src/robot_eye_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/robot_eye_grabber.cpp#L334) | — | 本层调用 `isRunning`，没有独立的批量读写。 |

## io/src/tim_grabber.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::TimGrabber::TimGrabber ()` | [`io/src/tim_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/tim_grabber.cpp#L14) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::TimGrabber::TimGrabber (const boost::asio::ip::address& ipAddress, const std::uint16_t port)` | [`io/src/tim_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/tim_grabber.cpp#L21) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::TimGrabber::~TimGrabber () noexcept` | [`io/src/tim_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/tim_grabber.cpp#L30) | — | 释放对象资源，未承担逐元素数值变换。 |
| `void pcl::TimGrabber::initialize ()` | [`io/src/tim_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/tim_grabber.cpp#L38) | — | 本层调用 `buildLookupTables`，没有独立的批量读写。 |
| `float pcl::TimGrabber::getFramesPerSecond () const` | [`io/src/tim_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/tim_grabber.cpp#L49) | — | 本层调用 `lock`，没有独立的批量读写。 |
| `void pcl::TimGrabber::buildLookupTables ()` | [`io/src/tim_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/tim_grabber.cpp#L57) | — | 按 `i < amount_of_data_` 逐项处理，暂未识别出可省去的独立数值操作或数据重排。 |
| `void pcl::TimGrabber::updateLookupTables ()` | [`io/src/tim_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/tim_grabber.cpp#L75) | — | 本层调用 `size`，没有独立的批量读写。 |
| `bool pcl::TimGrabber::isValidPacket () const` | [`io/src/tim_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/tim_grabber.cpp#L84) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::TimGrabber::receiveTimPacket ()` | [`io/src/tim_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/tim_grabber.cpp#L90) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `void pcl::TimGrabber::parsePacketHeader (std::string const& header)` | [`io/src/tim_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/tim_grabber.cpp#L116) | — | 本层调用 `rfind`，没有独立的批量读写。 |
| `void pcl::TimGrabber::parsePacketBody (std::string const& body)` | [`io/src/tim_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/tim_grabber.cpp#L127) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `void pcl::TimGrabber::processTimPacket (std::string const& packet)` | [`io/src/tim_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/tim_grabber.cpp#L140) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |
| `void pcl::TimGrabber::publishSignal ()` | [`io/src/tim_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/tim_grabber.cpp#L170) | — | 本层调用 `operator`，没有独立的批量读写。 |
| `void pcl::TimGrabber::start ()` | [`io/src/tim_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/tim_grabber.cpp#L177) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::TimGrabber::stop ()` | [`io/src/tim_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/tim_grabber.cpp#L199) | — | 本层调用 `join`，没有独立的批量读写。 |
| `bool pcl::TimGrabber::isRunning () const` | [`io/src/tim_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/tim_grabber.cpp#L209) | — | 仅返回 `is_running_` 的当前值。 |
| `std::string pcl::TimGrabber::getName () const` | [`io/src/tim_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/tim_grabber.cpp#L215) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::TimGrabber::processGrabbing ()` | [`io/src/tim_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/tim_grabber.cpp#L222) | — | 设备回调或报文状态决定后续操作，不能将各次外部访问视作独立数组。 |

## io/src/vlp_grabber.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::VLPGrabber::VLPGrabber (const std::string& pcapFile)` | [`io/src/vlp_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vlp_grabber.cpp#L44) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::VLPGrabber::VLPGrabber (const boost::asio::ip::address& ipAddress, const std::uint16_t port)` | [`io/src/vlp_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vlp_grabber.cpp#L52) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::VLPGrabber::~VLPGrabber () noexcept = default` | [`io/src/vlp_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vlp_grabber.cpp#L61) | — | 显式默认定义，未提供自有计算体。 |
| `void pcl::VLPGrabber::initializeLaserMapping ()` | [`io/src/vlp_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vlp_grabber.cpp#L64) | — | 按数据选择邻域或桶位置，同址更新和边界分支限制直接合批。 |
| `void pcl::VLPGrabber::loadVLP16Corrections ()` | [`io/src/vlp_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vlp_grabber.cpp#L75) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `boost::asio::ip::address pcl::VLPGrabber::getDefaultNetworkAddress ()` | [`io/src/vlp_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vlp_grabber.cpp#L92) | — | 本层调用 `make_address`，没有独立的批量读写。 |
| `void pcl::VLPGrabber::toPointClouds (HDLDataPacket *dataPacket)` | [`io/src/vlp_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vlp_grabber.cpp#L99) | — | 按 `i < HDL_FIRING_PER_PKT` 调用 `isnan`，暂未识别出可省去的独立数值操作或数据重排。 |
| `std::string pcl::VLPGrabber::getName () const` | [`io/src/vlp_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vlp_grabber.cpp#L215) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::VLPGrabber::setLaserColorRGB (const pcl::RGB& color, const std::uint8_t laserNumber)` | [`io/src/vlp_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vlp_grabber.cpp#L222) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `std::uint8_t pcl::VLPGrabber::getMaximumNumberOfLasers () const` | [`io/src/vlp_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vlp_grabber.cpp#L233) | — | 仅返回 `VLP_MAX_NUM_LASERS` 的当前值。 |

## io/src/vtk_io.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `int pcl::io::saveVTKFile (const std::string &file_name, const pcl::PolygonMesh &triangles, unsigned precision)` | [`io/src/vtk_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vtk_io.cpp#L46) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `int pcl::io::saveVTKFile (const std::string &file_name, const pcl::PCLPointCloud2 &cloud, unsigned precision)` | [`io/src/vtk_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vtk_io.cpp#L140) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |

## io/src/vtk_lib_io.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `int pcl::io::loadPolygonFile (const std::string &file_name, pcl::PolygonMesh& mesh)` | [`io/src/vtk_lib_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vtk_lib_io.cpp#L66) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `bool pcl::io::savePolygonFile (const std::string &file_name, const pcl::PolygonMesh& mesh, const bool binary_format)` | [`io/src/vtk_lib_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vtk_lib_io.cpp#L90) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `int pcl::io::loadPolygonFileVTK (const std::string &file_name, pcl::PolygonMesh& mesh)` | [`io/src/vtk_lib_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vtk_lib_io.cpp#L110) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `int pcl::io::loadPolygonFilePLY (const std::string &file_name, pcl::PolygonMesh& mesh)` | [`io/src/vtk_lib_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vtk_lib_io.cpp#L124) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `int pcl::io::loadPolygonFileOBJ (const std::string &file_name, pcl::PolygonMesh& mesh)` | [`io/src/vtk_lib_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vtk_lib_io.cpp#L138) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `int pcl::io::loadPolygonFileOBJ (const std::string &file_name, pcl::TextureMesh& mesh)` | [`io/src/vtk_lib_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vtk_lib_io.cpp#L151) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `int pcl::io::loadPolygonFileSTL (const std::string &file_name, pcl::PolygonMesh& mesh)` | [`io/src/vtk_lib_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vtk_lib_io.cpp#L165) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool pcl::io::savePolygonFileVTK (const std::string &file_name, const pcl::PolygonMesh& mesh, const bool binary_format)` | [`io/src/vtk_lib_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vtk_lib_io.cpp#L179) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool pcl::io::savePolygonFilePLY (const std::string &file_name, const pcl::PolygonMesh& mesh, const bool binary_format)` | [`io/src/vtk_lib_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vtk_lib_io.cpp#L201) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `bool pcl::io::savePolygonFileSTL (const std::string &file_name, const pcl::PolygonMesh& mesh, const bool binary_format)` | [`io/src/vtk_lib_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vtk_lib_io.cpp#L224) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `int pcl::io::vtk2mesh (const vtkSmartPointer<vtkPolyData>& poly_data, pcl::TextureMesh& mesh)` | [`io/src/vtk_lib_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vtk_lib_io.cpp#L382) | — | 按 `i < nr_points` 调用 `GetTupleValue`，暂未识别出可省去的独立数值操作或数据重排。 |
| `void pcl::io::saveRangeImagePlanarFilePNG ( const std::string &file_name, const pcl::RangeImagePlanar& range_image)` | [`io/src/vtk_lib_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/vtk_lib_io.cpp#L519) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
