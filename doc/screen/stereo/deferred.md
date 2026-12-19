# 暂缓优化

本组共 1 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 暂缓原因 |
| --- | --- | --- | --- |
| [`StereoMatching::medianFilter`](analysis/disparity.md#stereomatchingmedianfilter) | [`stereo/src/stereo_matching.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L82) | 按窗口并行筛出有效视差 | 窗口有效数变化会改变中位数选择和复制量。 |

## 定义归属

### `StereoMatching::medianFilter`

`stereo/src/stereo_matching.cpp`

- 代表函数　[`void pcl::StereoMatching::medianFilter(int radius)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L82)
