# RVV 优化待办

[模块总览](report.md) · [推荐清单](recommended.md)

先核实共用计算，再按验证难度安排独立入口，同一行覆盖分析节的全部推荐角度。

| 顺序 | 代表函数 | 排序依据与依赖 | 状态 | 完成说明 |
| --- | --- | --- | --- | --- |
| 1 | [`tracking::ParticleFilterTracker::genAliasTable`](analysis/alias.md#trackingparticlefiltertrackergenaliastable) | 输入与输出可单独构造，先验证合批生成缩放权重、初始编号并双向分组 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 2 | [`tracking::ParticleFilterTracker::normalizeWeight`](analysis/particles.md#trackingparticlefiltertrackernormalizeweight) | 可独立检查成批求权重极值、更新、求和再缩放 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 3 | [`tracking::ParticleFilterTracker::computeTransformedPointCloudWithNormal`](analysis/particles.md#trackingparticlefiltertrackercomputetransformedpointcloudwithnormal) | 先核对[`transformPointCloudWithNormals(cloud, Matrix4)`](../common/analysis/coordinates.md#transformpointcloudwithnormalscloud-matrix4)、[`getAngle3D(Vector4f)`](../common/analysis/angles.md#getangle3dvector4f)，再量本层增量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 4 | [`tracking::PyramidalKLTTracker::derivatives`](analysis/klt.md#trackingpyramidalklttrackerderivatives) | 可独立检查分块形成两行暂存差分并组合梯度 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 5 | [`tracking::PyramidalKLTTracker::downsample`](analysis/klt.md#trackingpyramidalklttrackerdownsample) | 可独立检查平滑后按映射下采样多列 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 6 | [`tracking::PyramidalKLTTracker::convolveRows`](analysis/klt.md#trackingpyramidalklttrackerconvolverows) | 可独立检查对相邻输出同步累加卷积核 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 7 | [`tracking::PyramidalKLTTracker::convolveCols`](analysis/klt.md#trackingpyramidalklttrackerconvolvecols) | 可独立检查对相邻输出同步累加卷积核 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 8 | [`tracking::PyramidalKLTTracker::spatialGradient`](analysis/klt.md#trackingpyramidalklttrackerspatialgradient) | 可独立检查分块插值窗口并归约梯度矩或残差向量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 9 | [`tracking::PyramidalKLTTracker::mismatchVector`](analysis/klt.md#trackingpyramidalklttrackermismatchvector) | 可独立检查分块插值窗口并归约梯度矩或残差向量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 10 | [`tracking::ParticleXYZRPY::weightedAverage`](analysis/particles.md#trackingparticlexyzrpyweightedaverage) | 可独立检查按粒子批量累计加权位置和角度分量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 11 | [`tracking::ParticleXYZR::weightedAverage`](analysis/particles.md#trackingparticlexyzrweightedaverage) | 可独立检查按粒子批量累计加权位置和角度分量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 12 | [`tracking::ParticleXYRPY::weightedAverage`](analysis/particles.md#trackingparticlexyrpyweightedaverage) | 可独立检查按粒子批量累计加权位置和角度分量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 13 | [`tracking::ParticleXYRP::weightedAverage`](analysis/particles.md#trackingparticlexyrpweightedaverage) | 可独立检查按粒子批量累计加权位置和角度分量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 14 | [`tracking::ParticleXYR::weightedAverage`](analysis/particles.md#trackingparticlexyrweightedaverage) | 可独立检查按粒子批量累计加权位置和角度分量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 15 | [`tracking::PyramidalKLTTracker::setPointsToTrack`](analysis/klt.md#trackingpyramidalklttrackersetpointstotrack) | 可独立检查对一批线性索引同时生成行列坐标 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 16 | [`tracking::PyramidalKLTTracker::computePyramids`](analysis/klt.md#trackingpyramidalklttrackercomputepyramids) | 可独立检查对已知强度类型批量抽取首层像素 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
