# 分块按索引取对与双精度正规方程

本补丁以普通 PCL 模板实现为基线，让整云和三个索引重载共享分块行缓存[^source]。对应表按 `sizeof(Correspondence)` 读取各列点号，索引列表直接读取连续点号。源和目标分别按实际点记录大小将点号变为 uint32 字节偏移。相邻字段用索引分段收集，有间隔字段分别收集。源侧索引的目标云按记录步长读取。点号及法线保持原配对次序。

`loadPointToPlaneLLSIndexedReductionVectors` 复用整云先投影再相减的单精度建行逻辑。一次收集有效通道数与 `f32m1` 相同，公共 `indexed_load3_f32m2` 返回的低寄存器用于建行。每个块最多缓存 64 行，保存叉积的三项、残差投影及三项法线。Jupiter 的 VLEN 为 256 位，对应每块至多八个向量批、共 64 行（1,792 字节有效字段）。整云也使用这一容量，同一块只加载并过滤一次。四组正规方程乘加分别从该块读取所需字段，并使用 `vfwmacc` 扩宽到双精度。

`PointToPlaneLLSRowBlock` 只存当前分块的七个单精度字段。点对有效性在准备阶段计数，分组累加时沿用已滤掉无效贡献的行字段。整云继续按连续记录加载并共享原计算公式与累加组。

`pointToPlaneLLSIndexedRangeSupported` 按索引侧检查原云大小，同时检查 64 对门槛及最大向量批长。源侧索引的连续目标只按记录步长读取。公共助手需要实际点型为标准布局、字段和记录对齐，注册 POD 的布局检查之外再核对实际类型。索引要求 32 位，矩阵要求 `float`。调试损失日志或拒绝向量方程时从原始配对进入普通迭代器，候选矩阵通过有限性检查后才写出。

[索引配对运行](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/run-command.md#索引配对重载) · [三种公开重载验收](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/test-command.md#索引配对重载)

## 参考资料

[^source]: [实现头补丁](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/patch/v5/transformation_estimation_point_to_plane_lls.hpp.patch)
