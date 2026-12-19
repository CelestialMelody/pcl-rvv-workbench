# 性能程序的构建与复验

`perf-build`、`perf-check` 和 `perf-asm` 通过主题 Makefile 的子 Make 选择该入口。`FPFH_CHECK_PROFILE` 由 `perf-check` 展开到 `--check` 后，例如 `17 33 19 scattered`。每种编译模式从其定义的 PCL 实现头实例化加权函数，检查最终 ELF 的符号、正确性和指令。

[源码](../../../../../../../topic/features/fpfh/perf/mk/bench.mk) · [运行与检查](../../../../../../../topic/features/fpfh/doc/run-command.md)
