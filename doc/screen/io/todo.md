# RVV 优化待办

[模块总览](report.md) · [推荐清单](recommended.md)

先核实共用计算，再按验证难度安排独立入口，同一行覆盖分析节的全部推荐角度。

| 顺序 | 代表函数 | 排序依据与依赖 | 状态 | 完成说明 |
| --- | --- | --- | --- | --- |
| 1 | [`io::OrganizedConversion::convert(false, PointCloud)`](analysis/organized.md#ioorganizedconversionconvertfalse-pointcloud) | 可独立检查按像素分批互换深度、视差和点坐标 | 待安排 |  |
| 2 | [`io::OrganizedConversion::convert(false, vector<uint16_t>)`](analysis/organized.md#ioorganizedconversionconvertfalse-vectoruint16_t) | 可独立检查按像素分批互换深度、视差和点坐标 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 3 | [`io::OrganizedConversion::convert(false, vector<float>)`](analysis/organized.md#ioorganizedconversionconvertfalse-vectorfloat) | 可独立检查按像素分批互换深度、视差和点坐标 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 4 | [`io::OrganizedConversion::convert(true, PointCloud)`](analysis/organized.md#ioorganizedconversionconverttrue-pointcloud) | 可独立检查按像素分批互换深度、视差和点坐标 | 待安排 |  |
| 5 | [`io::OrganizedConversion::convert(true, vector<uint16_t>)`](analysis/organized.md#ioorganizedconversionconverttrue-vectoruint16_t) | 可独立检查按像素分批互换深度、视差和点坐标 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 6 | [`io::OrganizedConversion::convert(true, vector<float>)`](analysis/organized.md#ioorganizedconversionconverttrue-vectorfloat) | 可独立检查按像素分批互换深度、视差和点坐标 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 7 | [`io::LZFDepth16ImageReader::read`](analysis/lzf.md#iolzfdepth16imagereaderread) | 可独立检查对解压后的深度值成批投影 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 8 | [`io::LZFDepth16ImageReader::readOMP`](analysis/lzf.md#iolzfdepth16imagereaderreadomp) | 可独立检查对解压后的深度值成批投影 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 9 | [`io::LZFRGB24ImageReader::read`](analysis/lzf.md#iolzfrgb24imagereaderread) | 可独立检查同步装入多点的三个颜色通道 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 10 | [`io::LZFRGB24ImageReader::readOMP`](analysis/lzf.md#iolzfrgb24imagereaderreadomp) | 可独立检查同步装入多点的三个颜色通道 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 11 | [`io::LZFYUV422ImageReader::read`](analysis/lzf.md#iolzfyuv422imagereaderread) | 可独立检查一组色度配对两路亮度并行转 RGB | 待安排 |  |
| 12 | [`io::LZFYUV422ImageReader::readOMP`](analysis/lzf.md#iolzfyuv422imagereaderreadomp) | 可独立检查一组色度配对两路亮度并行转 RGB | 待安排 |  |
| 13 | [`io::LZFBayer8ImageReader::read`](analysis/lzf.md#iolzfbayer8imagereaderread) | 可独立检查同步装入多点的三个颜色通道 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 14 | [`io::LZFBayer8ImageReader::readOMP`](analysis/lzf.md#iolzfbayer8imagereaderreadomp) | 可独立检查同步装入多点的三个颜色通道 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 15 | [`PCDWriter::writeBinaryCompressed(file_name, PointCloud)`](analysis/pcd.md#pcdwriterwritebinarycompressedfile_name-pointcloud) | 可独立检查压缩前按字段平面批量拆分记录 | 待安排 |  |
| 16 | [`io::PointCloudImageExtractor::extract`](analysis/extract.md#iopointcloudimageextractorextract) | 可独立检查成批量判断无效 XYZ 并清零对应像素 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 17 | [`io::PointCloudImageExtractorFromNormalField::extractImpl`](analysis/extract.md#iopointcloudimageextractorfromnormalfieldextractimpl) | 可独立检查跨点缩放法向或解包 RGB 写入三通道 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 18 | [`io::PointCloudImageExtractorFromRGBField::extractImpl`](analysis/extract.md#iopointcloudimageextractorfromrgbfieldextractimpl) | 可独立检查跨点缩放法向或解包 RGB 写入三通道 | 待安排 |  |
| 19 | [`io::PointCloudImageExtractorWithScaling::extractImpl`](analysis/extract.md#iopointcloudimageextractorwithscalingextractimpl) | 可独立检查批量确定数值范围并缩放输出 | 待安排 |  |
| 20 | [`io::DeBayer::debayerBilinear`](analysis/bayer.md#iodebayerdebayerbilinear) | 可独立检查多组像素同步插值并重排通道 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 21 | [`io::DeBayer::debayerEdgeAware`](analysis/bayer.md#iodebayerdebayeredgeaware) | 可独立检查多组像素同步插值并重排通道 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 22 | [`io::DeBayer::debayerEdgeAwareWeighted`](analysis/bayer.md#iodebayerdebayeredgeawareweighted) | 可独立检查多组像素同步插值并重排通道 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 23 | [`io::DepthImage::fillDepthImageRaw`](analysis/pixels.md#iodepthimagefilldepthimageraw) | 可独立检查按采样步长批量抽取像素或 RGB 组 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 24 | [`io::DepthImage::fillDepthImage`](analysis/pixels.md#iodepthimagefilldepthimage) | 可独立检查成批识别深度无效码并计算深度或视差 | 待安排 |  |
| 25 | [`io::DepthImage::fillDisparityImage`](analysis/pixels.md#iodepthimagefilldisparityimage) | 可独立检查成批识别深度无效码并计算深度或视差 | 待安排 |  |
| 26 | [`io::IRImage::fillRaw`](analysis/pixels.md#ioirimagefillraw) | 可独立检查按采样步长批量抽取像素或 RGB 组 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 27 | [`io::ImageRGB24::fillGrayscale`](analysis/pixels.md#ioimagergb24fillgrayscale) | 可独立检查拆分三通道并并行加权灰度 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 28 | [`io::ImageRGB24::fillRGB`](analysis/pixels.md#ioimagergb24fillrgb) | 可独立检查按采样步长批量抽取像素或 RGB 组 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 29 | [`io::ImageYUV422::fillRGB`](analysis/pixels.md#ioimageyuv422fillrgb) | 可独立检查跨像素对抽取亮度或按共享色度转换颜色 | 待安排 |  |
| 30 | [`io::ImageYUV422::fillGrayscale`](analysis/pixels.md#ioimageyuv422fillgrayscale) | 可独立检查跨像素对抽取亮度或按共享色度转换颜色 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 31 | [`ONIGrabber::convertToXYZPointCloud`](analysis/devices.md#onigrabberconverttoxyzpointcloud) | 可独立检查对多列深度同步反投影并装配点属性 | 待安排 |  |
| 32 | [`ONIGrabber::convertToXYZRGBPointCloud`](analysis/devices.md#onigrabberconverttoxyzrgbpointcloud) | 可独立检查对多列深度同步反投影并装配点属性 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 33 | [`ONIGrabber::convertToXYZRGBAPointCloud`](analysis/devices.md#onigrabberconverttoxyzrgbapointcloud) | 可独立检查对多列深度同步反投影并装配点属性 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 34 | [`ONIGrabber::convertToXYZIPointCloud`](analysis/devices.md#onigrabberconverttoxyzipointcloud) | 可独立检查对多列深度同步反投影并装配点属性 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 35 | [`io::OpenNI2Grabber::convertToXYZPointCloud`](analysis/devices.md#ioopenni2grabberconverttoxyzpointcloud) | 可独立检查对多列深度同步反投影并装配点属性 | 待安排 |  |
| 36 | [`io::OpenNI2Grabber::convertToXYZRGBPointCloud`](analysis/devices.md#ioopenni2grabberconverttoxyzrgbpointcloud) | 可独立检查对多列深度同步反投影并装配点属性 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 37 | [`io::OpenNI2Grabber::convertToXYZIPointCloud`](analysis/devices.md#ioopenni2grabberconverttoxyzipointcloud) | 可独立检查对多列深度同步反投影并装配点属性 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 38 | [`openni_wrapper::DepthImage::fillDepthImageRaw`](analysis/pixels.md#openni_wrapperdepthimagefilldepthimageraw) | 可独立检查按采样步长批量抽取像素或 RGB 组 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 39 | [`openni_wrapper::DepthImage::fillDepthImage`](analysis/pixels.md#openni_wrapperdepthimagefilldepthimage) | 可独立检查成批识别深度无效码并计算深度或视差 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 40 | [`openni_wrapper::DepthImage::fillDisparityImage`](analysis/pixels.md#openni_wrapperdepthimagefilldisparityimage) | 可独立检查成批识别深度无效码并计算深度或视差 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 41 | [`openni_wrapper::ImageBayerGRBG::fillGrayscale`](analysis/bayer.md#openni_wrapperimagebayergrbgfillgrayscale) | 可独立检查多组像素同步插值并重排通道 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 42 | [`openni_wrapper::ImageBayerGRBG::fillRGB`](analysis/bayer.md#openni_wrapperimagebayergrbgfillrgb) | 可独立检查多组像素同步插值并重排通道 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 43 | [`openni_wrapper::ImageRGB24::fillGrayscale`](analysis/pixels.md#openni_wrapperimagergb24fillgrayscale) | 可独立检查拆分三通道并并行加权灰度 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 44 | [`openni_wrapper::ImageRGB24::fillRGB`](analysis/pixels.md#openni_wrapperimagergb24fillrgb) | 可独立检查按采样步长批量抽取像素或 RGB 组 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 45 | [`openni_wrapper::ImageYUV422::fillRGB`](analysis/pixels.md#openni_wrapperimageyuv422fillrgb) | 可独立检查跨像素对抽取亮度或按共享色度转换颜色 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 46 | [`openni_wrapper::ImageYUV422::fillGrayscale`](analysis/pixels.md#openni_wrapperimageyuv422fillgrayscale) | 可独立检查跨像素对抽取亮度或按共享色度转换颜色 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 47 | [`openni_wrapper::IRImage::fillRaw`](analysis/pixels.md#openni_wrapperirimagefillraw) | 可独立检查按采样步长批量抽取像素或 RGB 组 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 48 | [`OpenNIGrabber::convertToXYZPointCloud`](analysis/devices.md#opennigrabberconverttoxyzpointcloud) | 可独立检查对多列深度同步反投影并装配点属性 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 49 | [`OpenNIGrabber::convertToXYZRGBPointCloud`](analysis/devices.md#opennigrabberconverttoxyzrgbpointcloud) | 可独立检查对多列深度同步反投影并装配点属性 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 50 | [`OpenNIGrabber::convertToXYZIPointCloud`](analysis/devices.md#opennigrabberconverttoxyzipointcloud) | 可独立检查对多列深度同步反投影并装配点属性 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 51 | [`PCDReader::readBodyBinary`](analysis/pcd.md#pcdreaderreadbodybinary) | 可独立检查批量重组解压后的字段并验证浮点有效性 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 52 | [`PCDWriter::writeBinaryCompressed(ostream, PCLPointCloud2)`](analysis/pcd.md#pcdwriterwritebinarycompressedostream-pclpointcloud2) | 可独立检查压缩前按字段平面批量拆分记录 | 待安排 |  |
| 53 | [`io::OrganizedPointCloudCompression::encodeRawDisparityMapWithColorImage`](analysis/organized.md#ioorganizedpointcloudcompressionencoderawdisparitymapwithcolorimage) | 可独立检查对零或 0x7FF 视差批量置黑对应三字节 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 54 | [`io::OrganizedPointCloudCompression::analyzeOrganizedCloud`](analysis/organized.md#ioorganizedpointcloudcompressionanalyzeorganizedcloud) | 可独立检查成批求最大深度及焦距估计所需的有效项 | 待安排 |  |
| 55 | [`io::AverageBuffer::push`](analysis/buffers.md#ioaveragebufferpush) | 可独立检查同时扣除旧值、加入新值并更新无效数 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 56 | [`PCDWriter::writeBinary(cloud)`](analysis/pcd.md#pcdwriterwritebinarycloud) | 可独立检查分段读取点字段并紧凑写入映射区 | 待安排 |  |
| 57 | [`PCDWriter::writeBinary(cloud, indices)`](analysis/pcd.md#pcdwriterwritebinarycloud-indices) | 可独立检查分段读取点字段并紧凑写入映射区 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 58 | [`io::PointCloudImageExtractorFromLabelField::extractImpl`](analysis/extract.md#iopointcloudimageextractorfromlabelfieldextractimpl) | 可独立检查并行取标签并生成像素码 | 待安排 |  |
| 59 | [`openni_wrapper::ShiftToDepthConverter::generateLookupTable（OpenNI2）`](analysis/devices.md#openni_wrappershifttodepthconvertergeneratelookuptableopenni2) | 可独立检查按连续偏移编号并行生成深度查找表 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 60 | [`openni_wrapper::ShiftToDepthConverter::generateLookupTable（OpenNI）`](analysis/devices.md#openni_wrappershifttodepthconvertergeneratelookuptableopenni) | 可独立检查按连续偏移编号并行生成深度查找表 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 61 | [`DinastGrabber::getXYZIPointCloud`](analysis/devices.md#dinastgrabbergetxyzipointcloud) | 可独立检查并行换算一帧原始数值到点坐标 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 62 | [`EnsensoGrabber::grabSingleCloud`](analysis/devices.md#ensensograbbergrabsinglecloud) | 可独立检查并行换算一帧原始数值到点坐标 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 63 | [`io::LZFRGB24ImageWriter::write`](analysis/lzf.md#iolzfrgb24imagewriterwrite) | 可独立检查按像素组拆分交错通道到压缩前平面 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 64 | [`io::LZFYUV422ImageWriter::write`](analysis/lzf.md#iolzfyuv422imagewriterwrite) | 可独立检查按像素组拆分交错通道到压缩前平面 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 65 | [`TimGrabber::toPointClouds`](analysis/devices.md#timgrabbertopointclouds) | 可独立检查并行换算一帧原始数值到点坐标 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
