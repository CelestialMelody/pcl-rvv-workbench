# 板卡报告文案

**读取时机**

- 点字段的 `perf/config/report.toml` 设置 Context（运行上下文）、表名、列标题和 Note（说明）。`notes` 中的 `{operation}` 取当前测量在 `benchmarks.toml` 中的操作说明[^report-config]<sup>,</sup>[^benchmarks]<sup>,</sup>[^presentation]。
- FPFH 从同名配置的 `notes` 数组读取摘要与明细共用的说明。其固定表列显示每调用耗时、逐轮加速比及观测范围。[FPFH 报告命令](../../topic/features/fpfh/doc/run-command.md#板卡测量与报告)[^fpfh-report]
- `make board-benchmark` 在连接板卡前读取配置，采集完成时用这份文案生成终端摘要和完整的 `report.txt`。`make report` 和 `make report-detail` 每次离线重印都读取当前文案[^workflow]。

| 字段 | 用途 |
| --- | --- |
| `[context]` | 选择显示字段及其左列标签，行序沿用配置中的字段顺序 |
| `notes` | 摘要和完整报告共用的说明，按数组顺序显示，支持 TOML 多行字符串 |
| `detail_notes` | 只在完整报告显示的附加说明 |
| `compact.title`、`compact.columns` | 每个规模一行的摘要表名与六个列标题 |
| `detail.title`、`detail.columns` | 逐轮明细的表名与五个列标题 |
| `summary.title`、`summary.columns` | 完整报告中按规模和方法汇总的表名与六个列标题 |

- 列标题按数据原有顺序填写，标题与各列名须为非空字符串。报告代码计算指标并指定数字对齐，终端库负责配色和换行。配置文件缺失、字段无效或列数不符时，入口报告配置路径与原因[^presentation]。
- 改好后可[按编号重印报告](../../topic/common/rvv-point-kernel/doc/run-command.md#回看已有报告)。表中的统计口径见报告与图的读法[^report-guide]。

## Context 字段

- 键选出实际字段，值作为显示标签。字段值来自已保存的上下文和样本。配置省略的字段及记录中暂无对应值的字段跳过[^presentation]。
- 如果希望只依次显示运行编号、板卡和点数，可将现有 `[context]` 段替换为下面这段。在下一次重印时，三行按这里的顺序出现[^workflow]<sup>,</sup>[^presentation]。

```toml
[context]
run = "运行编号"
board = "板卡"
points = "点数"
```

## 参考资料

[^report-config]: [现有报告文案及字段顺序](../../topic/common/rvv-point-kernel/perf/config/report.toml)
[^benchmarks]: [各测量任务的标题与操作说明](../../topic/common/rvv-point-kernel/perf/config/benchmarks.toml)
[^presentation]: [读取文案、验证列数与生成报告数据行](../../topic/common/rvv-point-kernel/perf/util/presentation.py)
[^workflow]: [实板采集和离线重印的入口](../../topic/common/rvv-point-kernel/perf/util/workflow.py)
[^report-guide]: [报告与图的读法](../topic/common/rvv-point-kernel/tutorial.md#从样本到图)
[^fpfh-report]: [FPFH 两份报告共用的统计说明](../../topic/features/fpfh/perf/config/report.toml)
