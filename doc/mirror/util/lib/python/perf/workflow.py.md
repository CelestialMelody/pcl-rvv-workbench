# 实板批次工作流

- `BoardWorkflow` 由主题脚本实例化。 `begin` 冻结规模、轮数和预热/计时次数。 `collect_run` 保存编译来源，按轮执行方法并校验结果，成功后输出 `summary.json` 和 `report.txt`。
- `record_build` 读取两编译模式的对象与链接命令，比较源文件和编译选项。通过 `rvv_include_dirs` 声明 RVV 侧的候选头目录，或通过 `source_paths` 声明两个模式必须编译的原文件和生成文件。`record_dependency` 核对并保存实际读到的头文件。命令和依赖随批次保存。
- `checked_summary` 核对计划顺序、循环条件和输出。`report`、`plot` 对已有 `sample.jsonl` 重算，验证保存的上下文和汇总后才展示。
- `plot --publish-report` 从同一份已校验的汇总生成公开简报及主题所选格式的论文版图。主题可用 `figure_root` 指定正文图的根目录，图仍按 `BENCH` 分组。预览显示实际发布位置。[发布板卡证据](../../../../../output/perf.md#发布板卡证据)
- 当主题修改方法清单并显式声明 `archived_methods` 时，新批次在上下文写入当前方法，已有批次从历史清单校验。板卡采集只运行当前方法。例如数学主题收敛了拟合方案，首轮的 JSONL 仍以旧方法名恢复。

[共享工作流源码](../../../../../../util/lib/python/perf/workflow.py) · [数学主题调用方](../../../../../../topic/common/rvv-math/acos/perf/util/workflow.py) · [离线重绘入口](../../../../../../topic/common/rvv-math/acos/doc/run-command.md#回看与重绘)

## 选择重印文案

采集前、离线重印和生成发布简报时，`report_text()` 调用主题提供的 `load_report_text(benchmark)`，将结果交给 `report()`。同一次采集共用一份文案。旧主题仅提供 `report_notes()` 时仍能重印归档说明。[配置入口](config.py.md)

## 核对批次版本

- 采用版本选择的主题把版本传给 `BoardWorkflow.version`。默认核对 `context.json` 的 `build.topic_version`。计数和选点可以用 `version_field` 指定自己的字段。普通平面计数用 `version_aliases` 复用历史编号映射，原文件保持不变。
- 未给运行号时，`run_dir` 按所选版本读取最近尝试指针。显式给出版本和编号时，先在对应目录定位。两种情况下，`check_run_version` 都会将请求与记录核对。版本冲突在读样本、写图和更新附件之前报错。
- 只给编号时，[Make 参数](../../../../mk/env.mk.md#离线命令的版本参数)列出该主题支持的版本和目录。合并重复目录后只接受唯一命中，再检查记录版本与所在目录一致。图和简报能否发布取决于这批记录的版本。
- 定位命令只输出编号或路径。缺少版本字段的旧批次可按编号带警告重印，不能指定版本重印、绘图或发布。
