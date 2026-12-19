# 遮挡筛选与模型点变换

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

对每个模型点使用本次固定的投影或平移参数。

检查非有限点、深度差等号、投影越界和原始点序。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `occlusion_reasoning::filter(ConstPtr, ConstPtr)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/hv/occlusion_reasoning.h#L71) · 推荐优化

像素坐标可并行形成，目标深度图只读。

源码中的遍历范围为 `i < to_be_filtered->size()`。

**批量操作**　分批投影、掩码读取有效深度并压缩原下标。

**验收**　先判边界再聚集，保留各入口对无效场景深度的判定，复制仍交原实现。

## `occlusion_reasoning::filter(Ptr, Ptr, check_invalid_depth)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/hv/occlusion_reasoning.h#L115) · 推荐优化

像素坐标可并行形成，目标深度图只读。

源码中的遍历范围为 `i < to_be_filtered->size()`。

**批量操作**　分批投影、掩码读取有效深度并压缩原下标。

**验收**　先判边界再聚集，保留各入口对无效场景深度的判定，复制仍交原实现。

## `occlusion_reasoning::getOccludedCloud`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/hv/occlusion_reasoning.h#L162) · 推荐优化

像素坐标可并行形成，目标深度图只读。

源码中的遍历范围为 `i < to_be_filtered->size()`。

**批量操作**　分批投影、掩码读取有效深度并压缩原下标。

**验收**　先判边界再聚集，保留各入口对无效场景深度的判定，复制仍交原实现。

## `occlusion_reasoning::ZBuffering::filter`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/hv/occlusion_reasoning.hpp#L76) · 推荐优化

像素坐标可并行形成，目标深度图只读。

源码中的遍历范围为 `i < model->size()`。

**批量操作**　分批投影、掩码读取有效深度并压缩原下标。

**验收**　先判边界再聚集，保留各入口对无效场景深度的判定，复制仍交原实现。

## `occlusion_reasoning::ZBuffering::computeDepthMap`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/hv/occlusion_reasoning.hpp#L110) · 推荐优化

当前批次的输入在更新前已确定，分块计算局部贡献，保留冲突写入和下一轮依赖。

源码中的主要遍历范围为 `*scene`、`i <(cx_ * cy_)`、`u <(cx_ - ws2)`、`v <(cy_ - ws2)`、`j <=(u + ws2)`。

**批量操作**　并行归约焦距范围并进行窗口深度选择。

**验收**　同像素争用的深度写入保序，平滑仅在读写缓冲分离时合批。

## `ism::ImplicitShapeModelEstimation::shiftCloud`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L1149) · 推荐优化

同一偏移量覆盖模型中的多个点。

源码中的遍历范围为 `point_it != in_cloud->points.end()`。

**批量操作**　跨点广播平移并更新三坐标。

**验收**　检查平移方向、原位更新和附加字段。

## `LineRGBD::computeTransformedTemplatePoints`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/linemod/line_rgbd.hpp#L593) · 推荐优化

同一偏移量覆盖模型中的多个点。

源码中的遍历范围为 `point_index < nr_points`。

**批量操作**　跨点广播平移并更新三坐标。

**验收**　检查平移方向、原位更新和附加字段。

## 本页定义

`recognition/include/pcl/recognition/hv/occlusion_reasoning.h`

- [`template<typename ModelT, typename SceneT> typename pcl::PointCloud<ModelT>::Ptr filter (typename pcl::PointCloud<SceneT>::ConstPtr & organized_cloud, typename pcl::PointCloud<ModelT>::ConstPtr & to_be_pcl::occlusion_reasoning::filtered, float f, float threshold)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/hv/occlusion_reasoning.h#L71)，代表函数。
- [`template<typename ModelT, typename SceneT> typename pcl::PointCloud<ModelT>::Ptr filter (typename pcl::PointCloud<SceneT>::Ptr & organized_cloud, typename pcl::PointCloud<ModelT>::Ptr & to_be_pcl::occlusion_reasoning::filtered, float f, float threshold, bool check_invalid_depth = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/hv/occlusion_reasoning.h#L115)，代表函数。
- [`template<typename ModelT, typename SceneT> typename pcl::PointCloud<ModelT>::Ptr pcl::occlusion_reasoning::getOccludedCloud (typename pcl::PointCloud<SceneT>::Ptr & organized_cloud, typename pcl::PointCloud<ModelT>::Ptr & to_be_filtered, float f, float threshold, bool check_invalid_depth = true)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/hv/occlusion_reasoning.h#L162)，代表函数。

`recognition/include/pcl/recognition/impl/hv/occlusion_reasoning.hpp`

- [`template<typename ModelT, typename SceneT> void pcl::occlusion_reasoning::ZBuffering<ModelT, SceneT>::filter (typename pcl::PointCloud<ModelT>::ConstPtr & model, pcl::Indices & indices_to_keep, float thres)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/hv/occlusion_reasoning.hpp#L76)，代表函数。
- [`template<typename ModelT, typename SceneT> void pcl::occlusion_reasoning::ZBuffering<ModelT, SceneT>::computeDepthMap (typename pcl::PointCloud<SceneT>::ConstPtr & scene, bool compute_focal, bool smooth, int wsize)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/hv/occlusion_reasoning.hpp#L110)，代表函数。

`recognition/include/pcl/recognition/impl/implicit_shape_model.hpp`

- [`template <int FeatureSize, typename PointT, typename NormalT> void pcl::ism::ImplicitShapeModelEstimation<FeatureSize, PointT, NormalT>::shiftCloud ( typename pcl::PointCloud<PointT>::Ptr in_cloud, Eigen::Vector3f shift_point)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L1149)，代表函数。

`recognition/include/pcl/recognition/impl/linemod/line_rgbd.hpp`

- [`template <typename PointXYZT, typename PointRGBT> void pcl::LineRGBD<PointXYZT, PointRGBT>::computeTransformedTemplatePoints ( const std::size_t detection_id, pcl::PointCloud<pcl::PointXYZRGBA> &cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/linemod/line_rgbd.hpp#L593)，代表函数。
