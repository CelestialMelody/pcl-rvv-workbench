# 点字段的任务文案、终端报告和输出图

**输入和两种视图**

- `load_report_text(benchmark)` 读取和校验报告配置，用当前测量的 `operation` 展开 `notes`。列标题数量与输出列一一对应，上下文显示顺序来自配置[^source]<sup>,</sup>[^config]。
- `build_report(summary, context, text, *, orders=None, detail=False)` 返回终端库的 `Report`。默认每个规模一行，显示方法耗时中位数和同轮配对比值的中位数。`detail=True` 展开逐轮记录，并给出比值的最小值与最大值[^source]<sup>,</sup>[^output]。
- `orders` 供上下文显示实际的采集次序。`source_kind=synthetic` 的教学数据用 `SYNTHETIC FIXTURE`（合成夹具）标签，实板记录用 `Board benchmark`（板卡测量）[^source]。

**表格数值和颜色**

- 例如同规模的配对加速比范围为 0.9 到 1.1，表项显示 `0.9x..1.1x`。区间接触或跨过 `1x` 时用警示色，完全大于 `1x` 为正向色、完全小于 `1x` 为负向色、单个 `1x` 用默认颜色[^source]。
- 耗时及比值通常显示五位有效数字。若比值因舍入显示为 `1x`、实际却偏离 1，则保留能区分方向的数字。要核对这些比值的来源，可查报告读法与原始样本字段[^source]<sup>,</sup>[^guide]<sup>,</sup>[^output]。

**任务和绘图**

- 报告的操作说明与详版图的任务标题取自 `benchmarks.toml`。板卡工作流也从配置的任务键读取任务名[^source]<sup>,</sup>[^benchmark]。
- 离线 `plot` 把已核验的汇总、运行条件和目录交给 `presentation.plot()`。函数读取主题图配置并按点数排序。时间图把每点耗时换算为整次遍历或每 1,024 点，速度图沿用同轮配对比值[^source]<sup>,</sup>[^plot-config]。
- 例如 2,048 点时的 10 ns/点相当于整次遍历 0.02048 ms，或每 1,024 点 10.24 µs。共用绘图函数按同一倍率换算每轮值，以最小值和最大值画误差棒的两端，并把三个指标写成论文版和详版。合成夹具的图保留来源标签[^plots]<sup>,</sup>[^output]。

**点型与索引顺序**

- 若采样上下文提供 `indexed_input`，报告显示实际记录大小、字段偏移与顺序，操作说明和详版图任务标题也使用该输入。四种历史测量的记录沿用主题原有文案。

[共用检查](../../../../../util/lib/python/perf/config.py.md)核对表头、非空文案、时间单位和系列。点字段保留三张图、上下文显示顺序及每 1,024 点的归一化计算。

## 参考资料

[^source]: [报告文本验证、比值格式和数据行生成](../../../../../../../topic/common/rvv-point-kernel/perf/util/presentation.py)
[^config]: [报告文案与 Context 字段的维护位置](../../../../../../config/benchmark-report.md)
[^output]: [逐轮配对和跨轮汇总](../../../../../../output/perf.md#配对与汇总)
[^guide]: [完整记录、终端报告及图的读法](../../../../../../topic/common/rvv-point-kernel/tutorial.md#从样本到图)
[^benchmark]: [任务文案](../config/benchmarks.toml.md)
[^plot-config]: [绘图配置](../config/plot.toml.md)
[^plots]: [共用系列与双版式导出](../../../../../util/lib/python/perf/plotting.py.md)
