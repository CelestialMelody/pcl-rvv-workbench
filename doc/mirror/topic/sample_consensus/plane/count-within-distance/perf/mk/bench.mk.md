# 测量构建与热点检查

由主题 Makefile 的 `perf-build`、`perf-check`、`perf-asm` 子调用加载。`BENCH` 作为编译参数选定一个索引分布，按 `perf/<BENCH>` 分离产物。`perf-asm` 调用 `inspect_binary.py` 核对最终程序。

[源文件](../../../../../../../../topic/sample_consensus/plane/count-within-distance/perf/mk/bench.mk) · [运行命令](../../../../../../../../topic/sample_consensus/plane/count-within-distance/doc/run-command.md)
