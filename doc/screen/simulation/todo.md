# RVV 优化待办

[模块总览](report.md) · [推荐清单](recommended.md)

先核实共用计算，再按验证难度安排独立入口，同一行覆盖分析节的全部推荐角度。

| 顺序 | 代表函数 | 排序依据与依赖 | 状态 | 完成说明 |
| --- | --- | --- | --- | --- |
| 1 | [`simulation::RangeLikelihood::computeScores`](analysis/likelihood.md#simulationrangelikelihoodcomputescores) | 可独立检查按姿态块同时计算多个像素得分并有序归约 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 2 | [`simulation::RangeLikelihood::getPointCloud`](analysis/likelihood.md#simulationrangelikelihoodgetpointcloud) | 可独立检查对深度缓冲批量反投影并整理颜色 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 3 | [`simulation::RangeLikelihood::addNoise`](analysis/likelihood.md#simulationrangelikelihoodaddnoise) | 可独立检查分批裁剪并量化深度缓冲 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 4 | [`simulation::RangeLikelihood::computeLikelihoods`](analysis/likelihood.md#simulationrangelikelihoodcomputelikelihoods) | 可独立检查对取回的分数图分块累加姿态分数 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 5 | [`simulation::PointCloudModel::PointCloudModel`](analysis/vertices.md#simulationpointcloudmodelpointcloudmodel) | 可独立检查从点记录拆出坐标并归一化 RGB | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 6 | [`simulation::PolygonMeshModel::PolygonMeshModel`](analysis/vertices.md#simulationpolygonmeshmodelpolygonmeshmodel) | 先核对[`fromPCLPointCloud2`](../common/analysis/layout.md#frompclpointcloud2)，再量本层增量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
