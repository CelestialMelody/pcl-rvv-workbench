# RVV 优化待办

[模块总览](report.md) · [推荐清单](recommended.md)

先核实共用计算，再按验证难度安排独立入口，同一行覆盖分析节的全部推荐角度。

| 顺序 | 代表函数 | 排序依据与依赖 | 状态 | 完成说明 |
| --- | --- | --- | --- | --- |
| 1 | [`approximatePolygon`](analysis/polygon.md#approximatepolygon) | 可独立检查批量投影轮廓并反变换简化顶点 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 2 | [`approximatePolygon2D`](analysis/polygon.md#approximatepolygon2d) | 可独立检查批量寻找最远端点和区间最大偏差 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 3 | [`geometry::MeshBase::isEqualTopology`](analysis/mesh.md#geometrymeshbaseisequaltopology) | 可独立检查成批比较对应拓扑下标并归约不一致标志 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
