# bench.mk

[原文件](../../../../../../../../topic/sample_consensus/circle2d/select-within-distance/perf/mk/bench.mk) · [运行入口](../../../../../../../../topic/sample_consensus/circle2d/select-within-distance/doc/run-command.md)

`PROGRAM_SOURCES` 仅编译 bench_select.cpp。头文件搜索本题 perf/include。`CIRCLE_BENCH` 指定未显式覆盖时的输入。`perf-asm` 即使命中构建缓存也创建日志目录，然后对最终程序执行 objdump。
