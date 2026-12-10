# 选点性能构建

`perf-build`、`perf-check` 和 `perf-asm` 由主题入口以 `PROGRAM_NAME=bench_$(BENCH)` 再调用 Make。`NORMAL_PLANE_SELECT_DENSE` 同时进入普通和 RVV 的编译命令。切换 `BENCH` 后两个模式读取同一类输入，并把程序和对象分开保存。

[原文件](../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/perf/mk/bench.mk) · [运行命令](../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/doc/run-command.md) · [检查最终 ELF](../util/inspect_binary.py.md)
