# 模态梯度与量化图

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

同一帧按宽高访问局部邻域，先在内区按列分组，边缘沿用原处理。

逐像素对照无梯度、通道并列、角度分界及无效深度。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `ColorGradientDOTModality::computeMaxColorGradients`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_gradient_dot_modality.h#L163) · 推荐优化

邻域偏移固定，可并行完成通道比较和平方运算。

源码中的主要遍历范围为 `row_index < height-2`、`col_index < width-2`。

**批量操作**　跨列计算通道差分并选最强梯度。

**验收**　区分 Sobel 权重与直接差分，角度函数保持原值。

## `ColorGradientModality::computeGaussianKernel`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_gradient_modality.h#L288) · 暂缓优化

小核已有预设路径，长核需要逐项指数。

遍历范围见 `i < n`。

长核指数生成和统一缩放。

小核已有预设路径，长核需要逐项指数。

**批量操作**　长核指数生成和统一缩放。

**复筛**　对照目标编译输出和输入分布，测逐项数学调用占比与阈值翻转数。

若有满足精度的批量实现或保留标量调用仍能降低整段耗时则投入，否则维持普通路径。

对照项包括标准小核、奇数长度及归一化系数。

## `ColorGradientModality::processInputData`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_gradient_modality.h#L334) · 推荐优化

临时 RGB 输入按像素同序生成，通道复制可以合并。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_gradient_modality.h#L334)中的 `row_index < height`、`col_index < width` 核对批量边界。

**批量操作**　按像素提取并重排三个颜色字段。

**验收**　输出图大小、通道顺序及后续梯度。

## `ColorGradientModality::computeMaxColorGradients`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_gradient_modality.h#L740) · 推荐优化

邻域偏移固定，可并行完成通道比较和平方运算。

源码中的主要遍历范围为 `row_index < height-2`、`col_index < width-2`。

**批量操作**　跨列计算通道差分并选最强梯度。

**验收**　区分 Sobel 权重与直接差分，角度函数保持原值。

## `ColorGradientModality::computeMaxColorGradientsSobel`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_gradient_modality.h#L827) · 推荐优化

邻域偏移固定，可并行完成通道比较和平方运算。

源码中的主要遍历范围为 `row_index < height-1`、`col_index < width-1`。

**批量操作**　跨列计算通道差分并选最强梯度。

**验收**　区分 Sobel 权重与直接差分，角度函数保持原值。

## `ColorGradientModality::quantizeColorGradients`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_gradient_modality.h#L949) · 推荐优化

每个像素仅更新自己的量化字节。

源码中的主要遍历范围为 `row_index < height`、`col_index < width`。

**批量操作**　对角度、颜色极值或法向分量并行分箱。

**验收**　比较阈值、箱号夹紧、零码和颜色相等。

## `ColorGradientModality::filterQuantizedColorGradients`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_gradient_modality.h#L1012) · 推荐优化

固定模板可横跨多个窗口中心统计，同一中心的并列选择和边界条件保持不变。

源码中的主要遍历范围为 `row_index < height-1`、`col_index < width-1`。

**批量操作**　跨窗口中心同步统计有限种类的箱并择优。

**验收**　保持邻域大小、票数门槛和同票选择，区分箱号与位码。

## `ColorModality::quantizeColors`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_modality.h#L331) · 推荐优化

每个像素仅更新自己的量化字节。

源码中的主要遍历范围为 `row_index < height`、`col_index < width`。

**批量操作**　对角度、颜色极值或法向分量并行分箱。

**验收**　比较阈值、箱号夹紧、零码和颜色相等。

## `ColorModality::filterQuantizedColors`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_modality.h#L354) · 推荐优化

固定模板可横跨多个窗口中心统计，同一中心的并列选择和边界条件保持不变。

源码中的主要遍历范围为 `row_index < height-1`、`col_index < width-1`。

**批量操作**　跨窗口中心同步统计有限种类的箱并择优。

**验收**　保持邻域大小、票数门槛和同票选择，区分箱号与位码。

## `SurfaceNormalModality::computeAndQuantizeSurfaceNormals`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/surface_normal_modality.h#L545) · 推荐优化

当前批次的输入在更新前已确定，分块计算局部贡献，保留冲突写入和下一轮依赖。

源码中的主要遍历范围为 `y < height`、`x < width`、`v <= y + smoothingSizeInt`、`u <= x + smoothingSizeInt`。

**批量操作**　跨列求深度差及法向量化结果。

**验收**　保留缺测判断、查表范围和边缘清零。

## `SurfaceNormalModality::computeAndQuantizeSurfaceNormals2`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/surface_normal_modality.h#L712) · 推荐优化

当前批次的输入在更新前已确定，分块计算局部贡献，保留冲突写入和下一轮依赖。

源码中的主要遍历范围为 `row_index < height`、`col_index < width`、`l_y < l_H - l_r - 1`、`l_x < l_W - l_r - 1`。

**批量操作**　跨列求深度差及法向量化结果。

**验收**　保留缺测判断、查表范围和边缘清零。

## `SurfaceNormalModality::quantizeSurfaceNormals`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/surface_normal_modality.h#L1350) · 推荐优化

每个像素仅更新自己的量化字节。

源码中的主要遍历范围为 `row_index < height`、`col_index < width`。

**批量操作**　对角度、颜色极值或法向分量并行分箱。

**验收**　比较阈值、箱号夹紧、零码和颜色相等。

## `SurfaceNormalModality::filterQuantizedSurfaceNormals`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/surface_normal_modality.h#L1392) · 推荐优化

固定模板可横跨多个窗口中心统计，同一中心的并列选择和边界条件保持不变。

源码中的主要遍历范围为 `row_index < height-2`、`col_index < width-2`。

**批量操作**　跨窗口中心同步统计有限种类的箱并择优。

**验收**　保持邻域大小、票数门槛和同票选择，区分箱号与位码。

## 本页定义

`recognition/include/pcl/recognition/color_gradient_dot_modality.h`

- [`template <typename PointInT> void pcl::ColorGradientDOTModality<PointInT>::computeMaxColorGradients ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_gradient_dot_modality.h#L163)，代表函数。

`recognition/include/pcl/recognition/color_gradient_modality.h`

- [`template <typename PointInT> void pcl::ColorGradientModality<PointInT>::computeGaussianKernel (const std::size_t kernel_size, const float sigma, std::vector <float> & kernel_values)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_gradient_modality.h#L288)，代表函数。
- [`template <typename PointInT> void pcl::ColorGradientModality<PointInT>::processInputData ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_gradient_modality.h#L334)，代表函数。
- [`template <typename PointInT> void pcl::ColorGradientModality<PointInT>::computeMaxColorGradients (const typename pcl::PointCloud<pcl::RGB>::ConstPtr & cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_gradient_modality.h#L740)，代表函数。
- [`template <typename PointInT> void pcl::ColorGradientModality<PointInT>::computeMaxColorGradientsSobel (const typename pcl::PointCloud<pcl::RGB>::ConstPtr & cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_gradient_modality.h#L827)，代表函数。
- [`template <typename PointInT> void pcl::ColorGradientModality<PointInT>::quantizeColorGradients ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_gradient_modality.h#L949)，代表函数。
- [`template <typename PointInT> void pcl::ColorGradientModality<PointInT>::filterQuantizedColorGradients ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_gradient_modality.h#L1012)，代表函数。

`recognition/include/pcl/recognition/color_modality.h`

- [`template <typename PointInT> void pcl::ColorModality<PointInT>::quantizeColors ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_modality.h#L331)，代表函数。
- [`template <typename PointInT> void pcl::ColorModality<PointInT>::filterQuantizedColors ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_modality.h#L354)，代表函数。

`recognition/include/pcl/recognition/surface_normal_modality.h`

- [`template <typename PointInT> void pcl::SurfaceNormalModality<PointInT>::computeAndQuantizeSurfaceNormals ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/surface_normal_modality.h#L545)，代表函数。
- [`template <typename PointInT> void pcl::SurfaceNormalModality<PointInT>::computeAndQuantizeSurfaceNormals2 ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/surface_normal_modality.h#L712)，代表函数。
- [`template <typename PointInT> void pcl::SurfaceNormalModality<PointInT>::quantizeSurfaceNormals ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/surface_normal_modality.h#L1350)，代表函数。
- [`template <typename PointInT> void pcl::SurfaceNormalModality<PointInT>::filterQuantizedSurfaceNormals ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/surface_normal_modality.h#L1392)，代表函数。
