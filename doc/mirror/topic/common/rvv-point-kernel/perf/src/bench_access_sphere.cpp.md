# 首轮球模型正式复跑

- 复用首轮 PointXYZ/PointXYZRGBNormal 夹具和实际点号，直接构建公开计数模板。普通、当前分段以及独立逐字段候选采用同一参考计算。
- 计划含原来的 6 组和 9 轮。此次补充实验保留历史实板记录，并通过这个可复用入口执行构建、QEMU、点号及实际热点核对。

[原文件](../../../../../../../topic/common/rvv-point-kernel/perf/src/bench_access_sphere.cpp)
