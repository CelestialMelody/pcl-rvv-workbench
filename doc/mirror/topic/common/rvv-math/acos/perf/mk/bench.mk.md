# 两个性能范围的构建规则

- 由主题 Makefile 在选择 `bench_<bench>` 后加载。声明性能驱动和数学核，并用 `MATH_BENCH_ACUTE` 决定作用范围。
- `perf-check` 委托子 Make 运行两个模式的 `--check`，`perf-asm` 委托检查最终 ELF 符号和向量指令。两种范围的二进制分别在 `perf/acos/` 与 `perf/acute/`。

`BENCH=acute` 时，`ACUTE_LAYOUT=staggered` 是默认选项，两个编译模式都定义 `MATH_STAGGERED_COLUMNS`。选 `independent` 时保留独立分配，其他值会报错。单列任务保持原布局。

[原文件](../../../../../../../../topic/common/rvv-math/acos/perf/mk/bench.mk) · [源码教程](../../../../../../../topic/common/rvv-math/acos/tutorial.md) · [运行命令](../../../../../../../../topic/common/rvv-math/acos/doc/run-command.md) · [文件索引](../../README.md)
