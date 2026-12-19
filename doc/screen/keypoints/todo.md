# RVV 优化待办

[模块总览](report.md) · [推荐清单](recommended.md)

先核实共用计算，再按验证难度安排独立入口，同一行覆盖分析节的全部推荐角度。

| 顺序 | 代表函数 | 排序依据与依赖 | 状态 | 完成说明 |
| --- | --- | --- | --- | --- |
| 1 | [`HarrisKeypoint2D::computeSecondMomentMatrix`](analysis/harris.md#harriskeypoint2dcomputesecondmomentmatrix) | 多个路径共用，先建立逐项对照 | 待安排 | 可复用稠密内区跨中心累加三个矩的做法，尚未接入。先复验梯度、裁边、尾块和非稠密回退，再供四种响应复筛。 |
| 2 | [`HarrisKeypoint3D::calculateNormalCovar`](analysis/response.md#harriskeypoint3dcalculatenormalcovar) | 可独立检查并行累加邻居法向或坐标外积 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 3 | [`HarrisKeypoint3D::responseCurvature`](analysis/response.md#harriskeypoint3dresponsecurvature) | 可独立检查批量复制坐标并将曲率写成响应 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 4 | [`HarrisKeypoint6D::calculateCombinedCovar`](analysis/response.md#harriskeypoint6dcalculatecombinedcovar) | 可独立检查并行累加邻居法向或坐标外积 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 5 | [`ISSKeypoint3D::getScatterMatrix`](analysis/response.md#isskeypoint3dgetscattermatrix) | 可独立检查并行累加邻居法向或坐标外积 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 6 | [`AgastKeypoint2D::detectKeypoints(PointCloudOut &output)`](analysis/image.md#agastkeypoint2ddetectkeypointspointcloudout-output) | 可独立检查成批从点记录提取检测器图像 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 7 | [`BriskKeypoint2D::detectKeypoints`](analysis/image.md#briskkeypoint2ddetectkeypoints) | 可独立检查成批从点记录提取检测器图像 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 8 | [`TrajkovicKeypoint2D::detectKeypoints`](analysis/image.md#trajkovickeypoint2ddetectkeypoints) | 可独立检查跨窗口中心并行计算方向差与角点响应 | 待安排 |  |
| 9 | [`TrajkovicKeypoint3D::detectKeypoints`](analysis/image.md#trajkovickeypoint3ddetectkeypoints) | 可独立检查跨窗口中心并行计算方向差与角点响应 | 待安排 |  |
| 10 | [`AgastKeypoint2D::detectKeypoints(PointCloud<PointUV> &output)`](analysis/image.md#agastkeypoint2ddetectkeypointspointcloudpointuv-output) | 可独立检查成批从点记录提取检测器图像 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 11 | [`NarfKeypoint::calculateSparseInterestImage`](analysis/narf.md#narfkeypointcalculatesparseinterestimage) | 多个路径共用，先建立逐项对照 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 12 | [`NarfKeypoint::calculateInterestPoints`](analysis/narf.md#narfkeypointcalculateinterestpoints) | 先核对[`NarfKeypoint::calculateSparseInterestImage`](analysis/narf.md#narfkeypointcalculatesparseinterestimage)，再量本层增量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
