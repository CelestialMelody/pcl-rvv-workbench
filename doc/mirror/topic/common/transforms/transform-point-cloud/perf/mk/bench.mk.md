# 性能构建与反汇编入口

主题 Makefile 用 `PROGRAM_NAME=bench_$(BENCH)` 导入本片段。`TRANSFORM_BENCHMARK` 选定性能程序的公开调用。QEMU 使用 `--check` 输出误差，`perf-asm` 传入交叉工具和最终二进制，保存公开调用及向量循环的反汇编。

[原文件](../../../../../../../../topic/common/transforms/transform-point-cloud/perf/mk/bench.mk) · [性能检查](../../../../../../../../topic/common/transforms/transform-point-cloud/doc/run-command.md)
