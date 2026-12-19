# 深度渲染后的 CPU 评分

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

simulation 需要 OpenGL 与 GLEW，以下只处理取回主存的数据，着色器与设备归约排除。

核对多姿态拼图、无效深度、每像素分数与各姿态总分。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `simulation::RangeLikelihood::computeScores`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L733) · 推荐优化

代价函数选择在一次评分中相同，深度行和参考行可连续读取。

源码中的主要遍历范围为 `row < rows_ * row_height_`、`col < cols_ * col_width_`。

**批量操作**　按姿态块同时计算多个像素得分并有序归约。

**验收**　逐个覆盖代价选择、重复参考图和跨列块边界，保留查表与特殊值。

## `simulation::RangeLikelihood::getPointCloud`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L792) · 推荐优化

每行像素共享相机参数，三维坐标可独立生成。

源码中的主要遍历范围为 `y < row_height_`、`x < col_width_`。

**批量操作**　对深度缓冲批量反投影并整理颜色。

**相关计算**　[`transformPointCloud(cloud, Matrix4)`](../../common/analysis/coordinates.md#transformpointcloudcloud-matrix4)。

**验收**　保留坐标系转换与传感器姿态，核对组织选项及无效点。

## `simulation::RangeLikelihood::addNoise`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L924) · 推荐优化

随机采样之后存在完整独立的向上取整扫描。

源码中的遍历范围为 `i < camera_width_ * camera_height_`。

**批量操作**　分批裁剪并量化深度缓冲。

**验收**　仅对原本小于一的位置按序取随机数，固定噪声序列比较 470 档量化。

## `simulation::RangeLikelihood::computeLikelihoods`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L961) · 推荐优化

着色器评分后仍有 CPU 聚合或缩小结果的最终汇总。

源码中的主要遍历范围为 `row < height_`、`col < width_`、`row < reduced_height`、`col < reduced_width`。

**批量操作**　对取回的分数图分块累加姿态分数。

**相关计算**　[`simulation::RangeLikelihood::computeScores`](likelihood.md#simulationrangelikelihoodcomputescores)。

**验收**　区分 compute_likelihood_on_cpu 与 aggregate_on_cpu，渲染和传输纳入总时间。

## 本页定义

`simulation/src/range_likelihood.cpp`

- [`void pcl::simulation::RangeLikelihood::computeScores(float* reference, std::vector<float>& scores)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L733)，代表函数。
- [`void pcl::simulation::RangeLikelihood::getPointCloud( pcl::PointCloud<pcl::PointXYZRGB>::Ptr pc, bool make_global, const Eigen::Isometry3d& pose, bool organized) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L792)，代表函数。
- [`void pcl::simulation::RangeLikelihood::addNoise()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L924)，代表函数。
- [`void RangeLikelihood::computeLikelihoods( float* reference, std::vector<Eigen::Isometry3d, Eigen::aligned_allocator<Eigen::Isometry3d>> poses, std::vector<float>& scores)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L961)，代表函数。
