# 板卡图配置与输出

- 主机执行 `make plot` 时，下列主题用 `perf/util/presentation.py` 或 `perf/util/workflow.py` 中的 `plot()` 读取当前 `perf/config/plot.toml`，用选中运行的汇总生成论文版和详版。下文用点字段主题说明完整配置[^plot-reader]<sup>,</sup>[^plot-toml]。
- FPFH 绘制每次加权耗时和配对加速比。其配置用 `[style]` 和 `[series.<方法>]` 调整两版样式，用 `[axes]` 的 `x_label`、`latency_label` 和 `speedup_label` 设置标签。[FPFH 绘图命令](../../topic/features/fpfh/doc/run-command.md#离线重绘与复算)[^fpfh-plot]
- acos 使用 vecorge-plot 的 `save_two_panel_plot()` 绘制段长边界和规模变化。[acos 离线重绘](../../topic/common/rvv-math/acos/doc/run-command.md#回看与重绘)
- 改完配置后，指定同一个 `RUN_ID` 可重画该批记录。[离线重绘命令](../../topic/common/rvv-point-kernel/doc/run-command.md#离线重绘)

## 安装绘图库

- 首次使用按[工作台安装](../topic/console/tutorial.md#工作台安装)建立环境。[主机清单](../../requirements.txt)同时安装两个库。普通绘图无需另取绘图库源码。更新已有环境时在工作台根目录执行下列命令。Make 指定了 `PYTHON` 时，安装和检查使用同一解释器。

```bash
.venv/bin/python -m pip install -r requirements.txt
```

- 检查四个保存入口、热图色标和分组数表。默认环境应从 `.venv` 的 `site-packages` 导入。若路径仍指向开发副本，先[核对安装来源](../mirror/requirements.txt.md#核对安装来源)。

```bash
.venv/bin/python -c 'import vecorge_plot as p; from vecorge_plot import ColorScale, ValueTable, save_line_plot, save_two_panel_plot, save_heatmap, save_grouped_point_plot; print(p.__file__)'
```

- 按[绘图技能](../../.agents/skills/vecorge-plot/SKILL.md)选择图式。用已完成的记录[离线重绘](../../topic/common/rvv-point-kernel/doc/run-command.md#离线重绘)，仅检查时指定 `PUBLISH_REPORT=0`。该选项保留正式附件，仍会更新所选批次目录下的同名图。

### 联调绘图库

- 仅在同时开发两个仓库时，从工作台根将开发副本装入所选环境。用包含绘图库 `pyproject.toml` 的实际目录替换示例路径。此后导入会直接读取该副本，修改源码后再次运行绘图命令即可检查。

```bash
.venv/bin/python -m pip install -e /path/to/vecorge-plot
```

- 结束联调后[恢复清单版本](../mirror/requirements.txt.md#核对安装来源)。升级公共依赖时同步[绘图库与技能](../mirror/requirements.txt.md#更新绘图库与技能)。

## 分类比较

- 比较不同宽高的图像时，可使用[图像尺寸分组](../mirror/util/lib/python/perf/plotting.py.md#图像尺寸分组)。横轴按实测宽高等距排列，各方法的点与误差棒在同一档内错开，须选用可见点形。刻度字号由 `[style]` 的 `tick_font_size` 设置。改大字号后若自动分行，检查各行的图例、纵轴和首末档。

- [atan2 重绘](../../topic/common/rvv-math/atan2/doc/run-command.md#只重绘本次运行的图)根据测量问题选择图式。耗时优先展示批长边界和规模趋势。加速比及双图容纳不下的密集耗时档位使用分组点图。数表来自同一组中位数，组内顺序由主题方法表确定。
- [点字段访问研究](../../topic/common/rvv-point-kernel/doc/run-command.md#点字段访问矩阵)由 `access-plot` 或 `access-summary` 进入[分类矩阵组装](../mirror/topic/common/rvv-point-kernel/perf/util/access_results.py.md)。这个入口独立于普通测量的 `plot.toml`。用 `PUBLISH_REPORT=0` 保留在本机输出目录。
- 逐字段与分段耗时比用围绕 1 的对数发散色标。交叉访问的倍率用对数顺序色标并标出 1。绝对耗时的色条写明单位，按原始精度着色。不同图若色条范围不同，跨图比较时读格值。

## 每调用耗时图

- [选点绘图入口](../../topic/sample_consensus/normal-plane/select-within-distance/doc/run-command.md#修改展示配置)通过 [plot_calls](../mirror/util/lib/python/perf/plotting.py.md#每调用耗时与加速比) 生成每次调用耗时及同轮加速比。样式来自 `[style]` 和 `[series.<方法>]`。每个方法都需非空的 `label`、有效的 `color` 和 `marker`。方法顺序和基线取自汇总。论文版也会显示图例，图例模板只可代入已配置的公开实现名。
- `[axes]` 的 `x_label` 可按任务名给出。趋势横轴按二倍间隔展示，边界子图按实测档位排列。`latency_scale` 和 `speedup_scale` 分别控制两张图的纵轴。`latency_label` 要包含 `{unit}`，`time_unit` 同时控制轴名、点值和两端。`speedup_label` 表示无量纲的配对比值。
- `[detail]` 的 `context` 保存运行条件，`notes` 保存图下说明。逐行填写非空字符串。说明已放在图顶时可填 `notes = []`。用 `title` 共用标题，也可分别给出 `latency_title`、`speedup_title`。标题可以是字符串或按任务名选择的表。详版支持 `{board}`、`{cpu}`、`{vlen_bits}`、`{run_id}`、`{rounds}`、`{iterations}` 和 `{warmup}`。
- 在[选点配置](../../topic/sample_consensus/normal-plane/select-within-distance/perf/config/plot.toml)中把 `time_unit = "us"` 改为 `time_unit = "ms"`，下一次重绘的耗时点值和区间都缩小到原来的千分之一。原始记录、报告表格和加速比保持不变。

- 整云变换的详版和普通平面计数的图例通过 `{implementation}` 显示 `[implementations]` 中对应构建的名称。平面裁剪的横轴根据任务区分整云点数和索引访问次数。[裁剪配置](../../topic/filters/plane-clipper3d/clip-point-cloud3d/perf/config/plot.toml)
- FPFH 和 DOTMOD 分别默认用微秒和毫秒。两者的横轴分别为邻居条目数和图像宽度。法线平面计数、选点、整云变换、点到平面最小二乘与普通平面计数保留各自的边界分图规则。

## 反余弦与锐角

- [数学主题配置](../../topic/common/rvv-math/acos/perf/config/plot.toml)沿用 `[plot.<图名>]`。每图用 `methods` 选系列，`title` 可代入 `{benchmark_title}`。`[axes]` 和 `[detail.title]` 分别按任务选择横轴和标题。首批旧标识的图例取自 `[archived_labels]`。
- `baseline-latency` 用 `ns_per_point` 和 `time_unit` 显示每元素耗时，`y_label` 保留 `{unit}`。`baseline-speedup` 用 `speedup` 显示同轮普通方法耗时除以候选耗时。`powell-count` 和 `same-count` 的 `reference_ratios` 仅比较同轮参考拟合与候选。三张比值图固定 `reference = 1`。

## 配置段

以下各段和三个固定指标适用于[点字段配置](../../topic/common/rvv-point-kernel/perf/config/plot.toml)。

- `[style]` 设置字体、字号、线宽、标记大小、网格、参考线和说明颜色。省略的字段使用绘图库默认值。
- `[series.<方法>]` 设置各方法在各图复用的图例文字 `label`、颜色 `color` 和点形 `marker`。
- `[axes]` 设置各图共用的横轴名称 `x_label` 和坐标。
- `[detail]` 设置详版共用的运行条件 `context` 和说明 `notes`。
- `[plots.<指标 ID>]` 设置单图的 `title`、`y_label` 和附加说明 `detail_notes`。单图的坐标设置可覆盖 `[axes]`。

## 固定段名与显示文字

- `latency`、`latency-per-1024` 和 `speedup` 对应三个固定指标，也是导出文件名。如果把 `[plots.latency]` 写成 `[plots.elapsed]`，程序报 `unknown field in plots: elapsed`。要改图上文字，请编辑该段的 `title` 或 `y_label`[^plot-reader]。
- 三张图都要填写标题和纵轴名称，两张时间图还要填写 `time_unit`。`[series.<方法>]` 的段名与样本的方法名对应，图例文字取 `label`[^plot-reader]。
- 标题和说明可用 `{board}`、`{cpu}`、`{run_id}`、`{rounds}`、`{iterations}`、`{warmup}` 和 `{normalized_points}`。`{benchmark_title}` 与 `{operation}` 取自所选测量在 `perf/config/benchmarks.toml` 中的文案。单图的 `detail_notes` 接在共用说明后，适合补充该指标的统计口径[^plot-reader]<sup>,</sup>[^benchmark-text]。

## 常用参数取值

- `marker` 用 `"o"` 表示圆形，`"s"` 表示方形，`"^"` 和 `"v"` 分别表示上下三角，`"D"` 表示菱形，`"+"` 和 `"x"` 分别表示加号和叉号。`"None"` 省略标记。
- `x_scale`、`y_scale` 可用 `"linear"` 按等差间隔显示，或用 `"log2"`、`"log10"` 按翻倍或十倍间隔显示。对数轴的数据、刻度和范围端点均须为有限正数。
- `color` 可用 `"#0072b2"` 或 `"blue"` 之类的颜色值。
- `font_family` 使用主机可用的字体名，例如 `"DejaVu Sans"`。
- 字号、线宽和标记大小以 pt（磅）为单位。
- `time_unit` 可取 `"ns"`、`"us"`、`"ms"` 或 `"s"`。时间图的数值、误差棒和纵轴单位一起换算。

- 当前整次遍历图用毫秒，每 1,024 点图用微秒。更多点形见 Matplotlib 的标记表[^plot-toml]<sup>,</sup>[^matplotlib-markers]。
- 主题绘图入口把单位符号附加到 `y_label`，例如生成 `Time per traversal (µs)`。切换单位时，手工设置的 `y_limits` 和 `y_ticks` 也按新单位填写[^plot-reader]。

## 坐标范围与刻度

- `y_limits` 固定纵轴窗口，要求两个递增的有限数值。`y_ticks` 指定刻度位置。省略时由绘图器根据数据选择范围和刻度。横轴使用 `x_limits` 和 `x_ticks`。当前配置的注释示例以毫秒填写[^plot-toml]。
- 要将整次遍历图改为微秒，并保留 0 至 20 毫秒的显示窗口，可用下列设置。每 5,000 微秒一个刻度，窗口上界 20,000 微秒相当于 20 毫秒。用原来的 `RUN_ID` 重绘可检查这个变化。

```toml
[plots.latency]
title = "XYZ extraction latency"
y_label = "Time per traversal"
time_unit = "us"
y_limits = [0, 20000]
y_ticks = [0, 5000, 10000, 15000, 20000]
detail_notes = ["Each size was measured for {rounds} rounds."]
```

## 图版与统计

- 从同一批原始样本复核指标和比较条件时采用 [Vecorge 测量约定](../../.agents/skills/vecorge-validation/SKILL.md)。同一方法跨图沿用系列顺序、颜色和标记，网格和参考线用浅色[^plot-toml]<sup>,</sup>[^plot-reader]。

**论文版与详版**

- 论文版放在 `plot/paper/`。实验条件、指标和统计口径写在成果报告及图注中[^plot-reader]。
- 详版放在 `plot/detail/`。每张图附标题、运行条件和统计说明，便于独立审阅。两个版式使用相同的数据、坐标和误差棒[^plot-reader]。

**点与误差棒**

- 规模趋势图的折线连接实际测得的规模，点表示多轮的中位数，误差棒两端是各轮观测的最小值、最大值。读图时可从同一规模的样本复算这三个值[^plot-reader]<sup>,</sup>[^samples]。
- 耗时图用每点耗时换算整次遍历和每 1,024 点耗时。比如 2,048 点一档的中位数为 10 ns/点，整次遍历为 20,480 ns，按默认单位显示为 0.02048 ms。归一化图用 1,024 乘同一每点耗时，显示为 10.24 µs。误差棒按相同倍率换算[^plot-reader]<sup>,</sup>[^plot-toml]。
- `speedup` 使用同一轮的基线耗时除以候选耗时，再取各轮比值的中位数[^samples]。虚线标出 1 倍，方便定位相等和方向变化[^plot-reader]。

### 边界档位与规模趋势

- 图中只讨论规模趋势，且各档在正文宽度下可区分时，用一根实际规模轴。同一图要说明边界近邻和跨倍数趋势，且边界点或误差棒挤在一起时，按绘图库技能用共享纵轴的双子图。边界侧以实测规模标注等间距的离散点，趋势侧沿实际规模绘制。[绘图技能位置](#安装绘图库)
- 每侧挑能回答该实验问题的已测档位，覆盖正文分析所用的实际规模。重复用于对照的档位在图注说明，点值和误差区间沿用同批汇总。原样本能回答问题时，用原批次重绘。

### 库与主题的职责

- 主题选择指标、单位、统计范围和系列。共用的绘图代码从配对汇总生成系列，组织论文版与详版的导出[^plot-helper]。字体、配色、坐标、单位和详版文案在主题的 `perf/config/plot.toml` 中选择[^plot-reader]<sup>,</sup>[^plot-toml]。
- `vecorge-plot` 处理通用布局和格式导出。接口默认值及合成示例随[独立绘图库](#安装绘图库)维护。

### 复核导出

- 绘图前由工作台检查批次、状态、输入输出、方法、轮次和配对条件，复算并比对已保存的汇总。按计划检查每组的覆盖范围，主测与复测分别汇总。计划缺项或重复时停止。设计中不适用的组合才可显式标记缺测。
- 重绘分组图时核对每行共用的纵轴、分行处的样本顺序、数表和端点。热图核对行列、分子分母、参考值、格值及单位。按最终显示宽度检查两版，核对 PNG 的 600 dpi 与像素尺寸、SVG 文字和 PDF 页面与字体。

- 从[离线重绘命令](../../topic/common/rvv-point-kernel/doc/run-command.md#离线重绘)选择已完成的运行。主题入口以 `RUN_ID` 确认对应记录，复算并比对汇总后，生成两个版式的三类图，每张导出 PNG、SVG 和 PDF[^workflow]<sup>,</sup>[^plot-reader]。
- 改单位、坐标或详版文案时查阅[参数取值](#常用参数取值)。改完可用同一编号重绘，按上述方法用原始样本复核至少一个点[^plot-toml]<sup>,</sup>[^samples]。
- 发布前按报告实际显示宽度查看 SVG，同时核对详版。近邻档应能各自读出点值和误差区间，轴标签、单位、图例和参考线应清楚可辨。用双子图时再核对共用的纵轴和重复档的一致性。若近邻仍无法分辨，按[边界档位与规模趋势](#边界档位与规模趋势)调整后用同批结果重绘。

## 参考资料

[^plot-reader]: [点字段的绘图配置读取和指标换算](../../topic/common/rvv-point-kernel/perf/util/presentation.py)
[^plot-helper]: [共用系列和图版导出](../mirror/util/lib/python/perf/plotting.py.md)
[^plot-toml]: [主题绘图配置 plot.toml](../../topic/common/rvv-point-kernel/perf/config/plot.toml)
[^benchmark-text]: [各测量任务的标题和操作说明](../../topic/common/rvv-point-kernel/perf/config/benchmarks.toml)
[^matplotlib-markers]: [Matplotlib 标记类型与取值](https://matplotlib.org/stable/api/markers_api.html#module-matplotlib.markers)
[^samples]: [样本、同轮配对与汇总](../output/perf.md#配对与汇总)
[^workflow]: [离线读取时对完整记录的检查](../../topic/common/rvv-point-kernel/perf/util/workflow.py)
[^fpfh-plot]: [FPFH 图样式、系列与坐标标签](../../topic/features/fpfh/perf/config/plot.toml)
