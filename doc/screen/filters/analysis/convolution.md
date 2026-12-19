# 点云行列卷积

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

公开入口按边界策略选择主体，再按稠密性和点型选用单点核。

用奇数核对照镜像、复制、忽略、无效邻域和 RGB 窄化。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `filters::Convolution::convolveRows`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L91) · 推荐优化

同一行或列的核在所有中心复用，可摊薄单点调用和循环控制。

源码中的主要遍历范围为 `j < height`、`i < half_width_`、`i < last`、`i < width`。

初始化成功后根据 MIRROR、DUPLICATE 或 IGNORE 分派，类型特化与普通实现以同一输出图验收。

**批量操作**　对相邻输出广播同一核系数并保序累加。

按行比较忽略、复制和镜像三条边界路径。

PointXYZRGB 非稠密特化只累计有限且距离严格小于门限的邻点，检查权重为零和颜色窄化。

RGB 纯颜色特化只接管稠密核。

**验收**　先算内区，非稠密时按中心距离筛权并处理零权重，等内区完成后再写依赖它的边框。

## `filters::Convolution::convolveCols`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L111) · 推荐优化

同一行或列的核在所有中心复用，可摊薄单点调用和循环控制。

源码中的主要遍历范围为 `i < width`、`j < half_width_`、`j < last`、`j < height`。

初始化成功后根据 MIRROR、DUPLICATE 或 IGNORE 分派，类型特化与普通实现以同一输出图验收。

**批量操作**　对相邻输出广播同一核系数并保序累加。

列方向可跨相邻中心复用纵向系数。

分别对照通用、PointXYZRGB 稠密与非稠密、RGB 稠密实现，核对列尾、权重、无效坐标与颜色截断。

**验收**　先算内区，非稠密时按中心距离筛权并处理零权重，等内区完成后再写依赖它的边框。

## 本页定义

`filters/include/pcl/filters/impl/convolution.hpp`

- [`template <typename PointIn, typename PointOut> inline void pcl::filters::Convolution<PointIn, PointOut>::convolveRows (PointCloudOut& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L91)，代表函数。
- [`template <typename PointIn, typename PointOut> inline void pcl::filters::Convolution<PointIn, PointOut>::convolveCols (PointCloudOut& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L111)，代表函数。
- [`template <typename PointIn, typename PointOut> inline PointOut pcl::filters::Convolution<PointIn, PointOut>::convolveOneRowDense (int i, int j)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L169)，单点核与类型分流。
- [`template <typename PointIn, typename PointOut> inline PointOut pcl::filters::Convolution<PointIn, PointOut>::convolveOneColDense (int i, int j)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L179)，单点核与类型分流。
- [`template <typename PointIn, typename PointOut> inline PointOut pcl::filters::Convolution<PointIn, PointOut>::convolveOneRowNonDense (int i, int j)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L189)，单点核与类型分流。
- [`template <typename PointIn, typename PointOut> inline PointOut pcl::filters::Convolution<PointIn, PointOut>::convolveOneColNonDense (int i, int j)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L215)，单点核与类型分流。
- [`template<> inline pcl::RGB pcl::filters::Convolution<pcl::RGB, pcl::RGB>::convolveOneRowNonDense (int i, int j)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L259)，单点核与类型分流。
- [`template<> inline pcl::RGB pcl::filters::Convolution<pcl::RGB, pcl::RGB>::convolveOneColNonDense (int i, int j)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L265)，单点核与类型分流。
- [`template <typename PointIn, typename PointOut> void pcl::filters::Convolution<PointIn, PointOut>::convolve_rows (PointCloudOut& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L277)，边界策略主体。
- [`template <typename PointIn, typename PointOut> void pcl::filters::Convolution<PointIn, PointOut>::convolve_rows_duplicate (PointCloudOut& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L323)，边界策略主体。
- [`template <typename PointIn, typename PointOut> void pcl::filters::Convolution<PointIn, PointOut>::convolve_rows_mirror (PointCloudOut& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L370)，边界策略主体。
- [`template <typename PointIn, typename PointOut> void pcl::filters::Convolution<PointIn, PointOut>::convolve_cols (PointCloudOut& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L417)，边界策略主体。
- [`template <typename PointIn, typename PointOut> void pcl::filters::Convolution<PointIn, PointOut>::convolve_cols_duplicate (PointCloudOut& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L463)，边界策略主体。
- [`template <typename PointIn, typename PointOut> void pcl::filters::Convolution<PointIn, PointOut>::convolve_cols_mirror (PointCloudOut& output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/include/pcl/filters/impl/convolution.hpp#L510)，边界策略主体。

`filters/src/convolution.cpp`

- [`template <> pcl::PointXYZRGB pcl::filters::Convolution<pcl::PointXYZRGB, pcl::PointXYZRGB>::convolveOneRowDense(int i, int j)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/convolution.cpp#L43)，彩色特化，随同行或列输出验收。
- [`template <> pcl::PointXYZRGB pcl::filters::Convolution<pcl::PointXYZRGB, pcl::PointXYZRGB>::convolveOneColDense(int i, int j)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/convolution.cpp#L63)，彩色特化，随同行或列输出验收。
- [`template <> pcl::PointXYZRGB pcl::filters::Convolution<pcl::PointXYZRGB, pcl::PointXYZRGB>::convolveOneRowNonDense(int i, int j)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/convolution.cpp#L83)，彩色特化，随同行或列输出验收。
- [`template <> pcl::PointXYZRGB pcl::filters::Convolution<pcl::PointXYZRGB, pcl::PointXYZRGB>::convolveOneColNonDense(int i, int j)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/convolution.cpp#L122)，彩色特化，随同行或列输出验收。
- [`template <> pcl::RGB pcl::filters::Convolution<pcl::RGB, pcl::RGB>::convolveOneRowDense(int i, int j)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/convolution.cpp#L160)，彩色特化，随同行或列输出验收。
- [`template <> pcl::RGB pcl::filters::Convolution<pcl::RGB, pcl::RGB>::convolveOneColDense(int i, int j)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/src/convolution.cpp#L177)，彩色特化，随同行或列输出验收。
