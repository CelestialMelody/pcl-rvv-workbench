# RVV 优化待办

[模块总览](report.md) · [推荐清单](recommended.md)

先核实共用计算，再按验证难度安排独立入口，同一行覆盖分析节的全部推荐角度。

| 顺序 | 代表函数 | 排序依据与依赖 | 状态 | 完成说明 |
| --- | --- | --- | --- | --- |
| 1 | [`detail::knn_search(C&)`](analysis/index.md#detailknn_searchc) | 多个路径共用，先建立逐项对照 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 2 | [`detail::knn_search(vector<Indices>&)`](analysis/index.md#detailknn_searchvectorindices) | 多个路径共用，先建立逐项对照 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 3 | [`detail::radius_search(C&)`](analysis/index.md#detailradius_searchc) | 多个路径共用，先建立逐项对照 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 4 | [`detail::radius_search(vector<Indices>&)`](analysis/index.md#detailradius_searchvectorindices) | 多个路径共用，先建立逐项对照 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 5 | [`KdTreeFLANN::convertCloudToArray(const PointCloud &cloud)`](analysis/index.md#kdtreeflannconvertcloudtoarrayconst-pointcloud-cloud) | 可独立检查并行检验默认表示并压缩有效坐标和映射 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 6 | [`KdTreeFLANN::convertCloudToArray(const PointCloud &cloud, const Indices &indices)`](analysis/index.md#kdtreeflannconvertcloudtoarrayconst-pointcloud-cloud-const-indices-indices) | 可独立检查并行检验默认表示并压缩有效坐标和映射 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
