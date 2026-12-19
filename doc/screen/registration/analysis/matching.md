# 投影匹配与变换

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

一次匹配中源变换、相机或参考点固定，按块处理候选后按序输出。

核对坐标偏移、无效点、重复对应与边界距离。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `registration::CorrespondenceEstimationOrganizedProjection::determineCorrespondences`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/correspondence_estimation_organized_projection.hpp#L76) · 推荐优化

组织图可直接按投影下标读取，无需逐点遍历搜索树。

源码中的遍历范围为 `(*indices_)`。

**批量操作**　批量投影源点、检查图像范围并生成对应。

**验收**　先屏蔽越界再访问目标，检查深度、舍入、距离和对应顺序。

## `registration::FPCSInitialAlignment::bruteForceCorrespondences`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/ia_fpcs.hpp#L585) · 推荐优化

内循环中候选间没有写依赖，可合并阈值测试。

源码中的主要遍历范围为 `it_out != it_out_e`、`it_in != it_in_e`。

**批量操作**　固定一个端点后批量检查点对距离和法向。

**验收**　保留成对追加方向、法向选项及返回状态。

## `IterativeClosestPoint::transformCloud`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/icp.hpp#L50) · 推荐优化

同一矩阵用于整云，多次小 memcpy 可由跨步访问替代。

源码中的遍历范围为 `i < input.size()`。

**批量操作**　批量变换按字段偏移读取的坐标和可选法向。

**验收**　保留无效点跳过和法向不平移，测试原地处理及缺法向。

## 本页定义

`registration/include/pcl/registration/impl/correspondence_estimation_organized_projection.hpp`

- [`template <typename PointSource, typename PointTarget, typename Scalar> void pcl::registration::CorrespondenceEstimationOrganizedProjection<PointSource, PointTarget, Scalar>::determineCorrespondences(pcl::Correspondences& correspondences, const double max_distance)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/correspondence_estimation_organized_projection.hpp#L76)，代表函数。

`registration/include/pcl/registration/impl/ia_fpcs.hpp`

- [`template <typename PointSource, typename PointTarget, typename NormalT, typename Scalar> int pcl::registration::FPCSInitialAlignment<PointSource, PointTarget, NormalT, Scalar>::bruteForceCorrespondences(int idx1, int idx2, pcl::Correspondences& pairs)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/ia_fpcs.hpp#L585)，代表函数。

`registration/include/pcl/registration/impl/icp.hpp`

- [`template <typename PointSource, typename PointTarget, typename Scalar> void pcl::IterativeClosestPoint<PointSource, PointTarget, Scalar>::transformCloud( const PointCloudSource& input, PointCloudSource& output, const Matrix4& transform)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/icp.hpp#L50)，代表函数。
