# RVV 优化待办

[模块总览](report.md) · [推荐清单](recommended.md)

先核实共用计算，再按验证难度安排独立入口，同一行覆盖分析节的全部推荐角度。

| 顺序 | 代表函数 | 排序依据与依赖 | 状态 | 完成说明 |
| --- | --- | --- | --- | --- |
| 1 | [`search::BruteForce::getDistSqr`](analysis/brute.md#searchbruteforcegetdistsqr) | 多个路径共用，先建立逐项对照 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 2 | [`search::Search::sortResults`](analysis/ordering.md#searchsearchsortresults) | 多个路径共用，先建立逐项对照 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 3 | [`search::BruteForce::nearestKSearch`](analysis/brute.md#searchbruteforcenearestksearch) | 先核对[`search::BruteForce::getDistSqr`](analysis/brute.md#searchbruteforcegetdistsqr)，再量本层增量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 4 | [`search::BruteForce::radiusSearch`](analysis/brute.md#searchbruteforceradiussearch) | 先核对[`search::BruteForce::getDistSqr`](analysis/brute.md#searchbruteforcegetdistsqr)、[`search::Search::sortResults`](analysis/ordering.md#searchsearchsortresults)，再量本层增量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 5 | [`search::FlannSearch::convertInputToFlannMatrix`](analysis/index.md#searchflannsearchconvertinputtoflannmatrix) | 可独立检查并行检验默认表示并压缩有效坐标和映射 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 6 | [`search::OrganizedNeighbor::radiusSearch`](analysis/organized.md#searchorganizedneighborradiussearch) | 先核对[`search::Search::sortResults`](analysis/ordering.md#searchsearchsortresults)，再量本层增量 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 7 | [`search::KdTreeNanoflann::setUpTree`](analysis/index.md#searchkdtreenanoflannsetuptree) | 可独立检查并行检验默认表示并压缩有效坐标和映射 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 8 | [`search::OrganizedNeighbor::setInputCloud`](analysis/organized.md#searchorganizedneighborsetinputcloud) | 可独立检查按列批量判断有限坐标并直接生成掩码 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
