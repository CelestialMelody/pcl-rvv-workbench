# 核对最终程序的计算指令

perf-asm 传入交叉 nm（列出符号）、objdump（反汇编）及被检实现的版本。脚本按任务选取 `estimate_whole_cloud` 或 `estimate_indexed_pairs`，再导出公开重载、迭代器和候选取数与累加函数[^source]。

```python
required = {"vlse32.v", "vmfle.vf", "vcpop.m", "vfmacc.vv", "vfredosum.vs"}
if args.version in ("v3", "v4", "v5", "v6"):
    required.add("vfwmacc.vv")
if args.version in ("v4", "v5", "v6"):
    required.update({"vfnmsac.vv", "vlsseg3e32.v"})
if indexed and args.version in ("v5", "v6"):
    required.update({"vluxseg3ei32.v", "vle32.v", "vse32.v"})
```

显式向量侧检查跨步加载、有限性比较、掩码计数、融合乘加和有序归约。双精度累加用扩宽乘加。默认候选另查单精度投影的融合负乘加和分段读取。支持索引配对的向量实现还检查按索引分段收集和连续行数组的读写。脚本还识别共用的普通单行累加、普通求逆以及直接重算符号。仅整云向量化时，索引入口走迭代器，实际输入的公开分流另在独立诊断中核实。直接构建时按 `TOPIC_ADOPTED_PATCH_VERSION` 选择对应指令检查。[复跑入口](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/run-command.md#检查性能程序)

## 参考资料

[^source]: [原文件](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/perf/util/inspect_binary.py)
