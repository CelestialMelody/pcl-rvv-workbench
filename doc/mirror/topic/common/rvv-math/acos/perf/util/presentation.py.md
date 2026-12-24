# 生成角度报告和分组折线

- `report` 按真实方法键从 `report.toml` 取显示名，呈现耗时、误差与配对比值，详表追加逐轮值。
- `plot` 读取 `plot.toml`，从逐轮耗时或同轮比值取中位数和范围。函数从采样记录中的 VLEN 计算段长，由共享的 `save_boundary_scaling_plot()` 选择边界档位与二次幂规模。左右子图共用纵轴，左侧分别显示点和误差棒，右侧以实际坐标连接二次幂。两个版式经工作台共用入口导出。
- 首批旧方法的图例取自 `archived_labels`，当前方法使用 `series` 下的 `label`。由根运行 `make plot TOPIC=common/rvv-math/acos` 导出 PNG、SVG、PDF。

- 报告从采集时的 `workbench_source_sha256` 读取系数指纹。新批次使用 `experiment/acos_coefficients.hpp`，原批次保留 `include/acos_coefficients.hpp`，两种记录都显示当时摘要的前 12 位。

有记录时，简报列出该批 glibc 版本和锐角布局，避免把原有独立分配的测量与固定列距混用。

[原文件](../../../../../../../../topic/common/rvv-math/acos/perf/util/presentation.py) · [源码教程](../../../../../../../topic/common/rvv-math/acos/tutorial.md) · [运行命令](../../../../../../../../topic/common/rvv-math/acos/doc/run-command.md) · [文件索引](../../README.md)

## 展示配置

[重印与重绘](../../../../../../../../topic/common/rvv-math/acos/doc/run-command.md#修改展示配置)时，`load_report_text()` 校验[文案和表头](../config/report.toml.md)，`plot()` 读取[图例与轴单位](../config/plot.toml.md)。修改图例不改变同轮配对键。
