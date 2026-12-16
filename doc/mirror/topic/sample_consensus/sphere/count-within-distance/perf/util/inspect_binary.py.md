# 核对最终球模型机器码

`make perf-asm` 调用脚本，从 ELF 符号表找 `sphere_count_call` 和各 `countWithinDistance` 实现，并将相关函数的反汇编写进日志。

- `--indexed-load segment` 检查 `PointXYZ` 的 `vluxseg3ei32.v`。
- `--indexed-load fields` 检查三次 `vluxei32.v`。
- 两种读法都检查索引加载、两端的闭区间比较、掩码求交和统计指令。
- 观察普通模式的热点指令可核对是否发生自动向量化。

[原文件](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/perf/util/inspect_binary.py) · [复跑命令](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/run-command.md) · [源码教程](../../../../../../../topic/sample_consensus/sphere/count-within-distance/tutorial.md)
