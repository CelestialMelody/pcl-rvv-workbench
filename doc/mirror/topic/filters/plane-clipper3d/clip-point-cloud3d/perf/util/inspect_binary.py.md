# 性能热点反汇编

`perf-asm` 调用此脚本读取最终性能程序的符号，取出裁剪公开入口和生成的热点。[原文件](../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/perf/util/inspect_binary.py)

## 核对压紧写回

```python
compaction = ("vmfge.vf", "vid.v", "vadd.vx", "vcompress.vm", "vcpop.m", "vse32.v")
kernels = [body for body in bodies if all(op in body for op in compaction)]
```

- 两种模式均输出热点反汇编，带独立普通回退的补丁重放和当前直接源码同时输出生成的 `clipPointCloud3DStandard` 成员。
- 普通侧允许编译器自动向量化。
- 对按布局读取的整云实现和直接源码的 `PointXYZ` 性能程序，检查一条 `vlsseg3e32.v` 和两条 `vfmacc.vf`。
- 包含子集索引分流的构建还检查 `vle32.v` 读取索引、`vluxseg3ei32.v` 加载 XYZ、两次融合乘加、掩码压紧和原点号写回。
- 对原始整云分流和增加回退检查后的两种逐字段实现，检查三条 `vlse32.v` 和两条 `vfmacc.vf`。[运行与核对](../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/run-command.md#核对性能程序)
