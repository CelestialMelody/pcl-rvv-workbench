# 性能构建与热点检查

主题入口为 `perf-build`、`perf-check` 和 `perf-asm` 读取本片段。它按版本、任务和编译模式建立性能程序。[原文件](../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/perf/mk/bench.mk)

## 选择保留率

```make
CLIP_DATA_FLAG := -DPLANE_CLIP_HIGH_RETENTION=$(if $(filter high-retention,$(BENCH)),1,0)
```

数据参数传给普通和 RVV 两侧。两份程序在同一任务下构造相同的云和阈值。`perf-asm` 反汇编最终链接的二进制文件。[运行与核对](../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/run-command.md#核对性能程序)
