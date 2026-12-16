# 编译计数性能程序与反汇编

上层 `perf-build`、`perf-check` 和 `perf-asm` 将 `PROGRAM_NAME` 设为 `bench_count`。测量源与当前 PCL 的 `sample_consensus/src/sac_model_sphere.cpp` 分别编译。后者提供球模型的系数优化符号。

`verify` 传入 `--check`，`asm` 在最终 ELF 可执行程序中核对计数函数。命令和输出按源码版本与模式保存。

`SPHERE_INDEXED_LOAD` 指定 `PointXYZ` 应使用的取点指令，交给[反汇编检查](../util/inspect_binary.py.md)验证。

[原文件](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/perf/mk/bench.mk) · [复跑命令](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/run-command.md) · [源码教程](../../../../../../../topic/sample_consensus/sphere/count-within-distance/tutorial.md)
