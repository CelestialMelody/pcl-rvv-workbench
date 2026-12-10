# 性能样本配对计算

## 分组与配对

- `summarize(lines, *, benchmark, baseline, candidates)` 读取一次采集的 JSONL（逐行 JSON）样本。调用方提供测量任务、基线和候选方法，由库按 `points`、`iterations`、`warmup` 分组，再按轮号和方法记下 `total_ns`[^summary-lib]<sup>,</sup>[^output-format]。
- 库要求方法名互异、候选非空且样本均属于所选测量任务。重复记录报告源行号，缺少同轮方法时报告该组条件、轮号和缺项。输入异常由主机工具处理[^summary-lib]<sup>,</sup>[^summary-command]。

## 计算同轮比值

- `_group_summary()` 使用同一轮的总纳秒数计算每点耗时与候选的加速比。以下是加入本轮数据的片段[^summary-lib]。

```python
        pairs.append({
            'round': number,
            'ns_per_point': {m: times[m] / (points * iterations) for m in methods},
            'speedup': {m: times[baseline] / times[m] for m in candidates},
        })
```

- 例如一轮中两种方法都遍历 1,024 点四次，基线和候选分别用时 81,920 与 40,960 纳秒。两者每点耗时分别为 20 和 10 纳秒，该轮加速比为 2。函数保留逐轮值，并对各方法的每点耗时和候选加速比分别取中位数。返回值可直接写成 JSON[^summary-lib]<sup>,</sup>[^output-format]。

## 参考资料

[^summary-lib]: [样本读取、分组和配对统计源码](../../../../../../util/lib/python/perf/summary.py)
[^output-format]: [配对范围与样本、汇总字段](../../../../../output/perf.md#配对与汇总)
[^summary-command]: [离线汇总入口及写入行为](../../../perf/summarize.py.md)
