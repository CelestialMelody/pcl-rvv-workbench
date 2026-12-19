# 推荐优化

本组共 65 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 推荐理由 |
| --- | --- | --- | --- |
| [`io::OrganizedPointCloudCompression::encodeRawDisparityMapWithColorImage`](analysis/organized.md#ioorganizedpointcloudcompressionencoderawdisparitymapwithcolorimage) | [`io/include/pcl/compression/impl/organized_pointcloud_compression.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/impl/organized_pointcloud_compression.hpp#L151) | 对零或 0x7FF 视差批量置黑对应三字节 | 无效码比较和掩码写回不依赖编码器。 |
| [`io::OrganizedPointCloudCompression::analyzeOrganizedCloud`](analysis/organized.md#ioorganizedpointcloudcompressionanalyzeorganizedcloud) | [`io/include/pcl/compression/impl/organized_pointcloud_compression.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/impl/organized_pointcloud_compression.hpp#L399) | 成批求最大深度及焦距估计所需的有效项 | 像素遍历中深度判定与极值可成批执行。 |
| [`io::OrganizedConversion::convert(false, PointCloud)`](analysis/organized.md#ioorganizedconversionconvertfalse-pointcloud) | [`io/include/pcl/compression/organized_pointcloud_conversion.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/organized_pointcloud_conversion.h#L93) | 按像素分批互换深度、视差和点坐标 | 内参固定，转换公式和可选颜色搬移可跨点执行。 |
| [`io::OrganizedConversion::convert(false, vector<uint16_t>)`](analysis/organized.md#ioorganizedconversionconvertfalse-vectoruint16_t) | [`io/include/pcl/compression/organized_pointcloud_conversion.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/organized_pointcloud_conversion.h#L137) | 按像素分批互换深度、视差和点坐标 | 内参固定，转换公式和可选颜色搬移可跨点执行。 |
| [`io::OrganizedConversion::convert(false, vector<float>)`](analysis/organized.md#ioorganizedconversionconvertfalse-vectorfloat) | [`io/include/pcl/compression/organized_pointcloud_conversion.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/organized_pointcloud_conversion.h#L204) | 按像素分批互换深度、视差和点坐标 | 内参固定，转换公式和可选颜色搬移可跨点执行。 |
| [`io::OrganizedConversion::convert(true, PointCloud)`](analysis/organized.md#ioorganizedconversionconverttrue-pointcloud) | [`io/include/pcl/compression/organized_pointcloud_conversion.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/organized_pointcloud_conversion.h#L273) | 按像素分批互换深度、视差和点坐标 | 内参固定，转换公式和可选颜色搬移可跨点执行。 |
| [`io::OrganizedConversion::convert(true, vector<uint16_t>)`](analysis/organized.md#ioorganizedconversionconverttrue-vectoruint16_t) | [`io/include/pcl/compression/organized_pointcloud_conversion.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/organized_pointcloud_conversion.h#L356) | 按像素分批互换深度、视差和点坐标 | 内参固定，转换公式和可选颜色搬移可跨点执行。 |
| [`io::OrganizedConversion::convert(true, vector<float>)`](analysis/organized.md#ioorganizedconversionconverttrue-vectorfloat) | [`io/include/pcl/compression/organized_pointcloud_conversion.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/organized_pointcloud_conversion.h#L460) | 按像素分批互换深度、视差和点坐标 | 内参固定，转换公式和可选颜色搬移可跨点执行。 |
| [`io::AverageBuffer::push`](analysis/buffers.md#ioaveragebufferpush) | [`io/include/pcl/io/impl/buffers.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/buffers.hpp#L259) | 同时扣除旧值、加入新值并更新无效数 | 跨帧有状态但各像素独立，计数可用掩码调整。 |
| [`io::LZFDepth16ImageReader::read`](analysis/lzf.md#iolzfdepth16imagereaderread) | [`io/include/pcl/io/impl/lzf_image_io.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/lzf_image_io.hpp#L60) | 对解压后的深度值成批投影 | 像素共享焦距与中心，坐标生成可合并有效性掩码。 |
| [`io::LZFDepth16ImageReader::readOMP`](analysis/lzf.md#iolzfdepth16imagereaderreadomp) | [`io/include/pcl/io/impl/lzf_image_io.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/lzf_image_io.hpp#L125) | 对解压后的深度值成批投影 | 像素共享焦距与中心，坐标生成可合并有效性掩码。 |
| [`io::LZFRGB24ImageReader::read`](analysis/lzf.md#iolzfrgb24imagereaderread) | [`io/include/pcl/io/impl/lzf_image_io.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/lzf_image_io.hpp#L206) | 同步装入多点的三个颜色通道 | 平面或去马赛克缓冲的通道位置固定，适合交错搬移。 |
| [`io::LZFRGB24ImageReader::readOMP`](analysis/lzf.md#iolzfrgb24imagereaderreadomp) | [`io/include/pcl/io/impl/lzf_image_io.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/lzf_image_io.hpp#L255) | 同步装入多点的三个颜色通道 | 平面或去马赛克缓冲的通道位置固定，适合交错搬移。 |
| [`io::LZFYUV422ImageReader::read`](analysis/lzf.md#iolzfyuv422imagereaderread) | [`io/include/pcl/io/impl/lzf_image_io.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/lzf_image_io.hpp#L311) | 一组色度配对两路亮度并行转 RGB | 每对像素共用 U 和 V 的整数乘积。 |
| [`io::LZFYUV422ImageReader::readOMP`](analysis/lzf.md#iolzfyuv422imagereaderreadomp) | [`io/include/pcl/io/impl/lzf_image_io.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/lzf_image_io.hpp#L369) | 一组色度配对两路亮度并行转 RGB | 每对像素共用 U 和 V 的整数乘积。 |
| [`io::LZFBayer8ImageReader::read`](analysis/lzf.md#iolzfbayer8imagereaderread) | [`io/include/pcl/io/impl/lzf_image_io.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/lzf_image_io.hpp#L435) | 同步装入多点的三个颜色通道 | 平面或去马赛克缓冲的通道位置固定，适合交错搬移。 |
| [`io::LZFBayer8ImageReader::readOMP`](analysis/lzf.md#iolzfbayer8imagereaderreadomp) | [`io/include/pcl/io/impl/lzf_image_io.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/lzf_image_io.hpp#L485) | 同步装入多点的三个颜色通道 | 平面或去马赛克缓冲的通道位置固定，适合交错搬移。 |
| [`PCDWriter::writeBinary(cloud)`](analysis/pcd.md#pcdwriterwritebinarycloud) | [`io/include/pcl/io/impl/pcd_io.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/pcd_io.hpp#L110) | 分段读取点字段并紧凑写入映射区 | 写映射区前的字段布局已知，可将去填充和写出合并，保留原头部和行序。 |
| [`PCDWriter::writeBinaryCompressed(file_name, PointCloud)`](analysis/pcd.md#pcdwriterwritebinarycompressedfile_name-pointcloud) | [`io/include/pcl/io/impl/pcd_io.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/pcd_io.hpp#L240) | 压缩前按字段平面批量拆分记录 | 每个字段的目标指针按定长推进，可同步拆出同批点。 |
| [`PCDWriter::writeBinary(cloud, indices)`](analysis/pcd.md#pcdwriterwritebinarycloud-indices) | [`io/include/pcl/io/impl/pcd_io.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/pcd_io.hpp#L609) | 分段读取点字段并紧凑写入映射区 | 写映射区前的字段布局已知，可将去填充和写出合并，保留原头部和行序。 |
| [`io::PointCloudImageExtractor::extract`](analysis/extract.md#iopointcloudimageextractorextract) | [`io/include/pcl/io/impl/point_cloud_image_extractors.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/point_cloud_image_extractors.hpp#L50) | 成批量判断无效 XYZ 并清零对应像素 | 具体提取完成后仍有可选全图后处理。 |
| [`io::PointCloudImageExtractorFromNormalField::extractImpl`](analysis/extract.md#iopointcloudimageextractorfromnormalfieldextractimpl) | [`io/include/pcl/io/impl/point_cloud_image_extractors.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/point_cloud_image_extractors.hpp#L71) | 跨点缩放法向或解包 RGB 写入三通道 | 每个点固定转换为相邻三个字节。 |
| [`io::PointCloudImageExtractorFromRGBField::extractImpl`](analysis/extract.md#iopointcloudimageextractorfromrgbfieldextractimpl) | [`io/include/pcl/io/impl/point_cloud_image_extractors.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/point_cloud_image_extractors.hpp#L107) | 跨点缩放法向或解包 RGB 写入三通道 | 每个点固定转换为相邻三个字节。 |
| [`io::PointCloudImageExtractorFromLabelField::extractImpl`](analysis/extract.md#iopointcloudimageextractorfromlabelfieldextractimpl) | [`io/include/pcl/io/impl/point_cloud_image_extractors.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/point_cloud_image_extractors.hpp#L139) | 并行取标签并生成像素码 | 固定映射路径可以跨标签读取或窄化。 |
| [`io::PointCloudImageExtractorWithScaling::extractImpl`](analysis/extract.md#iopointcloudimageextractorwithscalingextractimpl) | [`io/include/pcl/io/impl/point_cloud_image_extractors.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/point_cloud_image_extractors.hpp#L244) | 批量确定数值范围并缩放输出 | 自动缩放先扫极值再映射，固定比例只需第二步。 |
| [`openni_wrapper::ShiftToDepthConverter::generateLookupTable（OpenNI2）`](analysis/devices.md#openni_wrappershifttodepthconvertergeneratelookuptableopenni2) | [`io/include/pcl/io/openni2/openni_shift_to_depth_conversion.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2/openni_shift_to_depth_conversion.h#L60) | 按连续偏移编号并行生成深度查找表 | 可选设备启用且拿到参数或帧后，批中各输出独立，设备调用和帧生命周期不变。 |
| [`openni_wrapper::ShiftToDepthConverter::generateLookupTable（OpenNI）`](analysis/devices.md#openni_wrappershifttodepthconvertergeneratelookuptableopenni) | [`io/include/pcl/io/openni_camera/openni_shift_to_depth_conversion.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_shift_to_depth_conversion.h#L64) | 按连续偏移编号并行生成深度查找表 | 可选设备启用且拿到参数或帧后，批中各输出独立，设备调用和帧生命周期不变。 |
| [`io::DeBayer::debayerBilinear`](analysis/bayer.md#iodebayerdebayerbilinear) | [`io/src/debayer.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/debayer.cpp#L47) | 多组像素同步插值并重排通道 | 重复颜色相位对应固定邻点，差值比较和平均可合批。 |
| [`io::DeBayer::debayerEdgeAware`](analysis/bayer.md#iodebayerdebayeredgeaware) | [`io/src/debayer.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/debayer.cpp#L415) | 多组像素同步插值并重排通道 | 重复颜色相位对应固定邻点，差值比较和平均可合批。 |
| [`io::DeBayer::debayerEdgeAwareWeighted`](analysis/bayer.md#iodebayerdebayeredgeawareweighted) | [`io/src/debayer.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/debayer.cpp#L801) | 多组像素同步插值并重排通道 | 重复颜色相位对应固定邻点，差值比较和平均可合批。 |
| [`DinastGrabber::getXYZIPointCloud`](analysis/devices.md#dinastgrabbergetxyzipointcloud) | [`io/src/dinast_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/dinast_grabber.cpp#L290) | 并行换算一帧原始数值到点坐标 | 可选设备启用且拿到参数或帧后，批中各输出独立，设备调用和帧生命周期不变。 |
| [`EnsensoGrabber::grabSingleCloud`](analysis/devices.md#ensensograbbergrabsinglecloud) | [`io/src/ensenso_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L297) | 并行换算一帧原始数值到点坐标 | 可选设备启用且拿到参数或帧后，批中各输出独立，设备调用和帧生命周期不变。 |
| [`io::DepthImage::fillDepthImageRaw`](analysis/pixels.md#iodepthimagefilldepthimageraw) | [`io/src/image_depth.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_depth.cpp#L155) | 按采样步长批量抽取像素或 RGB 组 | 缩小图像时存在等距取样，可直接生成目标行。 |
| [`io::DepthImage::fillDepthImage`](analysis/pixels.md#iodepthimagefilldepthimage) | [`io/src/image_depth.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_depth.cpp#L209) | 成批识别深度无效码并计算深度或视差 | 相机常数在一次调用内共享，掩码可屏蔽异常除法。 |
| [`io::DepthImage::fillDisparityImage`](analysis/pixels.md#iodepthimagefilldisparityimage) | [`io/src/image_depth.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_depth.cpp#L256) | 成批识别深度无效码并计算深度或视差 | 相机常数在一次调用内共享，掩码可屏蔽异常除法。 |
| [`io::IRImage::fillRaw`](analysis/pixels.md#ioirimagefillraw) | [`io/src/image_ir.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_ir.cpp#L114) | 按采样步长批量抽取像素或 RGB 组 | 缩小图像时存在等距取样，可直接生成目标行。 |
| [`io::ImageRGB24::fillGrayscale`](analysis/pixels.md#ioimagergb24fillgrayscale) | [`io/src/image_rgb24.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_rgb24.cpp#L67) | 拆分三通道并并行加权灰度 | 每个灰度值取同一 RGB 组的三个字节。 |
| [`io::ImageRGB24::fillRGB`](analysis/pixels.md#ioimagergb24fillrgb) | [`io/src/image_rgb24.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_rgb24.cpp#L103) | 按采样步长批量抽取像素或 RGB 组 | 缩小图像时存在等距取样，可直接生成目标行。 |
| [`io::ImageYUV422::fillRGB`](analysis/pixels.md#ioimageyuv422fillrgb) | [`io/src/image_yuv422.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_yuv422.cpp#L66) | 跨像素对抽取亮度或按共享色度转换颜色 | YUV422 周期固定，能交错加载并复用色度乘积。 |
| [`io::ImageYUV422::fillGrayscale`](analysis/pixels.md#ioimageyuv422fillgrayscale) | [`io/src/image_yuv422.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_yuv422.cpp#L129) | 跨像素对抽取亮度或按共享色度转换颜色 | YUV422 周期固定，能交错加载并复用色度乘积。 |
| [`io::LZFRGB24ImageWriter::write`](analysis/lzf.md#iolzfrgb24imagewriterwrite) | [`io/src/lzf_image_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/lzf_image_io.cpp#L224) | 按像素组拆分交错通道到压缩前平面 | 压缩前每组数据走相同的固定偏移重排。 |
| [`io::LZFYUV422ImageWriter::write`](analysis/lzf.md#iolzfyuv422imagewriterwrite) | [`io/src/lzf_image_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/lzf_image_io.cpp#L283) | 按像素组拆分交错通道到压缩前平面 | 压缩前每组数据走相同的固定偏移重排。 |
| [`ONIGrabber::convertToXYZPointCloud`](analysis/devices.md#onigrabberconverttoxyzpointcloud) | [`io/src/oni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/oni_grabber.cpp#L335) | 对多列深度同步反投影并装配点属性 | 同一帧使用固定内参，可按像素广播和掩码写入。 |
| [`ONIGrabber::convertToXYZRGBPointCloud`](analysis/devices.md#onigrabberconverttoxyzrgbpointcloud) | [`io/src/oni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/oni_grabber.cpp#L399) | 对多列深度同步反投影并装配点属性 | 同一帧使用固定内参，可按像素广播和掩码写入。 |
| [`ONIGrabber::convertToXYZRGBAPointCloud`](analysis/devices.md#onigrabberconverttoxyzrgbapointcloud) | [`io/src/oni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/oni_grabber.cpp#L483) | 对多列深度同步反投影并装配点属性 | 同一帧使用固定内参，可按像素广播和掩码写入。 |
| [`ONIGrabber::convertToXYZIPointCloud`](analysis/devices.md#onigrabberconverttoxyzipointcloud) | [`io/src/oni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/oni_grabber.cpp#L567) | 对多列深度同步反投影并装配点属性 | 同一帧使用固定内参，可按像素广播和掩码写入。 |
| [`io::OpenNI2Grabber::convertToXYZPointCloud`](analysis/devices.md#ioopenni2grabberconverttoxyzpointcloud) | [`io/src/openni2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L491) | 对多列深度同步反投影并装配点属性 | 同一帧使用固定内参，可按像素广播和掩码写入。 |
| [`io::OpenNI2Grabber::convertToXYZRGBPointCloud`](analysis/devices.md#ioopenni2grabberconverttoxyzrgbpointcloud) | [`io/src/openni2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L569) | 对多列深度同步反投影并装配点属性 | 同一帧使用固定内参，可按像素广播和掩码写入。 |
| [`io::OpenNI2Grabber::convertToXYZIPointCloud`](analysis/devices.md#ioopenni2grabberconverttoxyzipointcloud) | [`io/src/openni2_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L696) | 对多列深度同步反投影并装配点属性 | 同一帧使用固定内参，可按像素广播和掩码写入。 |
| [`openni_wrapper::DepthImage::fillDepthImageRaw`](analysis/pixels.md#openni_wrapperdepthimagefilldepthimageraw) | [`io/src/openni_camera/openni_depth_image.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_depth_image.cpp#L47) | 按采样步长批量抽取像素或 RGB 组 | 缩小图像时存在等距取样，可直接生成目标行。 |
| [`openni_wrapper::DepthImage::fillDepthImage`](analysis/pixels.md#openni_wrapperdepthimagefilldepthimage) | [`io/src/openni_camera/openni_depth_image.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_depth_image.cpp#L100) | 成批识别深度无效码并计算深度或视差 | 相机常数在一次调用内共享，掩码可屏蔽异常除法。 |
| [`openni_wrapper::DepthImage::fillDisparityImage`](analysis/pixels.md#openni_wrapperdepthimagefilldisparityimage) | [`io/src/openni_camera/openni_depth_image.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_depth_image.cpp#L146) | 成批识别深度无效码并计算深度或视差 | 相机常数在一次调用内共享，掩码可屏蔽异常除法。 |
| [`openni_wrapper::ImageBayerGRBG::fillGrayscale`](analysis/bayer.md#openni_wrapperimagebayergrbgfillgrayscale) | [`io/src/openni_camera/openni_image_bayer_grbg.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_image_bayer_grbg.cpp#L70) | 多组像素同步插值并重排通道 | 重复颜色相位对应固定邻点，差值比较和平均可合批。 |
| [`openni_wrapper::ImageBayerGRBG::fillRGB`](analysis/bayer.md#openni_wrapperimagebayergrbgfillrgb) | [`io/src/openni_camera/openni_image_bayer_grbg.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_image_bayer_grbg.cpp#L297) | 多组像素同步插值并重排通道 | 重复颜色相位对应固定邻点，差值比较和平均可合批。 |
| [`openni_wrapper::ImageRGB24::fillGrayscale`](analysis/pixels.md#openni_wrapperimagergb24fillgrayscale) | [`io/src/openni_camera/openni_image_rgb24.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_image_rgb24.cpp#L16) | 拆分三通道并并行加权灰度 | 每个灰度值取同一 RGB 组的三个字节。 |
| [`openni_wrapper::ImageRGB24::fillRGB`](analysis/pixels.md#openni_wrapperimagergb24fillrgb) | [`io/src/openni_camera/openni_image_rgb24.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_image_rgb24.cpp#L50) | 按采样步长批量抽取像素或 RGB 组 | 缩小图像时存在等距取样，可直接生成目标行。 |
| [`openni_wrapper::ImageYUV422::fillRGB`](analysis/pixels.md#openni_wrapperimageyuv422fillrgb) | [`io/src/openni_camera/openni_image_yuv_422.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_image_yuv_422.cpp#L62) | 跨像素对抽取亮度或按共享色度转换颜色 | YUV422 周期固定，能交错加载并复用色度乘积。 |
| [`openni_wrapper::ImageYUV422::fillGrayscale`](analysis/pixels.md#openni_wrapperimageyuv422fillgrayscale) | [`io/src/openni_camera/openni_image_yuv_422.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_image_yuv_422.cpp#L123) | 跨像素对抽取亮度或按共享色度转换颜色 | YUV422 周期固定，能交错加载并复用色度乘积。 |
| [`openni_wrapper::IRImage::fillRaw`](analysis/pixels.md#openni_wrapperirimagefillraw) | [`io/src/openni_camera/openni_ir_image.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_ir_image.cpp#L45) | 按采样步长批量抽取像素或 RGB 组 | 缩小图像时存在等距取样，可直接生成目标行。 |
| [`OpenNIGrabber::convertToXYZPointCloud`](analysis/devices.md#opennigrabberconverttoxyzpointcloud) | [`io/src/openni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L515) | 对多列深度同步反投影并装配点属性 | 同一帧使用固定内参，可按像素广播和掩码写入。 |
| [`OpenNIGrabber::convertToXYZRGBPointCloud`](analysis/devices.md#opennigrabberconverttoxyzrgbpointcloud) | [`io/src/openni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L588) | 对多列深度同步反投影并装配点属性 | 同一帧使用固定内参，可按像素广播和掩码写入。 |
| [`OpenNIGrabber::convertToXYZIPointCloud`](analysis/devices.md#opennigrabberconverttoxyzipointcloud) | [`io/src/openni_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L704) | 对多列深度同步反投影并装配点属性 | 同一帧使用固定内参，可按像素广播和掩码写入。 |
| [`PCDReader::readBodyBinary`](analysis/pcd.md#pcdreaderreadbodybinary) | [`io/src/pcd_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_io.cpp#L560) | 批量重组解压后的字段并验证浮点有效性 | 压缩分支存在平面到记录转换，汇合后还有密度检查。 |
| [`PCDWriter::writeBinaryCompressed(ostream, PCLPointCloud2)`](analysis/pcd.md#pcdwriterwritebinarycompressedostream-pclpointcloud2) | [`io/src/pcd_io.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_io.cpp#L1360) | 压缩前按字段平面批量拆分记录 | 每个字段的目标指针按定长推进，可同步拆出同批点。 |
| [`TimGrabber::toPointClouds`](analysis/devices.md#timgrabbertopointclouds) | [`io/src/tim_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/tim_grabber.cpp#L160) | 并行换算一帧原始数值到点坐标 | 可选设备启用且拿到参数或帧后，批中各输出独立，设备调用和帧生命周期不变。 |

## 定义归属

### `io::OrganizedPointCloudCompression::encodeRawDisparityMapWithColorImage`

`io/include/pcl/compression/impl/organized_pointcloud_compression.hpp`

- 代表函数　[`template<typename PointT> void pcl::io::OrganizedPointCloudCompression<PointT>::encodeRawDisparityMapWithColorImage ( std::vector<std::uint16_t>& disparityMap_arg, std::vector<std::uint8_t>& colorImage_arg, std::uint32_t width_arg, std::uint32_t height_arg, std::ostream& compressedDataOut_arg, bool doColorEncoding, bool convertToMono, bool bShowStatistics_arg, int pngLevel_arg, float focalLength_arg, float disparityShift_arg, float disparityScale_arg)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/impl/organized_pointcloud_compression.hpp#L151)

### `io::OrganizedPointCloudCompression::analyzeOrganizedCloud`

`io/include/pcl/compression/impl/organized_pointcloud_compression.hpp`

- 代表函数　[`template<typename PointT> void pcl::io::OrganizedPointCloudCompression<PointT>::analyzeOrganizedCloud (PointCloudConstPtr cloud_arg, float& maxDepth_arg, float& focalLength_arg) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/impl/organized_pointcloud_compression.hpp#L399)

### `io::OrganizedConversion::convert(false, PointCloud)`

`io/include/pcl/compression/organized_pointcloud_conversion.h`

- 代表函数　[`static void pcl::io::OrganizedConversion<PointT, false>::convert(const pcl::PointCloud<PointT>& cloud_arg, float focalLength_arg, float disparityShift_arg, float disparityScale_arg, bool , typename std::vector<std::uint16_t>& disparityData_arg, typename std::vector<std::uint8_t>&)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/organized_pointcloud_conversion.h#L93)

### `io::OrganizedConversion::convert(false, vector<uint16_t>)`

`io/include/pcl/compression/organized_pointcloud_conversion.h`

- 代表函数　[`static void pcl::io::OrganizedConversion<PointT, false>::convert(typename std::vector<std::uint16_t>& disparityData_arg, typename std::vector<std::uint8_t>&, bool, std::size_t width_arg, std::size_t height_arg, float focalLength_arg, float disparityShift_arg, float disparityScale_arg, pcl::PointCloud<PointT>& cloud_arg)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/organized_pointcloud_conversion.h#L137)

### `io::OrganizedConversion::convert(false, vector<float>)`

`io/include/pcl/compression/organized_pointcloud_conversion.h`

- 代表函数　[`static void pcl::io::OrganizedConversion<PointT, false>::convert(typename std::vector<float>& depthData_arg, typename std::vector<std::uint8_t>&, bool, std::size_t width_arg, std::size_t height_arg, float focalLength_arg, pcl::PointCloud<PointT>& cloud_arg)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/organized_pointcloud_conversion.h#L204)

### `io::OrganizedConversion::convert(true, PointCloud)`

`io/include/pcl/compression/organized_pointcloud_conversion.h`

- 代表函数　[`static void pcl::io::OrganizedConversion<PointT, true>::convert(const pcl::PointCloud<PointT>& cloud_arg, float focalLength_arg, float disparityShift_arg, float disparityScale_arg, bool convertToMono, typename std::vector<std::uint16_t>& disparityData_arg, typename std::vector<std::uint8_t>& rgbData_arg)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/organized_pointcloud_conversion.h#L273)

### `io::OrganizedConversion::convert(true, vector<uint16_t>)`

`io/include/pcl/compression/organized_pointcloud_conversion.h`

- 代表函数　[`static void pcl::io::OrganizedConversion<PointT, true>::convert(typename std::vector<std::uint16_t>& disparityData_arg, typename std::vector<std::uint8_t>& rgbData_arg, bool monoImage_arg, std::size_t width_arg, std::size_t height_arg, float focalLength_arg, float disparityShift_arg, float disparityScale_arg, pcl::PointCloud<PointT>& cloud_arg)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/organized_pointcloud_conversion.h#L356)

### `io::OrganizedConversion::convert(true, vector<float>)`

`io/include/pcl/compression/organized_pointcloud_conversion.h`

- 代表函数　[`static void pcl::io::OrganizedConversion<PointT, true>::convert(typename std::vector<float>& depthData_arg, typename std::vector<std::uint8_t>& rgbData_arg, bool monoImage_arg, std::size_t width_arg, std::size_t height_arg, float focalLength_arg, pcl::PointCloud<PointT>& cloud_arg)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/compression/organized_pointcloud_conversion.h#L460)

### `io::AverageBuffer::push`

`io/include/pcl/io/impl/buffers.hpp`

- 代表函数　[`template <typename T> void pcl::io::AverageBuffer<T>::push (std::vector<T>& data)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/buffers.hpp#L259)

### `io::LZFDepth16ImageReader::read`

`io/include/pcl/io/impl/lzf_image_io.hpp`

- 代表函数　[`template <typename PointT> bool pcl::io::LZFDepth16ImageReader::read ( const std::string &filename, pcl::PointCloud<PointT> &cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/lzf_image_io.hpp#L60)

### `io::LZFDepth16ImageReader::readOMP`

`io/include/pcl/io/impl/lzf_image_io.hpp`

- 代表函数　[`template <typename PointT> bool pcl::io::LZFDepth16ImageReader::readOMP (const std::string &filename, pcl::PointCloud<PointT> &cloud, unsigned int num_threads)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/lzf_image_io.hpp#L125)

### `io::LZFRGB24ImageReader::read`

`io/include/pcl/io/impl/lzf_image_io.hpp`

- 代表函数　[`template <typename PointT> bool pcl::io::LZFRGB24ImageReader::read ( const std::string &filename, pcl::PointCloud<PointT> &cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/lzf_image_io.hpp#L206)

### `io::LZFRGB24ImageReader::readOMP`

`io/include/pcl/io/impl/lzf_image_io.hpp`

- 代表函数　[`template <typename PointT> bool pcl::io::LZFRGB24ImageReader::readOMP ( const std::string &filename, pcl::PointCloud<PointT> &cloud, unsigned int num_threads)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/lzf_image_io.hpp#L255)

### `io::LZFYUV422ImageReader::read`

`io/include/pcl/io/impl/lzf_image_io.hpp`

- 代表函数　[`template <typename PointT> bool pcl::io::LZFYUV422ImageReader::read ( const std::string &filename, pcl::PointCloud<PointT> &cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/lzf_image_io.hpp#L311)

### `io::LZFYUV422ImageReader::readOMP`

`io/include/pcl/io/impl/lzf_image_io.hpp`

- 代表函数　[`template <typename PointT> bool pcl::io::LZFYUV422ImageReader::readOMP ( const std::string &filename, pcl::PointCloud<PointT> &cloud, unsigned int num_threads)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/lzf_image_io.hpp#L369)

### `io::LZFBayer8ImageReader::read`

`io/include/pcl/io/impl/lzf_image_io.hpp`

- 代表函数　[`template <typename PointT> bool pcl::io::LZFBayer8ImageReader::read ( const std::string &filename, pcl::PointCloud<PointT> &cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/lzf_image_io.hpp#L435)

### `io::LZFBayer8ImageReader::readOMP`

`io/include/pcl/io/impl/lzf_image_io.hpp`

- 代表函数　[`template <typename PointT> bool pcl::io::LZFBayer8ImageReader::readOMP ( const std::string &filename, pcl::PointCloud<PointT> &cloud, unsigned int num_threads)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/lzf_image_io.hpp#L485)

### `PCDWriter::writeBinary(cloud)`

`io/include/pcl/io/impl/pcd_io.hpp`

- 代表函数　[`template <typename PointT> int pcl::PCDWriter::writeBinary (const std::string &file_name, const pcl::PointCloud<PointT> &cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/pcd_io.hpp#L110)

### `PCDWriter::writeBinaryCompressed(file_name, PointCloud)`

`io/include/pcl/io/impl/pcd_io.hpp`

- 代表函数　[`template <typename PointT> int pcl::PCDWriter::writeBinaryCompressed (const std::string &file_name, const pcl::PointCloud<PointT> &cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/pcd_io.hpp#L240)

### `PCDWriter::writeBinary(cloud, indices)`

`io/include/pcl/io/impl/pcd_io.hpp`

- 代表函数　[`template <typename PointT> int pcl::PCDWriter::writeBinary (const std::string &file_name, const pcl::PointCloud<PointT> &cloud, const pcl::Indices &indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/pcd_io.hpp#L609)

### `io::PointCloudImageExtractor::extract`

`io/include/pcl/io/impl/point_cloud_image_extractors.hpp`

- 代表函数　[`template <typename PointT> bool pcl::io::PointCloudImageExtractor<PointT>::extract (const PointCloud& cloud, pcl::PCLImage& img) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/point_cloud_image_extractors.hpp#L50)

### `io::PointCloudImageExtractorFromNormalField::extractImpl`

`io/include/pcl/io/impl/point_cloud_image_extractors.hpp`

- 代表函数　[`template <typename PointT> bool pcl::io::PointCloudImageExtractorFromNormalField<PointT>::extractImpl (const PointCloud& cloud, pcl::PCLImage& img) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/point_cloud_image_extractors.hpp#L71)

### `io::PointCloudImageExtractorFromRGBField::extractImpl`

`io/include/pcl/io/impl/point_cloud_image_extractors.hpp`

- 代表函数　[`template <typename PointT> bool pcl::io::PointCloudImageExtractorFromRGBField<PointT>::extractImpl (const PointCloud& cloud, pcl::PCLImage& img) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/point_cloud_image_extractors.hpp#L107)

### `io::PointCloudImageExtractorFromLabelField::extractImpl`

`io/include/pcl/io/impl/point_cloud_image_extractors.hpp`

- 代表函数　[`template <typename PointT> bool pcl::io::PointCloudImageExtractorFromLabelField<PointT>::extractImpl (const PointCloud& cloud, pcl::PCLImage& img) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/point_cloud_image_extractors.hpp#L139)

### `io::PointCloudImageExtractorWithScaling::extractImpl`

`io/include/pcl/io/impl/point_cloud_image_extractors.hpp`

- 代表函数　[`template <typename PointT> bool pcl::io::PointCloudImageExtractorWithScaling<PointT>::extractImpl (const PointCloud& cloud, pcl::PCLImage& img) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/point_cloud_image_extractors.hpp#L244)

### `openni_wrapper::ShiftToDepthConverter::generateLookupTable（OpenNI2）`

`io/include/pcl/io/openni2/openni_shift_to_depth_conversion.h`

- 代表函数　[`void openni_wrapper::ShiftToDepthConverter::generateLookupTable ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni2/openni_shift_to_depth_conversion.h#L60)

### `openni_wrapper::ShiftToDepthConverter::generateLookupTable（OpenNI）`

`io/include/pcl/io/openni_camera/openni_shift_to_depth_conversion.h`

- 代表函数　[`void openni_wrapper::ShiftToDepthConverter::generateLookupTable ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/openni_camera/openni_shift_to_depth_conversion.h#L64)

### `io::DeBayer::debayerBilinear`

`io/src/debayer.cpp`

- 代表函数　[`void pcl::io::DeBayer::debayerBilinear ( const unsigned char *bayer_pixel, unsigned char *rgb_buffer, unsigned width, unsigned height, int bayer_line_step, int bayer_line_step2, unsigned rgb_line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/debayer.cpp#L47)

### `io::DeBayer::debayerEdgeAware`

`io/src/debayer.cpp`

- 代表函数　[`void pcl::io::DeBayer::debayerEdgeAware ( const unsigned char *bayer_pixel, unsigned char *rgb_buffer, unsigned width, unsigned height, int bayer_line_step, int bayer_line_step2, unsigned rgb_line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/debayer.cpp#L415)

### `io::DeBayer::debayerEdgeAwareWeighted`

`io/src/debayer.cpp`

- 代表函数　[`void pcl::io::DeBayer::debayerEdgeAwareWeighted ( const unsigned char *bayer_pixel, unsigned char *rgb_buffer, unsigned width, unsigned height, int bayer_line_step, int bayer_line_step2, unsigned rgb_line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/debayer.cpp#L801)

### `DinastGrabber::getXYZIPointCloud`

`io/src/dinast_grabber.cpp`

- 代表函数　[`pcl::PointCloud<pcl::PointXYZI>::Ptr pcl::DinastGrabber::getXYZIPointCloud ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/dinast_grabber.cpp#L290)

### `EnsensoGrabber::grabSingleCloud`

`io/src/ensenso_grabber.cpp`

- 代表函数　[`bool pcl::EnsensoGrabber::grabSingleCloud (pcl::PointCloud<pcl::PointXYZ> &cloud) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/ensenso_grabber.cpp#L297)

### `io::DepthImage::fillDepthImageRaw`

`io/src/image_depth.cpp`

- 代表函数　[`void pcl::io::DepthImage::fillDepthImageRaw (unsigned width, unsigned height, unsigned short* depth_buffer, unsigned line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_depth.cpp#L155)

### `io::DepthImage::fillDepthImage`

`io/src/image_depth.cpp`

- 代表函数　[`void pcl::io::DepthImage::fillDepthImage (unsigned width, unsigned height, float* depth_buffer, unsigned line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_depth.cpp#L209)

### `io::DepthImage::fillDisparityImage`

`io/src/image_depth.cpp`

- 代表函数　[`void pcl::io::DepthImage::fillDisparityImage (unsigned width, unsigned height, float* disparity_buffer, unsigned line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_depth.cpp#L256)

### `io::IRImage::fillRaw`

`io/src/image_ir.cpp`

- 代表函数　[`void pcl::io::IRImage::fillRaw (unsigned width, unsigned height, unsigned short* ir_buffer, unsigned line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_ir.cpp#L114)

### `io::ImageRGB24::fillGrayscale`

`io/src/image_rgb24.cpp`

- 代表函数　[`void pcl::io::ImageRGB24::fillGrayscale (unsigned width, unsigned height, unsigned char* gray_buffer, unsigned gray_line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_rgb24.cpp#L67)

### `io::ImageRGB24::fillRGB`

`io/src/image_rgb24.cpp`

- 代表函数　[`void pcl::io::ImageRGB24::fillRGB (unsigned width, unsigned height, unsigned char* rgb_buffer, unsigned rgb_line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_rgb24.cpp#L103)

### `io::ImageYUV422::fillRGB`

`io/src/image_yuv422.cpp`

- 代表函数　[`void pcl::io::ImageYUV422::fillRGB (unsigned width, unsigned height, unsigned char* rgb_buffer, unsigned rgb_line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_yuv422.cpp#L66)

### `io::ImageYUV422::fillGrayscale`

`io/src/image_yuv422.cpp`

- 代表函数　[`void pcl::io::ImageYUV422::fillGrayscale (unsigned width, unsigned height, unsigned char* gray_buffer, unsigned gray_line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/image_yuv422.cpp#L129)

### `io::LZFRGB24ImageWriter::write`

`io/src/lzf_image_io.cpp`

- 代表函数　[`bool pcl::io::LZFRGB24ImageWriter::write (const char *data, std::uint32_t width, std::uint32_t height, const std::string &filename)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/lzf_image_io.cpp#L224)

### `io::LZFYUV422ImageWriter::write`

`io/src/lzf_image_io.cpp`

- 代表函数　[`bool pcl::io::LZFYUV422ImageWriter::write (const char *data, std::uint32_t width, std::uint32_t height, const std::string &filename)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/lzf_image_io.cpp#L283)

### `ONIGrabber::convertToXYZPointCloud`

`io/src/oni_grabber.cpp`

- 代表函数　[`pcl::PointCloud<pcl::PointXYZ>::Ptr pcl::ONIGrabber::convertToXYZPointCloud(const openni_wrapper::DepthImage::Ptr& depth_image) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/oni_grabber.cpp#L335)

### `ONIGrabber::convertToXYZRGBPointCloud`

`io/src/oni_grabber.cpp`

- 代表函数　[`pcl::PointCloud<pcl::PointXYZRGB>::Ptr pcl::ONIGrabber::convertToXYZRGBPointCloud ( const openni_wrapper::Image::Ptr &image, const openni_wrapper::DepthImage::Ptr &depth_image) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/oni_grabber.cpp#L399)

### `ONIGrabber::convertToXYZRGBAPointCloud`

`io/src/oni_grabber.cpp`

- 代表函数　[`pcl::PointCloud<pcl::PointXYZRGBA>::Ptr pcl::ONIGrabber::convertToXYZRGBAPointCloud ( const openni_wrapper::Image::Ptr &image, const openni_wrapper::DepthImage::Ptr &depth_image) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/oni_grabber.cpp#L483)

### `ONIGrabber::convertToXYZIPointCloud`

`io/src/oni_grabber.cpp`

- 代表函数　[`pcl::PointCloud<pcl::PointXYZI>::Ptr pcl::ONIGrabber::convertToXYZIPointCloud(const openni_wrapper::IRImage::Ptr &ir_image, const openni_wrapper::DepthImage::Ptr &depth_image) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/oni_grabber.cpp#L567)

### `io::OpenNI2Grabber::convertToXYZPointCloud`

`io/src/openni2_grabber.cpp`

- 代表函数　[`pcl::PointCloud<pcl::PointXYZ>::Ptr pcl::io::OpenNI2Grabber::convertToXYZPointCloud (const DepthImage::Ptr& depth_image)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L491)

### `io::OpenNI2Grabber::convertToXYZRGBPointCloud`

`io/src/openni2_grabber.cpp`

- 代表函数　[`template <typename PointT> typename pcl::PointCloud<PointT>::Ptr pcl::io::OpenNI2Grabber::convertToXYZRGBPointCloud (const Image::Ptr &image, const DepthImage::Ptr &depth_image)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L569)

### `io::OpenNI2Grabber::convertToXYZIPointCloud`

`io/src/openni2_grabber.cpp`

- 代表函数　[`pcl::PointCloud<pcl::PointXYZI>::Ptr pcl::io::OpenNI2Grabber::convertToXYZIPointCloud (const IRImage::Ptr &ir_image, const DepthImage::Ptr &depth_image)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni2_grabber.cpp#L696)

### `openni_wrapper::DepthImage::fillDepthImageRaw`

`io/src/openni_camera/openni_depth_image.cpp`

- 代表函数　[`void openni_wrapper::DepthImage::fillDepthImageRaw (unsigned width, unsigned height, unsigned short* depth_buffer, unsigned line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_depth_image.cpp#L47)

### `openni_wrapper::DepthImage::fillDepthImage`

`io/src/openni_camera/openni_depth_image.cpp`

- 代表函数　[`void openni_wrapper::DepthImage::fillDepthImage (unsigned width, unsigned height, float* depth_buffer, unsigned line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_depth_image.cpp#L100)

### `openni_wrapper::DepthImage::fillDisparityImage`

`io/src/openni_camera/openni_depth_image.cpp`

- 代表函数　[`void openni_wrapper::DepthImage::fillDisparityImage (unsigned width, unsigned height, float* disparity_buffer, unsigned line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_depth_image.cpp#L146)

### `openni_wrapper::ImageBayerGRBG::fillGrayscale`

`io/src/openni_camera/openni_image_bayer_grbg.cpp`

- 代表函数　[`void openni_wrapper::ImageBayerGRBG::fillGrayscale ( unsigned width, unsigned height, unsigned char* gray_buffer, unsigned gray_line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_image_bayer_grbg.cpp#L70)

### `openni_wrapper::ImageBayerGRBG::fillRGB`

`io/src/openni_camera/openni_image_bayer_grbg.cpp`

- 代表函数　[`void openni_wrapper::ImageBayerGRBG::fillRGB ( unsigned width, unsigned height, unsigned char* rgb_buffer, unsigned rgb_line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_image_bayer_grbg.cpp#L297)

### `openni_wrapper::ImageRGB24::fillGrayscale`

`io/src/openni_camera/openni_image_rgb24.cpp`

- 代表函数　[`void openni_wrapper::ImageRGB24::fillGrayscale (unsigned width, unsigned height, unsigned char* gray_buffer, unsigned gray_line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_image_rgb24.cpp#L16)

### `openni_wrapper::ImageRGB24::fillRGB`

`io/src/openni_camera/openni_image_rgb24.cpp`

- 代表函数　[`void openni_wrapper::ImageRGB24::fillRGB (unsigned width, unsigned height, unsigned char* rgb_buffer, unsigned rgb_line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_image_rgb24.cpp#L50)

### `openni_wrapper::ImageYUV422::fillRGB`

`io/src/openni_camera/openni_image_yuv_422.cpp`

- 代表函数　[`void openni_wrapper::ImageYUV422::fillRGB (unsigned width, unsigned height, unsigned char* rgb_buffer, unsigned rgb_line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_image_yuv_422.cpp#L62)

### `openni_wrapper::ImageYUV422::fillGrayscale`

`io/src/openni_camera/openni_image_yuv_422.cpp`

- 代表函数　[`void openni_wrapper::ImageYUV422::fillGrayscale (unsigned width, unsigned height, unsigned char* gray_buffer, unsigned gray_line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_image_yuv_422.cpp#L123)

### `openni_wrapper::IRImage::fillRaw`

`io/src/openni_camera/openni_ir_image.cpp`

- 代表函数　[`void openni_wrapper::IRImage::fillRaw (unsigned width, unsigned height, unsigned short* ir_buffer, unsigned line_step) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_camera/openni_ir_image.cpp#L45)

### `OpenNIGrabber::convertToXYZPointCloud`

`io/src/openni_grabber.cpp`

- 代表函数　[`pcl::PointCloud<pcl::PointXYZ>::Ptr pcl::OpenNIGrabber::convertToXYZPointCloud (const openni_wrapper::DepthImage::Ptr& depth_image) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L515)

### `OpenNIGrabber::convertToXYZRGBPointCloud`

`io/src/openni_grabber.cpp`

- 代表函数　[`template <typename PointT> typename pcl::PointCloud<PointT>::Ptr pcl::OpenNIGrabber::convertToXYZRGBPointCloud (const openni_wrapper::Image::Ptr &image, const openni_wrapper::DepthImage::Ptr &depth_image) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L588)

### `OpenNIGrabber::convertToXYZIPointCloud`

`io/src/openni_grabber.cpp`

- 代表函数　[`pcl::PointCloud<pcl::PointXYZI>::Ptr pcl::OpenNIGrabber::convertToXYZIPointCloud (const openni_wrapper::IRImage::Ptr &ir_image, const openni_wrapper::DepthImage::Ptr &depth_image) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/openni_grabber.cpp#L704)

### `PCDReader::readBodyBinary`

`io/src/pcd_io.cpp`

- 代表函数　[`int pcl::PCDReader::readBodyBinary (const unsigned char *map, pcl::PCLPointCloud2 &cloud, int , bool compressed, unsigned int data_idx)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_io.cpp#L560)

### `PCDWriter::writeBinaryCompressed(ostream, PCLPointCloud2)`

`io/src/pcd_io.cpp`

- 代表函数　[`int pcl::PCDWriter::writeBinaryCompressed (std::ostream &os, const pcl::PCLPointCloud2 &cloud, const Eigen::Vector4f &origin, const Eigen::Quaternionf &orientation)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/pcd_io.cpp#L1360)

### `TimGrabber::toPointClouds`

`io/src/tim_grabber.cpp`

- 代表函数　[`void pcl::TimGrabber::toPointClouds ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/tim_grabber.cpp#L160)
