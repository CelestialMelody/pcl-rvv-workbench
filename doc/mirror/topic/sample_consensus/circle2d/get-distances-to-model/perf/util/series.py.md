# series.py

[原文件](../../../../../../../../topic/sample_consensus/circle2d/get-distances-to-model/perf/util/series.py) · [复跑](../../../../../../../../topic/sample_consensus/circle2d/get-distances-to-model/doc/run-command.md)

`plan` 固定每一档的六种方法排列。归档保留原部署和运行库记录。`aggregate` 从样本重算并检查顺位、点号、云与轮次，失败批次不产生可接受的 complete 上下文。原始记录、上下文及复算结果见 [命令页](../../../../../../../../topic/sample_consensus/circle2d/get-distances-to-model/doc/run-command.md)。

事件批在每个窗口与事件组合下，按轮次、方法保存 count、enabled_ns、running_ns 及 per_index。离线复算逐项比较，单独修改一个计数也会失败。
