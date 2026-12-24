# input.hpp

[原文件](../../../../../../../../topic/sample_consensus/circle2d/select-within-distance/perf/include/input.hpp) · [运行入口](../../../../../../../../topic/sample_consensus/circle2d/select-within-distance/doc/run-command.md)

`Input` 对点号和云分别使用 12345 与 67890 两个种子。每次构造先计算冻结实验使用的完整参考缓冲区，保持原有内存分配和访问次序。`run` 只计 `timer.elapsed_ns(iterations,call)` 内的 selectWithinDistance，计时外生成摘要、校验和预热。`--check` 输出六列，`--measure` 仅允许真实设备。`total_ns` 为多次调用总纳秒数。

采集协议允许以 `方法:输入` 指定同一程序的不同排列。计时前检查确为全排列，执行 17 个规模的功能校验。三种顺序与三个目标比例合计 153 组。
