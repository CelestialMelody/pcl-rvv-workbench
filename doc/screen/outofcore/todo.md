# RVV 优化待办

[模块总览](report.md) · [推荐清单](recommended.md)

先核实共用计算，再按验证难度安排独立入口，同一行覆盖分析节的全部推荐角度。

| 顺序 | 代表函数 | 排序依据与依赖 | 状态 | 完成说明 |
| --- | --- | --- | --- | --- |
| 1 | [`outofcore::OutofcoreOctreeBaseNode::addDataToLeaf(AlignedPointTVector)`](analysis/partition.md#outofcoreoutofcoreoctreebasenodeadddatatoleafalignedpointtvector) | 可独立检查并行判盒并用三轴比较生成八分区编号 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 2 | [`outofcore::OutofcoreOctreeBaseNode::addDataToLeaf(vector<const PointT*>)`](analysis/partition.md#outofcoreoutofcoreoctreebasenodeadddatatoleafvectorconst-pointt) | 可独立检查并行判盒并用三轴比较生成八分区编号 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 3 | [`outofcore::OutofcoreOctreeBaseNode::subdividePoints`](analysis/partition.md#outofcoreoutofcoreoctreebasenodesubdividepoints) | 可独立检查并行判盒并用三轴比较生成八分区编号 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 4 | [`outofcore::OutofcoreOctreeBaseNode::queryBBIncludes`](analysis/partition.md#outofcoreoutofcoreoctreebasenodequerybbincludes) | 可独立检查对已读点批量判盒并压缩保留点 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 5 | [`outofcore::OutofcoreOctreeBaseNode::sortOctantIndices`](analysis/partition.md#outofcoreoutofcoreoctreebasenodesortoctantindices) | 可独立检查并行判盒并用三轴比较生成八分区编号 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 6 | [`outofcore::OutofcoreOctreeBaseNode::addDataAtMaxDepth`](analysis/partition.md#outofcoreoutofcoreoctreebasenodeadddataatmaxdepth) | 可独立检查对已读点批量判盒并压缩保留点 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
| 7 | [`outofcore::OutofcoreOctreeBaseNode::queryBBIncludes_subsample`](analysis/partition.md#outofcoreoutofcoreoctreebasenodequerybbincludes_subsample) | 可独立检查对已读点批量判盒并压缩保留点 | 待安排 | 待独立优化流程就绪并具备本项普通对照后启动。 |
