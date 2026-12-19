# 模态掩码与扩散

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

按行对齐字节图，输入输出重叠时沿用普通循环。

对照全空、全满、孤点、相邻异码及奇数宽度的边界。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `ColorGradientModality::erode`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_gradient_modality.h#L1082) · 推荐优化

每个窗口只读相邻标记，可用掩码组合。

源码中的主要遍历范围为 `row_index < height-1`、`col_index < width-1`。

**批量操作**　按相邻行的多个位置同时判断腐蚀条件。

**验收**　按各自邻接方向检查输出码值与未访问边界。

## `MaskMap::getDifferenceMask`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/src/mask_map.cpp#L58) · 推荐优化

std::transform 的双输入均连续且谓词固定，可一次生成多个字节。

两幅等宽高掩码交给二元 std::transform，比较的是完整字节是否相等，不能直接把异或字节当作输出。

**批量操作**　对两张掩码并行比较生成差异图。

**验收**　相同写零，不同写 255，检查 char 符号位。

## `MaskMap::erode`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/src/mask_map.cpp#L76) · 推荐优化

每个窗口只读相邻标记，可用掩码组合。

源码中的主要遍历范围为 `row_index < height_ - 1`、`col_index < width_ - 1`。

**批量操作**　按相邻行的多个位置同时判断腐蚀条件。

**验收**　按各自邻接方向检查输出码值与未访问边界。

## `QuantizedMap::spreadQuantizedMap`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/src/quantizable_modality.cpp#L80) · 推荐优化

同一偏移上的多列连续，窗口内可并行合并标志。

源码中的主要遍历范围为 `row_index < height-spreading_size-1`、`col_index < width-spreading_size-1`、`spreading_index < spreading_size`。

**批量操作**　横纵两遍按位或扩展量化码。

**验收**　保持两遍次序和半窗口偏移。

## 本页定义

`recognition/include/pcl/recognition/color_gradient_modality.h`

- [`template <typename PointInT> void pcl::ColorGradientModality<PointInT>::erode (const pcl::MaskMap & mask_in, pcl::MaskMap & mask_out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_gradient_modality.h#L1082)，代表函数。

`recognition/src/mask_map.cpp`

- [`pcl::MaskMap pcl::MaskMap::getDifferenceMask(const MaskMap& mask0, const MaskMap& mask1)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/src/mask_map.cpp#L58)，代表函数。
- [`void pcl::MaskMap::erode(MaskMap& eroded_mask) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/src/mask_map.cpp#L76)，代表函数。

`recognition/src/quantizable_modality.cpp`

- [`void pcl::QuantizedMap::spreadQuantizedMap (const QuantizedMap & input_map, QuantizedMap & output_map, const std::size_t spreading_size)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/src/quantizable_modality.cpp#L80)，代表函数。
