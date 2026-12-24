# evidence.py

[原文件](../../../../../../../../topic/sample_consensus/circle2d/select-within-distance/perf/util/evidence.py) · [运行入口](../../../../../../../../topic/sample_consensus/circle2d/select-within-distance/doc/run-command.md) · [报告](../../../../../../../topic/sample_consensus/circle2d/select-within-distance/report.md)

`build` 检查目标核空闲时间、两侧编译与依赖、选定版本的加载指令。`outputs` 按索引数和目标比例计算预期命中数，要求 cloud_digest 与 index_digest 在同一档一致。`offline` 先检查完成状态与版本。全程序指令检查仍需结合热点位置和执行轨迹。
