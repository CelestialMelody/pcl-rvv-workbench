# 测量任务的标题与操作说明

**按测量 ID 填写**

- 每个测量 ID 对应一张表。`title` 填入详版图使用的 `{benchmark_title}`，`operation` 填入详版图与报告说明可用的 `{operation}`。以下是索引写回的文案[^source]<sup>,</sup>[^reader]。

```toml
[indexed_xyz_store]
title = "Indexed XYZ store"
operation = "One pass reads three contiguous float arrays and writes xyz to PointXYZI at unique byte offsets."
```

- 此处的 `operation` 描述一次完整遍历，从三个连续数组读取，再按唯一字节偏移写回点。修改后，在下一次报告生成或重绘时可看到新文案。核对任务定义和命令时可查四项测量说明[^reader]<sup>,</sup>[^bench-guide]。

## 参考资料

[^source]: [四个测量 ID 的 TOML 文案](../../../../../../../topic/common/rvv-point-kernel/perf/config/benchmarks.toml)
[^reader]: [标题读取及报告和绘图调用关系](../util/presentation.py.md)
[^bench-guide]: [四项测量的输入、输出与比较范围](../../../../../../topic/common/rvv-point-kernel/tutorial.md#性能程序的三种方法)
