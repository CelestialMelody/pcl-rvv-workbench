# 法线平面计数的报告与绘图

`board-benchmark`、`report`、`report-detail` 和 `plot` 调用本脚本生成主题报告或图。结果标题按 `benchmark` 选择，给定角度的终端报告还说明计时范围。批次包含 `count_version` 时，报告显示所选的 RVV 来源。[脚本源码](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/perf/util/presentation.py) · [回看样本与重绘](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/doc/run-command.md#回看样本和重绘)

共用汇总先给出每项纳秒数，默认绘图和终端报告均乘以索引数并除以 1,000 得到 µs/次。配对速度比由同轮普通耗时除以 RVV 耗时，图上的误差棒为观察到的最小与最大比值。终端表的说明从报告配置读取。[报告配置](../config/report.toml.md)

默认档位在左子图按离散位置展示向量段边界，右子图按实际规模展示二次幂档位。论文图采用 SVG，发布到主题正文旁的 `img/<BENCH>/`。[图版与统计](../../../../../../../config/benchmark-plot.md)

## 展示配置

[重印与重绘](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/doc/run-command.md#修改展示配置)时，`load_report_text()` 校验[文案和表头](../config/report.toml.md)，`plot()` 读取[图例与轴单位](../config/plot.toml.md)。修改图例不改变同轮配对键。
