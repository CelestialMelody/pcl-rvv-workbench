# 邻域响应与尺度空间

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

仅合批一个固定窗口、邻居表或一层响应里的数值，保持邻域选择与抑制顺序。

对照空邻域、边界窗口、非有限法向及并列响应。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `HarrisKeypoint3D::calculateNormalCovar`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_3d.hpp#L102) · 推荐优化

点表确定后可复用一批分量形成各项贡献，间接读与保序归约计入整次成本。

源码中的遍历范围为 `neighbors`。

**批量操作**　并行累加邻居法向或坐标外积。

**验收**　保留有效性条件和归一，Harris3D 参照 SSE 的布局但以普通分支为准。

## `HarrisKeypoint3D::responseCurvature`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_3d.hpp#L438) · 推荐优化

坐标和曲率同下标配对，无须逐点构造再追加。

源码中的遍历范围为 `idx < input_->size()`。

**批量操作**　批量复制坐标并将曲率写成响应。

**验收**　比较完整输出顺序、宽高和无效曲率。

## `HarrisKeypoint6D::calculateCombinedCovar`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_6d.hpp#L75) · 推荐优化

点表确定后可复用一批分量形成各项贡献，间接读与保序归约计入整次成本。

源码中的遍历范围为 `neighbors`。

**批量操作**　并行累加邻居法向或坐标外积。

**验收**　保留有效性条件和归一，Harris3D 参照 SSE 的布局但以普通分支为准。

## `ISSKeypoint3D::getScatterMatrix`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/iss_3d.hpp#L164) · 推荐优化

点表确定后可复用一批分量形成各项贡献，间接读与保序归约计入整次成本。

源码中的主要遍历范围为 `nn_indices`、`i < 3`、`j < 3`。

**批量操作**　并行累加邻居法向或坐标外积。

**验收**　保留有效性条件和归一，Harris3D 参照 SSE 的布局但以普通分支为准。

## `SIFTKeypoint::computeScaleSpace`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/sift_keypoint.hpp#L210) · 暂缓优化

搜索后可能提前截断，指数成本与有效长度决定收益。

源码中的主要遍历范围为 `i_point < static_cast<int>(input.size())`、`i_scale < scales.size()`、`i_neighbor < nn_indices.size()`。

**批量操作**　同步计算多个邻点的尺度权重。

**复筛**　统计每尺度截断后的长度和指数输入，比较向量公式误差与峰值位置。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## 本页定义

`keypoints/include/pcl/keypoints/impl/harris_3d.hpp`

- [`template <typename PointInT, typename PointOutT, typename NormalT> void pcl::HarrisKeypoint3D<PointInT, PointOutT, NormalT>::calculateNormalCovar (const pcl::Indices& neighbors, float* coefficients) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_3d.hpp#L102)，代表函数。
- [`template <typename PointInT, typename PointOutT, typename NormalT> void pcl::HarrisKeypoint3D<PointInT, PointOutT, NormalT>::responseCurvature (PointCloudOut &output) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_3d.hpp#L438)，代表函数。

`keypoints/include/pcl/keypoints/impl/harris_6d.hpp`

- [`template <typename PointInT, typename PointOutT, typename NormalT> void pcl::HarrisKeypoint6D<PointInT, PointOutT, NormalT>::calculateCombinedCovar (const pcl::Indices& neighbors, float* coefficients) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_6d.hpp#L75)，代表函数。

`keypoints/include/pcl/keypoints/impl/iss_3d.hpp`

- [`template<typename PointInT, typename PointOutT, typename NormalT> void pcl::ISSKeypoint3D<PointInT, PointOutT, NormalT>::getScatterMatrix (const int& current_index, Eigen::Matrix3d &cov_m)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/iss_3d.hpp#L164)，代表函数。

`keypoints/include/pcl/keypoints/impl/sift_keypoint.hpp`

- [`template <typename PointInT, typename PointOutT> void pcl::SIFTKeypoint<PointInT, PointOutT>::computeScaleSpace ( const PointCloudIn &input, KdTree &tree, const std::vector<float> &scales, Eigen::MatrixXf &diff_of_gauss)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/sift_keypoint.hpp#L210)，代表函数。
