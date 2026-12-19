# 实际近邻点号捕获

- 使用 PCL 的 PCD 加载与 `KdTreeFLANN<PointXYZ>::nearestKSearch`，在实际 PCD 的有限点中等间距取 2,048 个查询，k=32，保留每个查询返回的邻居次序。
- 输出一个小端二进制文件，依次包含原云 XYZ、实际邻居序列及查询点号。该文件供原语回放，不把近邻搜索本身的耗时计入读取测试。

[原文件](../../../../../../../topic/common/rvv-point-kernel/perf/src/capture_access_neighbors.cpp)
