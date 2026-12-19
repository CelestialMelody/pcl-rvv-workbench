# 模板响应与匹配

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

LINEMOD 的能量图构造、按步长线性化、模板累加和最后判峰分开核对。

比较每个位置的分值、模板号、尺度和检测次序，覆盖字节和溢出。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `DOTMOD::detectTemplates`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/src/dotmod.cpp#L108) · 推荐优化

子图与模板都是连续字节，逐位与后可按掩码计数，响应表另有独立阈值扫描。

**批量操作**　按字节判交计数，再缩放各模板得分并保序追加检测。

[建模板](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/src/dotmod.cpp#L81)按行铺平字节，[子图](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/quantized_map.h#L67)也返回连续副本。

可按行读取原图减少临时复制，另测只改复制的基线。

每批统计按位与非零的字节数，每字节至多一次命中。

跨模态累计能保证 float 逐次加一精确时才用整数计数替代，否则回退。

缩放分母只有水平箱数乘垂直箱数，响应严格大于阈值才按行、列、模板顺序追加。

保留小于界的窗口终点，best_response 只有局部更新，无可见输出。

**验收**　固定有效尺寸、非零 bin_size 和模板长度，逐窗对照多模态得分、严格大于、预填输出、模板编号和坐标。

## `LINEMOD::matchTemplates`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/src/linemod.cpp#L116) · 推荐优化

固定特征偏移对应连续得分段，现有 SSE2 提供字节并行参考。

源码中的主要遍历范围为 `modality_index < nr_modalities`、`bin_index < nr_bins`、`index < width*height`、`map_row < step_size`、`map_col < step_size`。

先拆能量图的逐码计算，再处理线性化后的累加，SSE2 的 _mm_add_epi8 仅说明可以成组处理，回绕与普通分支的累加类型需分开核对。

**批量操作**　跨位置生成能量图并累加线性化模板响应。

**验收**　按普通分支核对步长八的相位、尾部、累加宽度、最大值和阈值，保留检测抑制与尺度枚举。

## `LINEMOD::detectTemplates`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/src/linemod.cpp#L363) · 推荐优化

固定特征偏移对应连续得分段，现有 SSE2 提供字节并行参考。

源码中的主要遍历范围为 `modality_index < nr_modalities`、`bin_index < nr_bins`、`index < width*height`、`map_row < step_size`、`map_col < step_size`。

先拆能量图的逐码计算，再处理线性化后的累加，SSE2 的 _mm_add_epi8 仅说明可以成组处理，回绕与普通分支的累加类型需分开核对。

**批量操作**　跨位置生成能量图并累加线性化模板响应。

**验收**　按普通分支核对步长八的相位、尾部、累加宽度、最大值和阈值，保留检测抑制与尺度枚举。

## `LINEMOD::detectTemplatesSemiScaleInvariant`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/src/linemod.cpp#L822) · 推荐优化

固定特征偏移对应连续得分段，现有 SSE2 提供字节并行参考。

源码中的主要遍历范围为 `modality_index < nr_modalities`、`bin_index < nr_bins`、`index < width*height`、`map_row < step_size`、`map_col < step_size`。

先拆能量图的逐码计算，再处理线性化后的累加，SSE2 的 _mm_add_epi8 仅说明可以成组处理，回绕与普通分支的累加类型需分开核对。

**批量操作**　跨位置生成能量图并累加线性化模板响应。

**验收**　按普通分支核对步长八的相位、尾部、累加宽度、最大值和阈值，保留检测抑制与尺度枚举。

## 本页定义

`recognition/src/dotmod.cpp`

- [`void pcl::DOTMOD::detectTemplates (const std::vector<DOTModality*> & modalities, const float template_response_threshold, std::vector<DOTMODDetection> & detections, const std::size_t bin_size ) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/src/dotmod.cpp#L108)，代表函数。

`recognition/src/linemod.cpp`

- [`void pcl::LINEMOD::matchTemplates (const std::vector<QuantizableModality*> & modalities, std::vector<LINEMODDetection> & detections) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/src/linemod.cpp#L116)，代表函数。
- [`void pcl::LINEMOD::detectTemplates (const std::vector<QuantizableModality*> & modalities, std::vector<LINEMODDetection> & detections) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/src/linemod.cpp#L363)，代表函数。
- [`void pcl::LINEMOD::detectTemplatesSemiScaleInvariant ( const std::vector<QuantizableModality*> & modalities, std::vector<LINEMODDetection> & detections, const float min_scale, const float max_scale, const float scale_multiplier) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/src/linemod.cpp#L822)，代表函数。
