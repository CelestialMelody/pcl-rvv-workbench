# 核对球模型采样与汇总

主题使用公共 `BoardWorkflow` 组织分档、采集与落盘。采样前 `build_evidence` 核对两种模式的编译选项，并从依赖文件检查球模型声明、实现和 RVV 点字段助手的来源。

- 直编模式下，两侧都应读取 `PCL_SOURCE` 下的球模型声明和实现。
- 选择补丁版本时，向量侧应从本次构建副本读取这两个文件。

`check_outputs` 要求每条样本的 `inliers` 精确等于 `expected_inliers`，同一规模的结果也须一致。报告和图将每点纳秒换算成每次调用的微秒，并保存同轮比值的统计量。

- 绘图从记录的向量长度算出一批可处理的元素数。
- 近邻档用离散坐标展开，其余档位按真实规模绘制，右侧包含一百万索引。
- `build.xyz_load` 从实测程序的反汇编记录 `PointXYZ` 的索引加载指令。
- 直接编译 PCL 且记录分段读取时，图例为 `RVV, PCL segmented XYZ`。
- 缺少取点指令记录的旧直编批次保留 `RVV, PCL source`。
- 补丁批次的图例注明对应实现的特点，例如逐字段读取、按 z、y、x 累加。

[离线校验](../../../../../../util/lib/python/perf/workflow.py.md#核对批次版本)读取 `context.json` 的 `build.topic_version`，与请求的 `TOPIC_VERSION` 核对。报告与绘图复用 [presentation.py](presentation.py.md)，离线重印使用当前 TOML。时间图按配置换算，报告默认单位为微秒。

[原文件](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/perf/util/workflow.py) · [复跑命令](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/run-command.md) · [源码教程](../../../../../../../topic/sample_consensus/sphere/count-within-distance/tutorial.md)
