# 实板批次工作流

- `BoardWorkflow` 由主题脚本实例化。 `begin` 冻结规模、轮数和预热/计时次数。 `collect_run` 保存编译来源，按轮执行方法并校验结果，成功后输出 `summary.json` 和 `report.txt`。
- `record_build` 读取两编译模式的对象与链接命令，比较源文件和编译选项。通过 `rvv_include_dirs` 声明 RVV 侧的候选头目录，或通过 `source_paths` 声明两个模式必须编译的原文件和生成文件。`record_dependency` 核对并保存实际读到的头文件。命令和依赖随批次保存。
- `checked_summary` 核对计划顺序、循环条件和输出。`report`、`plot` 对已有 `sample.jsonl` 重算，验证保存的上下文和汇总后才展示。
- `plot --publish-report` 从同一份已校验的汇总生成公开简报及主题所选格式的论文版图。主题可用 `figure_root` 指定正文图的根目录，图仍按 `BENCH` 分组。预览显示实际发布位置。[发布板卡证据](../../../../../output/perf.md#发布板卡证据)
- 当主题修改方法清单并显式声明 `archived_methods` 时，新批次在上下文写入当前方法，已有批次从历史清单校验。板卡采集只运行当前方法。例如数学主题收敛了拟合方案，首轮的 JSONL 仍以旧方法名恢复。

[共享工作流源码](../../../../../../util/lib/python/perf/workflow.py) · [数学主题调用方](../../../../../../topic/common/rvv-math/acos/perf/util/workflow.py) · [离线重绘入口](../../../../../../topic/common/rvv-math/acos/doc/run-command.md#回看与重绘)
