# 配对采样与报告配置

主题的板卡 Make 片段将版本和任务传入本文件。采集前检查两侧编译命令、依赖和最终反汇编。RVV 构建的依赖须匹配候选头文件副本，直接源码构建须匹配指定的 PCL 源码。采集后，`check_outputs` 确认每条样本检查了整云，且坐标误差在 `2e-5` 之内。

详版图按构建参数选择实现说明。直接读取 `data` 数组的实现注明坐标数组读写，按 XYZ 成员偏移读取的实现注明分段读取和四分量写回。报告和图从共用配对汇总读取数据。默认耗时采用每次调用微秒数，加速比采用逐轮基线耗时除以同轮候选耗时后取中位数。进度名称来自 `perf/config/progress.toml`。

`plot` 向共用的 `save_boundary_scaling_plot` 传入板卡的向量容量和趋势侧规模。Jupiter 批次把 33 点及以下的档位在左侧等距显示，右侧从 33 点起按实际规模绘制，包含一百万点。两侧共用纵轴和图例，重复的 33 点沿用同一个点值和观测范围。[共用绘图实现](../../../../../../util/lib/python/perf/plotting.py.md)

[原文件](../../../../../../../../topic/common/transforms/transform-point-cloud/perf/util/workflow.py) · [报告重绘](../../../../../../../../topic/common/transforms/transform-point-cloud/doc/run-command.md)

## 展示配置

[重印与重绘](../../../../../../../../topic/common/transforms/transform-point-cloud/doc/run-command.md#修改展示配置)时，`load_report_text()` 校验[文案和表头](../config/report.toml.md)，`plot()` 读取[图例与轴单位](../config/plot.toml.md)。修改图例不改变同轮配对键。

[离线校验](../../../../../../util/lib/python/perf/workflow.py.md#核对批次版本)读取 `context.json` 的 `build.topic_version`，与请求的 `TOPIC_VERSION` 核对。
