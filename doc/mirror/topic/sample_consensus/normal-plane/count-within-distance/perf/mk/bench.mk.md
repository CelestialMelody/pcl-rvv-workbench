# 法线平面性能构建

主题 Makefile 通过本片段构建 `bench_<bench>`。给定角度的两项使用 `bench_precomputed_angle.cpp`，公开计数的四项使用 `bench_normal_plane.cpp`。两份程序共享输入生成、计时和结果检查。连续计数任务的宏让输入按连续记录存放并按序访问。[构建片段](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/perf/mk/bench.mk) · [主题运行命令](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/doc/run-command.md#验证性能程序)

```make
BENCH_SOURCE := $(if $(filter count-precomputed-angle%,$(BENCH)),bench_precomputed_angle,bench_normal_plane)
PROGRAM_SOURCES := $(TOPIC_DIR)/perf/src/$(BENCH_SOURCE).cpp
```

例如 `BENCH=count-precomputed-angle-ordered` 同时匹配预计算角度源码和 `%-ordered`，所以生成递增索引。性能程序在所选计数版本的 `perf/<bench>/<mode>/` 下构建。`perf-check` 在 QEMU 运行各模式的 `--check`，`perf-asm` 按模式和任务核对反汇编。普通基线只执行普通模式。[共用构建入口](../../Makefile.md) · [反汇编检查](../util/inspect_binary.py.md)
