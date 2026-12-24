# 编译两份计时程序并检查最终机器码


[查看原文件](../../../../../../../../topic/common/rvv-math/log/perf/mk/bench.mk) · [运行与核对](../../../../../../../../topic/common/rvv-math/log/doc/run-command.md)

根目标 `perf-build` 选择数组驱动与独立核。两个 ELF 放入 perf/log 下各自模式目录。perf-check 用 --check 校验，perf-asm 将最终 ELF 交给指令检查脚本。

```
PROGRAM_SOURCES := $(TOPIC_DIR)/perf/src/bench_math.cpp $(MATH_SOURCE)
```

`make perf-check` 让两份程序各以 `--check` 启动。普通程序只检查标准方法，另一份按方法表检查向量实现。查错时先对比同一长度的输入指纹，再看方法名和首个不同的位置。`perf-asm` 的参数是已链接的程序路径，能确认最终保留下来的调用或内联指令。

[继续阅读 perf/util/inspect_binary.py](../util/inspect_binary.py.md)
