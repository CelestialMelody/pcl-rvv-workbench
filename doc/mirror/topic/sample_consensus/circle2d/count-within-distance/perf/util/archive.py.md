# archive.py

[原文件](../../../../../../../../topic/sample_consensus/circle2d/count-within-distance/perf/util/archive.py) · [运行入口](../../../../../../../../topic/sample_consensus/circle2d/count-within-distance/doc/run-command.md) · [报告](../../../../../../../topic/sample_consensus/circle2d/count-within-distance/report.md)

`normalize` 读取 sample.jsonl 和同目录 context.json，先检查完整长度和采样条件，再只取 `entry=count` 和所选 BENCH。逐条核实点数、调用数、热身、点号顺序、比例、命中、输入摘要、方法和轮号。主批每档六种顺位各一次。复测每种顺位两次。原始 v0 对应通用 compiler-auto-vec，v1 与 v2 都以 rvv 运行，分别映射为 fields 与 segment。每轮用同轮通用总纳秒除以各候选耗时。新副本独立落盘，不覆盖既有编号。
