# 性能程序构建规则

主题 Makefile 按 `BENCH` 选择点型或配对负载后纳入本文件。每种模式的对象和二进制写入当前版本及任务目录。板卡采集使用该批独立的构建根[^source]。

```make
LLS_BENCH_FLAG := $(call sh_quote,-DLLS_BENCHMARK="$(BENCH)")
override MODE_FLAGS_compiler-auto-vec += $(LLS_BENCH_FLAG)
override MODE_FLAGS_rvv += $(LLS_BENCH_FLAG)
```

两种模式用同一个任务选择宏和同一项工作负载。perf-asm 将最终程序的公开调用和被调累加函数写入各模式的反汇编日志。[复跑入口](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/run-command.md#检查性能程序)

## 参考资料

[^source]: [原文件](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/perf/mk/bench.mk)
