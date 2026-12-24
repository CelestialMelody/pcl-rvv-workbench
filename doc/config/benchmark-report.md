# 板卡报告文案

**读取时机**

- 点字段的 `perf/config/report.toml` 设置 Context（运行上下文）、表名、列标题和 Note（说明）。`notes` 中的 `{operation}` 取当前测量在 `benchmarks.toml` 中的操作说明[^report-config]<sup>,</sup>[^benchmarks]<sup>,</sup>[^presentation]。
- FPFH 从同名配置读取标题、表头和摘要与明细共用的说明。按原有列序显示每调用耗时、逐轮加速比及观测范围。[FPFH 报告命令](../../topic/features/fpfh/doc/run-command.md#板卡测量与报告)[^fpfh-report]
- `make board-benchmark` 在连接板卡前读取配置，采集完成时用这份文案生成终端摘要和完整的 `report.txt`。`make report` 和 `make report-detail` 每次离线重印都读取当前文案[^workflow]。

下表列出点字段的配置。其他主题见[共用报告入口](#共用报告入口)。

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

## 共用报告入口

- [法线平面选点](../../topic/sample_consensus/normal-plane/select-within-distance/doc/run-command.md#修改展示配置)等主题用 [load_report](../mirror/util/lib/python/perf/config.py.md) 读取 `perf/config/report.toml`。主题在 `load_report_text(benchmark)` 声明各表的列数，`report()` 用 `Table(*text["summary"], rows, ...)` 填入已计算的行。列名按数据顺序填写，报告的时间单位由各主题计算代码决定。
- 顶层 `title` 可写单个标题，或用 `[title]` 按任务名给出标题。`notes` 是非空说明数组。`[summary]` 和 `[detail]` 各有 `title` 和 `columns`。选点摘要有七列，逐轮明细有五列。选点的 `checks.residual` 用 `{error}` 和 `{limit}` 显示实测误差和验收界限。
- [公共工作流](../mirror/util/lib/python/perf/workflow.py.md#选择重印文案)在采集前读取一次，摘要与归档使用同一份配置。离线重印和发布简报重新读取当前文件。旧批次的 `context.json` 和 `report.txt` 保留采集时的记录。
- 在选点配置中替换以下一段，再用原编号重印两个任务，核对不同标题。缺文件、未知字段、空说明和错误列数会让命令失败。[完整示例](../../topic/sample_consensus/normal-plane/select-within-distance/perf/config/report.toml)

```toml
[title]
select = "Normal plane selection with alternating outliers"
select-dense = "Normal plane selection with all inliers"
```

### 各主题的表格与标签

下列主题都使用 `summary` 和 `detail` 两张表。列数按摘要、逐轮明细的顺序列出。选择多项任务时，每次重印指定原批次的 `BENCH`。

| 主题配置 | 列数 | 需要核对的内容 |
| --- | --- | --- |
| [FPFH](../../topic/features/fpfh/perf/config/report.toml) | 6、5 | 邻居条目数，微秒/次 |
| [DOTMOD](../../topic/recognition/dotmod/perf/config/report.toml) | 7、5 | 图像尺寸与检测数，毫秒/次 |
| [反余弦与锐角](../../topic/common/rvv-math/acos/perf/config/report.toml) | 7、5 | `methods` 按当前或历史方法键显示，纳秒/元素 |
| [整云变换](../../topic/common/transforms/transform-point-cloud/perf/config/report.toml) | 6、5 | `checks.error` 显示坐标误差 |
| [平面裁剪](../../topic/filters/plane-clipper3d/clip-point-cloud3d/perf/config/report.toml) | 7、5 | `{size}` 随任务取点数或索引访问次数 |
| [点到平面最小二乘](../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/perf/config/report.toml) | 6、5 | `checks.error` 显示矩阵误差 |
| [法线平面计数](../../topic/sample_consensus/normal-plane/count-within-distance/perf/config/report.toml) | 7、5 | `checks.precomputed` 说明给定角度的计时范围 |
| [法线平面选点](../../topic/sample_consensus/normal-plane/select-within-distance/perf/config/report.toml) | 7、5 | 内点数与残差检查 |
| [普通平面计数](../../topic/sample_consensus/plane/count-within-distance/perf/config/report.toml) | 7、5 | `intro` 按任务说明索引和阈值 |

- 表中后六项以微秒/次显示耗时。`checks.error` 中的 `{ordinary}`、`{rvv}` 和 `{limit}` 由程序代入实测值与验收界限。使用 `[implementations]` 的主题按构建记录选取对应实现名。
- 修改列名时保留各列实际单位。绘图的 `time_unit` 单独控制图的换算。修改表头不会改变统计和单位。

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
