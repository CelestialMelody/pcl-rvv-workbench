# 推荐优化

本组共 13 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 推荐理由 |
| --- | --- | --- | --- |
| [`DisparityMapConverter::compute`](analysis/disparity.md#disparitymapconvertercompute) | [`stereo/include/pcl/stereo/impl/disparity_map_converter.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/impl/disparity_map_converter.hpp#L237) | 批量将视差还原为坐标和可选纹理 | 相机参数整幅复用，多列可共享纵坐标比例。 |
| [`doStereoRatioFilter`](analysis/matching.md#dostereoratiofilter) | [`stereo/include/pcl/stereo/stereo_matching.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/stereo_matching.h#L47) | 分别归约最佳视差邻域两旁的最小代价 | 两种匹配器都传入连续代价数组，排除邻域后可按段并行求次小。 |
| [`DigitalElevationMapBuilder::compute`](analysis/disparity.md#digitalelevationmapbuildercompute) | [`stereo/src/digital_elevation_map.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/digital_elevation_map.cpp#L78) | 批量筛选视差并计算网格位置 | 阈值固定，量化前的三维换算可以独立进行。 |
| [`AdaptiveCostSOStereoMatching::compute_impl`](analysis/matching.md#adaptivecostsostereomatchingcompute_impl) | [`stereo/src/stereo_adaptive_cost_so.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_adaptive_cost_so.cpp#L54) | 按视差并行形成自适应代价、前后向转移与极值 | 前一列完成后当前各视差可共同读取旧列与相邻视差。 |
| [`BlockBasedStereoMatching::compute_impl`](analysis/matching.md#blockbasedstereomatchingcompute_impl) | [`stereo/src/stereo_block_based.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_block_based.cpp#L48) | 沿视差批算绝对差、滑窗增减和最小值 | 滑动状态在不同视差间独立，整数差值可扩宽累加。 |
| [`StereoMatching::getVisualMap`](analysis/disparity.md#stereomatchinggetvisualmap) | [`stereo/src/stereo_matching.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L125) | 按视差符号与比例生成可视颜色 | 一张图的比例固定，颜色分量可交错写。 |
| [`StereoMatching::leftRightCheck`](analysis/disparity.md#stereomatchingleftrightcheck) | [`stereo/src/stereo_matching.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L162) | 批量计算回查位置并判定左右差 | 目标图已固定，先按有效范围生成聚集下标。 |
| [`StereoMatching::getPointCloud(PointXYZRGB, texture)`](analysis/disparity.md#stereomatchinggetpointcloudpointxyzrgb-texture) | [`stereo/src/stereo_matching.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L186) | 批量将视差还原为坐标和可选纹理 | 相机参数整幅复用，多列可共享纵坐标比例。 |
| [`StereoMatching::getPointCloud(PointXYZ)`](analysis/disparity.md#stereomatchinggetpointcloudpointxyz) | [`stereo/src/stereo_matching.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L268) | 批量将视差还原为坐标和可选纹理 | 相机参数整幅复用，多列可共享纵坐标比例。 |
| [`GrayStereoMatching::preProcessing`](analysis/matching.md#graystereomatchingpreprocessing) | [`stereo/src/stereo_matching.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L337) | 跨列更新竖向窗口和并批量限幅 | 各列状态独立，横向滚动和完成后可分块减均值。 |
| [`GrayStereoMatching::imgFlip`](analysis/matching.md#graystereomatchingimgflip) | [`stereo/src/stereo_matching.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L399) | 反向读取行内像素并批量写回 | 暂存行已消除源和目标覆盖，可用负步长减少逐像素搬移。 |
| [`GrayStereoMatching::compute(PointCloud<RGB>& ref, PointCloud<RGB>& trg)`](analysis/matching.md#graystereomatchingcomputepointcloudrgb-ref-pointcloudrgb-trg) | [`stereo/src/stereo_matching.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L415) | 批量拆色并求左右图灰度 | 两个输入各自按相同通道公式生成整帧灰度。 |
| [`GrayStereoMatching::compute(unsigned char* ref_img, unsigned char* trg_img, int width, int height)`](analysis/matching.md#graystereomatchingcomputeunsigned-char-ref_img-unsigned-char-trg_img-int-width-int-height) | [`stereo/src/stereo_matching.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L461) | 反转回配结果并条件更新正视差偏移 | 匹配调用完成后有独立整图的搬移和加法。 |

## 定义归属

### `DisparityMapConverter::compute`

`stereo/include/pcl/stereo/impl/disparity_map_converter.hpp`

- 代表函数　[`template <typename PointT> void pcl::DisparityMapConverter<PointT>::compute(PointCloud& out_cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/impl/disparity_map_converter.hpp#L237)

### `doStereoRatioFilter`

`stereo/include/pcl/stereo/stereo_matching.h`

- 代表函数　[`template <class T> short int pcl::doStereoRatioFilter(const T* const acc, short int dbest, T sad_min, int ratio_filter, int maxdisp, int precision = 100)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/stereo_matching.h#L47)

### `DigitalElevationMapBuilder::compute`

`stereo/src/digital_elevation_map.cpp`

- 代表函数　[`void pcl::DigitalElevationMapBuilder::compute(pcl::PointCloud<PointDEM>& out_cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/digital_elevation_map.cpp#L78)

### `AdaptiveCostSOStereoMatching::compute_impl`

`stereo/src/stereo_adaptive_cost_so.cpp`

- 代表函数　[`void pcl::AdaptiveCostSOStereoMatching::compute_impl(unsigned char* ref_img, unsigned char* trg_img)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_adaptive_cost_so.cpp#L54)

### `BlockBasedStereoMatching::compute_impl`

`stereo/src/stereo_block_based.cpp`

- 代表函数　[`void pcl::BlockBasedStereoMatching::compute_impl(unsigned char* ref_img, unsigned char* trg_img)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_block_based.cpp#L48)

### `StereoMatching::getVisualMap`

`stereo/src/stereo_matching.cpp`

- 代表函数　[`void pcl::StereoMatching::getVisualMap(pcl::PointCloud<pcl::RGB>::Ptr vMap)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L125)

### `StereoMatching::leftRightCheck`

`stereo/src/stereo_matching.cpp`

- 代表函数　[`void pcl::StereoMatching::leftRightCheck()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L162)

### `StereoMatching::getPointCloud(PointXYZRGB, texture)`

`stereo/src/stereo_matching.cpp`

- 代表函数　[`bool pcl::StereoMatching::getPointCloud(float u_c, float v_c, float focal, float baseline, pcl::PointCloud<pcl::PointXYZRGB>::Ptr cloud, pcl::PointCloud<pcl::RGB>::Ptr texture)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L186)

### `StereoMatching::getPointCloud(PointXYZ)`

`stereo/src/stereo_matching.cpp`

- 代表函数　[`bool pcl::StereoMatching::getPointCloud(float u_c, float v_c, float focal, float baseline, pcl::PointCloud<pcl::PointXYZ>::Ptr cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L268)

### `GrayStereoMatching::preProcessing`

`stereo/src/stereo_matching.cpp`

- 代表函数　[`void pcl::GrayStereoMatching::preProcessing(unsigned char* img, unsigned char* pp_img)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L337)

### `GrayStereoMatching::imgFlip`

`stereo/src/stereo_matching.cpp`

- 代表函数　[`void pcl::GrayStereoMatching::imgFlip(unsigned char*& img)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L399)

### `GrayStereoMatching::compute(PointCloud<RGB>& ref, PointCloud<RGB>& trg)`

`stereo/src/stereo_matching.cpp`

- 代表函数　[`void pcl::GrayStereoMatching::compute(pcl::PointCloud<pcl::RGB>& ref, pcl::PointCloud<pcl::RGB>& trg)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L415)

### `GrayStereoMatching::compute(unsigned char* ref_img, unsigned char* trg_img, int width, int height)`

`stereo/src/stereo_matching.cpp`

- 代表函数　[`void pcl::GrayStereoMatching::compute(unsigned char* ref_img, unsigned char* trg_img, int width, int height)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L461)
