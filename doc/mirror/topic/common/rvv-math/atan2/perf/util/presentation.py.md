# 摘要和曲线

采样上下文提供 `board.runtime` 时，简报展示该批 glibc 版本。旧批保留原信息。

[原文件](../../../../../../../../topic/common/rvv-math/atan2/perf/util/presentation.py) · [运行入口](../../../../../../../../topic/common/rvv-math/atan2/doc/run-command.md)

report 和 report-detail 取同轮通用基线的配对比值中位数。plot 另查系列次序，时间和加速比各自生成论文版与详版。

```text
            auto = group['median_speedup'].get(method)
```

`_draw_comparison` 对普通与拆链耗时优先使用公共的批长边界与规模双图。若非二次幂档位不能全部放入左图，或刻度过密，直接改用等距离散分组。加速比固定按离散档位分组，横向错开四个方法的标记和误差棒。图下数表读取与标记相同的中位数。

主题将每行上限设为十档，按 `rvv-split` 的方法位置突出相应行。库根据实际标签和系列宽度均衡分行，各行共用纵轴。耗时保留三位有效数字，加速比显示两位小数。

```python
    table = ValueTable('.3g' if latency else '.2f', emphasis=(methods.index(RECOMMENDED),))
    return save_grouped_point_plot(
        stem, [f'{n:,}' for n in sizes], series, x_label=x_axis.label, y_axis=y_axis,
        reference=reference, table=table, max_columns=10, details=details, style=style,
    )
```

## 三方法对照

比较图从同批观测取三种每项或每次时间，倍率图只保留两个同轮比值。最后一行加粗以方便定位寄存器实现。 [执行 atan2-register 或 atan2-mixed](../../../../../../../../topic/common/rvv-math/atan2/doc/run-command.md#对照数组和寄存器)。
