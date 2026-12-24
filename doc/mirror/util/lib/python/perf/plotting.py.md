# 板卡图的共用系列与导出

- 各主题的 `presentation.plot()` 用本主题的配置和已核对的汇总生成图。系列使用同一方法逐规模的中位数和观测范围。耗时换算要以同一倍率应用于点值和每轮观测。
- `series_from_summary()` 从逐轮统计构造系列。`series_from_bounds()` 使用已算好的中位数、最小值和最大值，例如两个 RVV 方法间的配对比值。
- 主题提供各图的坐标、标题、说明与参考线。`save_plots()` 用相同系列导出论文版和详版，默认使用 vecorge-plot 的单图入口。需要双子图的主题通过 `render` 传入自己的绘图函数。PNG、SVG 和 PDF 均先写入临时目录，再移到对应运行的 `plot/paper` 与 `plot/detail`。
- `save_boundary_scaling_plot()` 分别用离散坐标和实际规模呈现向量段边界及整体趋势。右侧默认取 2 的幂次档，也可由主题通过 `scaling_sizes` 传入实测规模，例如一百万。两侧无法覆盖全部档位时，使用一根实际规模轴保留全部样本。
- `save_plots()` 返回出图目录和 `paper_format` 所选的论文版图。`publish_report()` 从发布副本中去掉运行标识、源码提交和系数指纹，并清理本机路径及连接信息。原批次的报告和构建上下文保存这些信息。当调用方提供 `figure_directory` 时，图与简报分目录准备，再替换同批内容。[发布板卡证据](../../../../../output/perf.md#发布板卡证据)

[共用实现](../../../../../../util/lib/python/perf/plotting.py) · [图配置与统计](../../../../../config/benchmark-plot.md)

## 图像尺寸分组

- 主题用 `sizes` 给出像素数，用 `x_axis.ticks` 给出像素数与宽高标签的对应关系。每个实测像素数应对应一个标签。缺少、重复或多出档位时，`save_image_groups` 会在导出前报错。
- 按系列的实测顺序取标签，将点值和区间原样交给绘图库。组内从左到右按方法顺序错开，横轴档距不代表图像尺寸差值。

```python
        png, svg, pdf = save_grouped_point_plot(
            stem, [labels[n] for n in sizes], series, x_label=x_axis.label, y_axis=y_axis,
            reference=reference, details=details, style=style,
        )
```

- 各主题传入固定的 `svg_salt`，保持 SVG 元素编号稳定。两版均在临时目录去掉 SVG 日期和行尾空白。绘图库当前没有导出元数据参数，回调将 Matplotlib 写出的 PDF 创建日期字段替换为等长空格，维持交叉引用表的字节偏移。升级绘图库或 Matplotlib 时，需复核两次导出的文件和 PDF 可读性。

## 每调用耗时与加速比

`plot_calls()` 从已校验的配对汇总取规模、方法和逐轮统计，按主题的 [plot.toml](../../../../../config/benchmark-plot.md) 生成每调用耗时图与同轮加速比图。图例覆盖基线和所有候选。主题通过 `ticks` 指定横轴刻度，必要时通过 `render` 改用双子图。

若汇总值是每单位纳秒数，先乘当前规模还原每调用纳秒数，再把中位数和上下界换成配置的显示单位。加速比已按同轮配对，改变耗时单位不影响它。缺失方法、未知字段或无效单位由配置读取器拒绝。
