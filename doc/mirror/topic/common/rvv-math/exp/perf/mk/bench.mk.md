# 计时程序的构建与检查

[原文件](../../../../../../../../topic/common/rvv-math/exp/perf/mk/bench.mk) · [运行步骤](../../../../../../../../topic/common/rvv-math/exp/doc/run-command.md)

主 Makefile 在 PROGRAM_NAME 为 bench_exp 时包含它。普通和 RVV 共用驱动、实验源和 libm，目标目录与测试隔离。perf-check 传 --check，perf-asm 传链接后的二进制。

```make
PROGRAM_SOURCES := $(TOPIC_DIR)/perf/src/bench_math.cpp $(MATH_SOURCE)
TOPIC_INCLUDE_DIRS := $(MATH_INCLUDES) $(ROOT)/util/lib/cpp
TOPIC_REQUIRED_FILES := $(MATH_FILES)
TOPIC_LDLIBS := -lm
TOPIC_BUILD_ROOT := $(TOPIC_BUILD_ROOT)/perf/$(BENCH)
```

## 三方法对照

MATH_REGISTER 只在对照任务生效，MATH_MIXED 进一步选择混合输入。直接包含所选 PCL 源码树中的 `common/include/pcl/common/impl/rvv_math.hpp`，要求已有 exp 助手。 [执行 exp-register 或 exp-mixed](../../../../../../../../topic/common/rvv-math/exp/doc/run-command.md#对照数组和寄存器)。
