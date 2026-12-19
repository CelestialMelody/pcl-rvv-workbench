# 暂缓优化

本组共 12 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 暂缓原因 |
| --- | --- | --- | --- |
| [`HarrisKeypoint2D::responseHarris`](analysis/harris.md#harriskeypoint2dresponseharris) | [`keypoints/include/pcl/keypoints/impl/harris_2d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_2d.hpp#L306) | 多像素同时计算行列式、迹和最终响应 | 单个窗口助手逐次返回三个系数，额外缓存可能超过节省。 |
| [`HarrisKeypoint2D::responseNoble`](analysis/harris.md#harriskeypoint2dresponsenoble) | [`keypoints/include/pcl/keypoints/impl/harris_2d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_2d.hpp#L352) | 多像素同时计算行列式、迹和最终响应 | 单个窗口助手逐次返回三个系数，额外缓存可能超过节省。 |
| [`HarrisKeypoint2D::responseLowe`](analysis/harris.md#harriskeypoint2dresponselowe) | [`keypoints/include/pcl/keypoints/impl/harris_2d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_2d.hpp#L398) | 多像素同时计算行列式、迹和最终响应 | 单个窗口助手逐次返回三个系数，额外缓存可能超过节省。 |
| [`HarrisKeypoint2D::responseTomasi`](analysis/harris.md#harriskeypoint2dresponsetomasi) | [`keypoints/include/pcl/keypoints/impl/harris_2d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_2d.hpp#L444) | 多像素同时计算行列式、迹和最终响应 | 单个窗口助手逐次返回三个系数，额外缓存可能超过节省。 |
| [`SIFTKeypoint::computeScaleSpace`](analysis/response.md#siftkeypointcomputescalespace) | [`keypoints/include/pcl/keypoints/impl/sift_keypoint.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/sift_keypoint.hpp#L210) | 同步计算多个邻点的尺度权重 | 搜索后可能提前截断，指数成本与有效长度决定收益。 |
| [`keypoints::agast::AgastDetector7_12s_detect`](analysis/image.md#keypointsagastagastdetector7_12s_detect) | [`keypoints/src/agast_2d.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/agast_2d.cpp#L367) | 并行预检圆周亮暗掩码 | 原决策树可以很早退出，整圈读取可能增加负担。 |
| [`keypoints::agast::AgastDetector5_8_detect`](analysis/image.md#keypointsagastagastdetector5_8_detect) | [`keypoints/src/agast_2d.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/agast_2d.cpp#L3561) | 并行预检圆周亮暗掩码 | 原决策树可以很早退出，整圈读取可能增加负担。 |
| [`keypoints::agast::OastDetector9_16_detect`](analysis/image.md#keypointsagastoastdetector9_16_detect) | [`keypoints/src/agast_2d.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/agast_2d.cpp#L4536) | 并行预检圆周亮暗掩码 | 原决策树可以很早退出，整圈读取可能增加负担。 |
| [`keypoints::brisk::Layer::halfsample`](analysis/image.md#keypointsbrisklayerhalfsample) | [`keypoints/src/brisk_2d.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/brisk_2d.cpp#L1552) | 按像素组并行下采样 | 无 SSSE3 分支只报错，目标缺可运行的同功能普通基线。 |
| [`keypoints::brisk::Layer::twothirdsample`](analysis/image.md#keypointsbrisklayertwothirdsample) | [`keypoints/src/brisk_2d.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/brisk_2d.cpp#L1705) | 按像素组并行下采样 | 无 SSSE3 分支只报错，目标缺可运行的同功能普通基线。 |
| [`NarfKeypoint::calculateCompleteInterestImage`](analysis/narf.md#narfkeypointcalculatecompleteinterestimage) | [`keypoints/src/narf_keypoint.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/narf_keypoint.cpp#L217) | 按块筛出无效中心和可复用粗层分数的像素 | 每层的资格判断夹在逐中心处理中，能否在原循环内跳过整块邻域准备取决于掩码布局和分流分布。 |
| [`NarfKeypoint::detectKeypoints`](analysis/narf.md#narfkeypointdetectkeypoints) | [`keypoints/src/narf_keypoint.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/narf_keypoint.cpp#L875) | 按标记位压缩连续像素编号并保序追加 | 标记图完成后可按块独立取号，但 `vector<bool>` 不提供可移植的连续布尔数组视图。 |

## 定义归属

### `HarrisKeypoint2D::responseHarris`

`keypoints/include/pcl/keypoints/impl/harris_2d.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT, typename IntensityT> void pcl::HarrisKeypoint2D<PointInT, PointOutT, IntensityT>::responseHarris (PointCloudOut &output) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_2d.hpp#L306)

### `HarrisKeypoint2D::responseNoble`

`keypoints/include/pcl/keypoints/impl/harris_2d.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT, typename IntensityT> void pcl::HarrisKeypoint2D<PointInT, PointOutT, IntensityT>::responseNoble (PointCloudOut &output) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_2d.hpp#L352)

### `HarrisKeypoint2D::responseLowe`

`keypoints/include/pcl/keypoints/impl/harris_2d.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT, typename IntensityT> void pcl::HarrisKeypoint2D<PointInT, PointOutT, IntensityT>::responseLowe (PointCloudOut &output) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_2d.hpp#L398)

### `HarrisKeypoint2D::responseTomasi`

`keypoints/include/pcl/keypoints/impl/harris_2d.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT, typename IntensityT> void pcl::HarrisKeypoint2D<PointInT, PointOutT, IntensityT>::responseTomasi (PointCloudOut &output) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_2d.hpp#L444)

### `SIFTKeypoint::computeScaleSpace`

`keypoints/include/pcl/keypoints/impl/sift_keypoint.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT> void pcl::SIFTKeypoint<PointInT, PointOutT>::computeScaleSpace ( const PointCloudIn &input, KdTree &tree, const std::vector<float> &scales, Eigen::MatrixXf &diff_of_gauss)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/sift_keypoint.hpp#L210)

### `keypoints::agast::AgastDetector7_12s_detect`

`keypoints/src/agast_2d.cpp`

- 代表函数　[`template <typename T1, typename T2> void pcl::keypoints::agast::AgastDetector7_12s_detect ( const T1* im, int img_width, int img_height, double threshold, const std::array<std::int_fast16_t, 12> &offset, std::vector<pcl::PointUV, Eigen::aligned_allocator<pcl::PointUV> >& corners)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/agast_2d.cpp#L367)

### `keypoints::agast::AgastDetector5_8_detect`

`keypoints/src/agast_2d.cpp`

- 代表函数　[`template <typename T1, typename T2> void pcl::keypoints::agast::AgastDetector5_8_detect ( const T1* im, int img_width, int img_height, double threshold, const std::array<std::int_fast16_t, 8> &offset, std::vector<pcl::PointUV, Eigen::aligned_allocator<pcl::PointUV> >& corners)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/agast_2d.cpp#L3561)

### `keypoints::agast::OastDetector9_16_detect`

`keypoints/src/agast_2d.cpp`

- 代表函数　[`template <typename T1, typename T2> void pcl::keypoints::agast::OastDetector9_16_detect ( const T1* im, int img_width, int img_height, double threshold, const std::array<std::int_fast16_t, 16> offset, std::vector<pcl::PointUV, Eigen::aligned_allocator<pcl::PointUV> >& corners)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/agast_2d.cpp#L4536)

### `keypoints::brisk::Layer::halfsample`

`keypoints/src/brisk_2d.cpp`

- 代表函数　[`inline void pcl::keypoints::brisk::Layer::halfsample ( const std::vector<unsigned char>& srcimg, int srcwidth, int srcheight, std::vector<unsigned char>& dstimg, int dstwidth, int dstheight)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/brisk_2d.cpp#L1552)

### `keypoints::brisk::Layer::twothirdsample`

`keypoints/src/brisk_2d.cpp`

- 代表函数　[`void pcl::keypoints::brisk::Layer::twothirdsample ( const std::vector<unsigned char>& srcimg, int srcwidth, int srcheight, std::vector<unsigned char>& dstimg, int dstwidth, int dstheight)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/brisk_2d.cpp#L1705)

### `NarfKeypoint::calculateCompleteInterestImage`

`keypoints/src/narf_keypoint.cpp`

- 代表函数　[`void pcl::NarfKeypoint::calculateCompleteInterestImage ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/narf_keypoint.cpp#L217)

### `NarfKeypoint::detectKeypoints`

`keypoints/src/narf_keypoint.cpp`

- 代表函数　[`void pcl::NarfKeypoint::detectKeypoints (NarfKeypoint::PointCloudOut& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/narf_keypoint.cpp#L875)
