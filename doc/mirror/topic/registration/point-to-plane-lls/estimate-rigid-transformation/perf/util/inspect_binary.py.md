# 核对最终程序的计算指令

perf-asm 传入交叉 nm（列出符号）、objdump（反汇编）及被检实现的版本。脚本导出公开调用所在函数、迭代器函数和候选方程函数[^source]。

```python
required = {"vlse32.v", "vmfle.vf", "vcpop.m", "vfmacc.vv", "vfredosum.vs"}
if args.version in ("v3", "v4"):
    required.add("vfwmacc.vv")
if args.version == "v4":
    required.update({"vfnmsac.vv", "vlsseg3e32.v"})
```

显式向量侧检查跨步加载、有限性比较、掩码计数、融合乘加和有序归约。双精度累加用扩宽乘加。默认候选另查单精度投影的融合负乘加和分段读取。直接构建时按 `TOPIC_ADOPTED_PATCH_VERSION` 选择对应指令检查。[复跑入口](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/run-command.md#检查性能程序)

## 参考资料

[^source]: [原文件](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/perf/util/inspect_binary.py)
