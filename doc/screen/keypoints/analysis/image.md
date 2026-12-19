# 关键点图像准备与角点检测

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

有组织点云先按原像素顺序提取通道，响应图形成后保留抑制和排序次序。

检查边框、恒定背景、低对比度和孤立角点的分数及坐标顺序。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `AgastKeypoint2D::detectKeypoints(PointCloudOut &output)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/agast_2d.hpp#L67) · 推荐优化

检测前整幅图已有规则点记录，强度抽取独立于角点搜索，先限定已知字段访问器。

源码中的遍历范围为 `i < image_data.size()`。

**批量操作**　成批从点记录提取检测器图像。

**验收**　保持检测器分流和非极大抑制，检查字节截断及后续无效点筛除。

## `BriskKeypoint2D::detectKeypoints`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/brisk_2d.hpp#L68) · 推荐优化

检测前整幅图已有规则点记录，强度抽取独立于角点搜索，先限定已知字段访问器。

源码中的主要遍历范围为 `i < image_data.size()`、`i < output.size()`。

**批量操作**　成批从点记录提取检测器图像。

**验收**　保持检测器分流和非极大抑制，检查字节截断及后续无效点筛除。

## `TrajkovicKeypoint2D::detectKeypoints`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/trajkovic_2d.hpp#L85) · 推荐优化

每个候选中心的方向差独立，先在内区按行计算，再按原顺序做抑制和收集。

源码中的主要遍历范围为 `j < h`、`i < w`、`i < static_cast<std::ptrdiff_t>(indices.size())`、`v < v_end`、`u < u_end`。

**批量操作**　跨窗口中心并行计算方向差与角点响应。

**验收**　按两级阈值核对响应，排序后占用图随选点更新仍按序执行。

## `TrajkovicKeypoint3D::detectKeypoints`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/trajkovic_3d.hpp#L97) · 推荐优化

每个候选中心的方向差独立，先在内区按行计算，再按原顺序做抑制和收集。

源码中的主要遍历范围为 `j < h`、`i < w`、`i < static_cast<int>(indices.size())`、`v < v_end`、`u < u_end`。

**批量操作**　跨窗口中心并行计算方向差与角点响应。

**验收**　按两级阈值核对响应，排序后占用图随选点更新仍按序执行。

## `AgastKeypoint2D::detectKeypoints(PointCloud<PointUV> &output)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/agast_2d.cpp#L44) · 推荐优化

检测前整幅图已有规则点记录，强度抽取独立于角点搜索，先限定已知字段访问器。

源码中的遍历范围为 `i < image_data.size()`。

**批量操作**　成批从点记录提取检测器图像。

**验收**　保持检测器分流和非极大抑制，检查字节截断及后续无效点筛除。

## `keypoints::agast::AgastDetector7_12s_detect`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/agast_2d.cpp#L367) · 暂缓优化

原决策树可以很早退出，整圈读取可能增加负担。

源码中的遍历范围为 `y < height_b`。

**批量操作**　并行预检圆周亮暗掩码。

**复筛**　统计典型图实际探测次数与预检通过率并验证不会漏检。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `keypoints::agast::AgastDetector5_8_detect`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/agast_2d.cpp#L3561) · 暂缓优化

原决策树可以很早退出，整圈读取可能增加负担。

源码中的遍历范围为 `y < ysize_b`。

**批量操作**　并行预检圆周亮暗掩码。

**复筛**　统计典型图实际探测次数与预检通过率并验证不会漏检。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `keypoints::agast::OastDetector9_16_detect`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/agast_2d.cpp#L4536) · 暂缓优化

原决策树可以很早退出，整圈读取可能增加负担。

源码中的遍历范围为 `y < ysize_b`。

**批量操作**　并行预检圆周亮暗掩码。

**复筛**　统计典型图实际探测次数与预检通过率并验证不会漏检。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `keypoints::brisk::Layer::halfsample`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/brisk_2d.cpp#L1552) · 暂缓优化

无 SSSE3 分支只报错，目标缺可运行的同功能普通基线。

源码中的主要遍历范围为 `p2 < p_end`、`i < end`、`j < 8`、`k < leftoverCols`。

**批量操作**　按像素组并行下采样。

**复筛**　从 SSSE3 分支构造逐像素参照并核实尾列、逐级取整和可达的金字塔调用。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `keypoints::brisk::Layer::twothirdsample`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/brisk_2d.cpp#L1705) · 暂缓优化

无 SSSE3 分支只报错，目标缺可运行的同功能普通基线。

源码中的主要遍历范围为 `p3 < p_end`、`i < hsize`、`j < leftoverCols`。

**批量操作**　按像素组并行下采样。

**复筛**　从 SSSE3 分支构造逐像素参照并核实尾列、逐级取整和可达的金字塔调用。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## 本页定义

`keypoints/include/pcl/keypoints/impl/agast_2d.hpp`

- [`template <typename PointInT, typename PointOutT> void pcl::AgastKeypoint2D<PointInT, PointOutT>::detectKeypoints (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/agast_2d.hpp#L67)，代表函数。

`keypoints/include/pcl/keypoints/impl/brisk_2d.hpp`

- [`template <typename PointInT, typename PointOutT, typename IntensityT> void pcl::BriskKeypoint2D<PointInT, PointOutT, IntensityT>::detectKeypoints (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/brisk_2d.hpp#L68)，代表函数。

`keypoints/include/pcl/keypoints/impl/trajkovic_2d.hpp`

- [`template <typename PointInT, typename PointOutT, typename IntensityT> void pcl::TrajkovicKeypoint2D<PointInT, PointOutT, IntensityT>::detectKeypoints (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/trajkovic_2d.hpp#L85)，代表函数。

`keypoints/include/pcl/keypoints/impl/trajkovic_3d.hpp`

- [`template <typename PointInT, typename PointOutT, typename NormalT> void pcl::TrajkovicKeypoint3D<PointInT, PointOutT, NormalT>::detectKeypoints (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/trajkovic_3d.hpp#L97)，代表函数。

`keypoints/src/agast_2d.cpp`

- [`void pcl::AgastKeypoint2D<pcl::PointXYZ, pcl::PointUV>::detectKeypoints (pcl::PointCloud<pcl::PointUV> &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/agast_2d.cpp#L44)，代表函数。
- [`template <typename T1, typename T2> void pcl::keypoints::agast::AgastDetector7_12s_detect ( const T1* im, int img_width, int img_height, double threshold, const std::array<std::int_fast16_t, 12> &offset, std::vector<pcl::PointUV, Eigen::aligned_allocator<pcl::PointUV> >& corners)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/agast_2d.cpp#L367)，代表函数。
- [`template <typename T1, typename T2> void pcl::keypoints::agast::AgastDetector5_8_detect ( const T1* im, int img_width, int img_height, double threshold, const std::array<std::int_fast16_t, 8> &offset, std::vector<pcl::PointUV, Eigen::aligned_allocator<pcl::PointUV> >& corners)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/agast_2d.cpp#L3561)，代表函数。
- [`template <typename T1, typename T2> void pcl::keypoints::agast::OastDetector9_16_detect ( const T1* im, int img_width, int img_height, double threshold, const std::array<std::int_fast16_t, 16> offset, std::vector<pcl::PointUV, Eigen::aligned_allocator<pcl::PointUV> >& corners)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/agast_2d.cpp#L4536)，代表函数。

`keypoints/src/brisk_2d.cpp`

- [`inline void pcl::keypoints::brisk::Layer::halfsample ( const std::vector<unsigned char>& srcimg, int srcwidth, int srcheight, std::vector<unsigned char>& dstimg, int dstwidth, int dstheight)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/brisk_2d.cpp#L1552)，代表函数。
- [`void pcl::keypoints::brisk::Layer::twothirdsample ( const std::vector<unsigned char>& srcimg, int srcwidth, int srcheight, std::vector<unsigned char>& dstimg, int dstwidth, int dstheight)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/brisk_2d.cpp#L1705)，代表函数。
