# 暂缓优化

本组共 5 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 暂缓原因 |
| --- | --- | --- | --- |
| [`ColorGradientModality::computeGaussianKernel`](analysis/gradient.md#colorgradientmodalitycomputegaussiankernel) | [`recognition/include/pcl/recognition/color_gradient_modality.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_gradient_modality.h#L288) | 长核指数生成和统一缩放 | 小核已有预设路径，长核需要逐项指数 |
| [`GlobalHypothesesVerification::getTotalBadInformation`](analysis/votes.md#globalhypothesesverificationgettotalbadinformation) | [`recognition/include/pcl/recognition/hv/hv_go.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/hv/hv_go.h#L406) | 批量累计模型外点加权量 | 模型指针分散，转换与点乘可能受读取延迟限制 |
| [`GeometricConsistencyGrouping::clusterCorrespondences`](analysis/grouping.md#geometricconsistencygroupingclustercorrespondences) | [`recognition/include/pcl/recognition/impl/cg/geometric_consistency.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/cg/geometric_consistency.hpp#L56) | 固定待测对应后分批比较当前一致集的距离差 | 外层决定是否扩充集合，检查一个候选时成员不变，但首次超过门限就能退出。 |
| [`features::ISMVoteList::shiftMean`](analysis/shape.md#featuresismvotelistshiftmean) | [`recognition/include/pcl/recognition/impl/implicit_shape_model.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L233) | 批处理邻域权重或聚类距离更新后的连续统计 | 搜索、随机中心选择和共享距离以外的工作占比待查。 |
| [`features::ISMVoteList::getDensityAtPoint`](analysis/shape.md#featuresismvotelistgetdensityatpoint) | [`recognition/include/pcl/recognition/impl/implicit_shape_model.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L260) | 批处理邻域权重或聚类距离更新后的连续统计 | 搜索、随机中心选择和共享距离以外的工作占比待查。 |

## 定义归属

### `ColorGradientModality::computeGaussianKernel`

`recognition/include/pcl/recognition/color_gradient_modality.h`

- 代表函数　[`template <typename PointInT> void pcl::ColorGradientModality<PointInT>::computeGaussianKernel (const std::size_t kernel_size, const float sigma, std::vector <float> & kernel_values)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/color_gradient_modality.h#L288)

### `GlobalHypothesesVerification::getTotalBadInformation`

`recognition/include/pcl/recognition/hv/hv_go.h`

- 代表函数　[`float pcl::GlobalHypothesesVerification::getTotalBadInformation(std::vector<RecognitionModelPtr> & recog_models)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/hv/hv_go.h#L406)

### `GeometricConsistencyGrouping::clusterCorrespondences`

`recognition/include/pcl/recognition/impl/cg/geometric_consistency.hpp`

- 代表函数　[`template<typename PointModelT, typename PointSceneT> void pcl::GeometricConsistencyGrouping<PointModelT, PointSceneT>::clusterCorrespondences (std::vector<Correspondences> &model_instances)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/cg/geometric_consistency.hpp#L56)

### `features::ISMVoteList::shiftMean`

`recognition/include/pcl/recognition/impl/implicit_shape_model.hpp`

- 代表函数　[`template <typename PointT> Eigen::Vector3f pcl::features::ISMVoteList<PointT>::shiftMean (const Eigen::Vector3f& snap_pt, const double in_sigma_dist)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L233)

### `features::ISMVoteList::getDensityAtPoint`

`recognition/include/pcl/recognition/impl/implicit_shape_model.hpp`

- 代表函数　[`template <typename PointT> double pcl::features::ISMVoteList<PointT>::getDensityAtPoint ( const PointT &point, double sigma_dist)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/implicit_shape_model.hpp#L260)
