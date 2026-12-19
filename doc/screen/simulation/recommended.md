# 推荐优化

本组共 6 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 推荐理由 |
| --- | --- | --- | --- |
| [`simulation::PolygonMeshModel::PolygonMeshModel`](analysis/vertices.md#simulationpolygonmeshmodelpolygonmeshmodel) | [`simulation/src/model.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/model.cpp#L113) | 按面下标聚集坐标并展开四通道颜色 | 消息解包后每个长面有独立顶点表，彩色分支可并行扩宽并除以 255，无色分支写固定红色。 |
| [`simulation::PointCloudModel::PointCloudModel`](analysis/vertices.md#simulationpointcloudmodelpointcloudmodel) | [`simulation/src/model.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/model.cpp#L205) | 从点记录拆出坐标并归一化 RGB | 在绘制前已有整云 XYZRGB，主机逐点拆出三坐标并将颜色除以 255，输出两组连续数组。 |
| [`simulation::RangeLikelihood::computeScores`](analysis/likelihood.md#simulationrangelikelihoodcomputescores) | [`simulation/src/range_likelihood.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L733) | 按姿态块同时计算多个像素得分并有序归约 | 代价函数选择在一次评分中相同，深度行和参考行可连续读取。 |
| [`simulation::RangeLikelihood::getPointCloud`](analysis/likelihood.md#simulationrangelikelihoodgetpointcloud) | [`simulation/src/range_likelihood.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L792) | 对深度缓冲批量反投影并整理颜色 | 每行像素共享相机参数，三维坐标可独立生成。 |
| [`simulation::RangeLikelihood::addNoise`](analysis/likelihood.md#simulationrangelikelihoodaddnoise) | [`simulation/src/range_likelihood.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L924) | 分批裁剪并量化深度缓冲 | 随机采样之后存在完整独立的向上取整扫描。 |
| [`simulation::RangeLikelihood::computeLikelihoods`](analysis/likelihood.md#simulationrangelikelihoodcomputelikelihoods) | [`simulation/src/range_likelihood.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L961) | 对取回的分数图分块累加姿态分数 | 着色器评分后仍有 CPU 聚合或缩小结果的最终汇总。 |

## 定义归属

### `simulation::PolygonMeshModel::PolygonMeshModel`

`simulation/src/model.cpp`

- 代表函数　[`pcl::simulation::PolygonMeshModel::PolygonMeshModel(GLenum mode, pcl::PolygonMesh::Ptr plg)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/model.cpp#L113)

### `simulation::PointCloudModel::PointCloudModel`

`simulation/src/model.cpp`

- 代表函数　[`pcl::simulation::PointCloudModel::PointCloudModel( GLenum mode, pcl::PointCloud<pcl::PointXYZRGB>::Ptr pc)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/model.cpp#L205)

### `simulation::RangeLikelihood::computeScores`

`simulation/src/range_likelihood.cpp`

- 代表函数　[`void pcl::simulation::RangeLikelihood::computeScores(float* reference, std::vector<float>& scores)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L733)

### `simulation::RangeLikelihood::getPointCloud`

`simulation/src/range_likelihood.cpp`

- 代表函数　[`void pcl::simulation::RangeLikelihood::getPointCloud( pcl::PointCloud<pcl::PointXYZRGB>::Ptr pc, bool make_global, const Eigen::Isometry3d& pose, bool organized) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L792)

### `simulation::RangeLikelihood::addNoise`

`simulation/src/range_likelihood.cpp`

- 代表函数　[`void pcl::simulation::RangeLikelihood::addNoise()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L924)

### `simulation::RangeLikelihood::computeLikelihoods`

`simulation/src/range_likelihood.cpp`

- 代表函数　[`void RangeLikelihood::computeLikelihoods( float* reference, std::vector<Eigen::Isometry3d, Eigen::aligned_allocator<Eigen::Isometry3d>> poses, std::vector<float>& scores)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/range_likelihood.cpp#L961)
