# 性能对象和反汇编

[原文件](../../../../../../../../topic/common/rvv-math/atan2/perf/mk/bench.mk) · [运行入口](../../../../../../../../topic/common/rvv-math/atan2/doc/run-command.md)

perf-check 调用两个 ELF 的 --check。perf-asm 调用 inspect_binary.py 检查同一程序，日志按 BENCH 区分。

```text
PROGRAM_SOURCES := $(TOPIC_DIR)/perf/src/bench_math.cpp $(MATH_SOURCE)
```

## 三方法对照

MATH_REGISTER 只在对照任务生效，MATH_MIXED 进一步选择混合输入。直接包含所选 PCL 源码树中的 `common/include/pcl/common/impl/rvv_math.hpp`，要求已有 atan2 助手。 [执行 atan2-register 或 atan2-mixed](../../../../../../../../topic/common/rvv-math/atan2/doc/run-command.md#对照数组和寄存器)。
