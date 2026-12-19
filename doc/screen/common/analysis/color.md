# 彩色点与深度转换

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

输入按点排列，前后点的颜色计算互不依赖。

检查纯色、灰阶、色相分段点、饱和值、输出高度与追加顺序。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `PointXYZRGBtoXYZLAB`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L145) · 推荐优化

GICP6D 在装载时连续提供一批颜色，可复用通道查表和固定矩阵，按单点 LAB 输出逐个验证。

批量调用见 [GICP6D 源云](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/src/gicp6d.cpp#L60) 与 [目标云](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/src/gicp6d.cpp#L74)，逐点保留 RGB2sRGB_LUT 和 XYZ2LAB_LUT 的查表范围。

**批量操作**　跨多点拆色并查双精度表换算 LAB。

**验收**　通过两侧 setInput 入口逐点对照 XYZ、齐次分量和 LAB 值，建树仍走原分支。

## `PointCloudRGBtoI(const PointCloud<RGB>& in, PointCloud<Intensity>& out)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L301) · 推荐优化

三个通道使用固定的强度公式，可以跨点完成加权与窄化。

源码中的遍历范围为 `in`。

**批量操作**　批量拆出 RGB 并计算亮度。

**验收**　区分浮点与整数输出及 XYZ 保留规则。

## `PointCloudRGBtoI(const PointCloud<RGB>& in, PointCloud<Intensity8u>& out)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L319) · 推荐优化

三个通道使用固定的强度公式，可以跨点完成加权与窄化。

源码中的遍历范围为 `in`。

**批量操作**　批量拆出 RGB 并计算亮度。

**验收**　区分浮点与整数输出及 XYZ 保留规则。

## `PointCloudRGBtoI(const PointCloud<RGB>& in, PointCloud<Intensity32u>& out)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L337) · 推荐优化

三个通道使用固定的强度公式，可以跨点完成加权与窄化。

源码中的遍历范围为 `in`。

**批量操作**　批量拆出 RGB 并计算亮度。

**验收**　区分浮点与整数输出及 XYZ 保留规则。

## `PointCloudXYZRGBtoXYZHSV`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L355) · 推荐优化

同一批像素可用掩码选择通道公式。

源码中的遍历范围为 `in`。

**批量操作**　按通道极值和色相区间成批换色。

**验收**　灰色零分母和扇区边界按原助手处理，保留坐标及颜色转换舍入。

## `PointCloudXYZHSVtoXYZRGB`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L373) · 推荐优化

同一批像素可用掩码选择通道公式。

源码中的遍历范围为 `in`。

**批量操作**　按通道极值和色相区间成批换色。

**验收**　灰色零分母和扇区边界按原助手处理，保留坐标及颜色转换舍入。

## `PointCloudXYZRGBAtoXYZHSV`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L391) · 推荐优化

同一批像素可用掩码选择通道公式。

源码中的遍历范围为 `in`。

**批量操作**　按通道极值和色相区间成批换色。

**验收**　灰色零分母和扇区边界按原助手处理，保留坐标及颜色转换舍入。

## `PointCloudXYZRGBtoXYZI`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L409) · 推荐优化

三个通道使用固定的强度公式，可以跨点完成加权与窄化。

源码中的遍历范围为 `in`。

**批量操作**　批量拆出 RGB 并计算亮度。

**验收**　区分浮点与整数输出及 XYZ 保留规则。

## `PointCloudDepthAndRGBtoXYZRGBA`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L429) · 推荐优化

深度和彩色图按对应坐标取值，内参可广播。

源码中的主要遍历范围为 `v < height_`、`u < width_`。

**批量操作**　按像素行反投影并拼入颜色。

**验收**　检查零深度、非方形画面、NaN 和点序。

## 本页定义

`common/include/pcl/point_types_conversion.h`

- [`inline void pcl::PointXYZRGBtoXYZI (const PointXYZRGB& in, PointXYZI& out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L60)，共用的逐项计算或适配。
- [`inline void pcl::PointRGBtoI (const RGB& in, Intensity& out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L72)，共用的逐项计算或适配。
- [`inline void pcl::PointRGBtoI (const RGB& in, Intensity8u& out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L83)，共用的逐项计算或适配。
- [`inline void pcl::PointRGBtoI (const RGB& in, Intensity32u& out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L95)，共用的逐项计算或适配。
- [`inline void pcl::PointXYZRGBtoXYZHSV (const PointXYZRGB& in, PointXYZHSV& out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L107)，共用的逐项计算或适配。
- [`template <typename PointT, traits::HasColor<PointT> = true> inline void pcl::PointXYZRGBtoXYZLAB (const PointT& in, PointXYZLAB& out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L145)，代表函数。
- [`inline void pcl::PointXYZRGBAtoXYZHSV (const PointXYZRGBA& in, PointXYZHSV& out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L196)，共用的逐项计算或适配。
- [`inline void pcl::PointXYZHSVtoXYZRGB (const PointXYZHSV& in, PointXYZRGB& out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L233)，共用的逐项计算或适配。
- [`inline void pcl::PointCloudRGBtoI (const PointCloud<RGB>& in, PointCloud<Intensity>& out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L301)，代表函数。
- [`inline void pcl::PointCloudRGBtoI (const PointCloud<RGB>& in, PointCloud<Intensity8u>& out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L319)，代表函数。
- [`inline void pcl::PointCloudRGBtoI (const PointCloud<RGB>& in, PointCloud<Intensity32u>& out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L337)，代表函数。
- [`inline void pcl::PointCloudXYZRGBtoXYZHSV (const PointCloud<PointXYZRGB>& in, PointCloud<PointXYZHSV>& out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L355)，代表函数。
- [`inline void pcl::PointCloudXYZHSVtoXYZRGB (const PointCloud<PointXYZHSV>& in, PointCloud<PointXYZRGB>& out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L373)，代表函数。
- [`inline void pcl::PointCloudXYZRGBAtoXYZHSV (const PointCloud<PointXYZRGBA>& in, PointCloud<PointXYZHSV>& out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L391)，代表函数。
- [`inline void pcl::PointCloudXYZRGBtoXYZI (const PointCloud<PointXYZRGB>& in, PointCloud<PointXYZI>& out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L409)，代表函数。
- [`inline void pcl::PointCloudDepthAndRGBtoXYZRGBA (const PointCloud<Intensity>& depth, const PointCloud<RGB>& image, const float& focal, PointCloud<PointXYZRGBA>& out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/point_types_conversion.h#L429)，代表函数。
