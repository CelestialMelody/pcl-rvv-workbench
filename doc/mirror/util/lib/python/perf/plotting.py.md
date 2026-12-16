# 板卡图的共用系列与导出

- 各主题的 `presentation.plot()` 用本主题的配置和已核对的汇总生成图。系列使用同一方法逐规模的中位数和观测范围。耗时换算要以同一倍率应用于点值和每轮观测。
- `series_from_summary()` 从逐轮统计构造系列。`series_from_bounds()` 使用已算好的中位数、最小值和最大值，例如两个 RVV 方法间的配对比值。
- 主题提供各图的坐标、标题、说明与参考线。`save_plots()` 用相同系列导出论文版和详版，默认使用 vecorge-plot 的单图入口。需要双子图的主题通过 `render` 传入自己的绘图函数。PNG、SVG 和 PDF 均先写入临时目录，再移到对应运行的 `plot/paper` 与 `plot/detail`。
- `save_boundary_scaling_plot()` 分别用离散坐标和实际规模呈现向量段边界及整体趋势。右侧默认取 2 的幂次档，也可由主题通过 `scaling_sizes` 传入实测规模，例如一百万。两侧无法覆盖全部档位时，使用一根实际规模轴保留全部样本。
- `save_plots()` 返回出图目录和 `paper_format` 所选的论文版图。`publish_report()` 从发布副本中去掉运行标识、源码提交和系数指纹，并清理本机路径及连接信息。原批次的报告和构建上下文保存这些信息。当调用方提供 `figure_directory` 时，图与简报分目录准备，再替换同批内容。[发布板卡证据](../../../../../output/perf.md#发布板卡证据)

[共用实现](../../../../../../util/lib/python/perf/plotting.py) · [图配置与统计](../../../../../config/benchmark-plot.md)
