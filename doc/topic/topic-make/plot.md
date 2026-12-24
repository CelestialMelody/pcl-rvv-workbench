# 从配对汇总到法线平面计数图

[总览](tutorial.md) · [构建与验证](build.md) · [实板采集](board-benchmark.md) · [离线报告](report.md) · **离线绘图**

运行 `make plot` 时，主机怎样把报告里的一行变成图上的一个点？以连续访问任务为例，先在[简报](../../../topic/sample_consensus/normal-plane/count-within-distance/perf/report/count-contiguous/summary.txt)里任选一档，记下 `indices` 列的输入规模。用它就能找到图上的对应位置。

## 从表格找到点和误差棒

`make plot` 和 `make report` 各自从原始样本复算，核对采样条件、内点计数和保存的汇总。绘图程序直接使用通过复核的统计结果，无须先打印表格，也不会读取终端里已经舍入的数字[^shared-workflow]。

打开[加速比图](../sample_consensus/normal-plane/count-within-distance/img/count-contiguous/speedup.svg)，在横轴找到所选规模。把标记和竖线分开看，就能逐项和表格对照[^presentation]<sup>,</sup>[^plotting]。

| 图上的位置 | 简报中的来源 |
| --- | --- |
| 标记的横向位置 | `indices`，一次调用访问的索引数 |
| 标记的高度 | `auto/RVV`，逐轮配对加速比的中位数 |
| 误差棒的下端和上端 | `min..max`，逐轮配对加速比的最小值和最大值 |

水平虚线表示两种方法用时相同。标记在虚线上方，表示按配对中位数比较时 RVV 更快。如果误差棒跨过虚线，说明实测轮次里两种方法都有更快的时候。配对过程见[离线报告](report.md#配对加速比怎样计算)。

## 为什么同一档会出现在左右两幅图里

向量循环每段能处理的索引数有限。输入刚好跨过一段的容量时，程序还要处理剩余的索引。如果把相邻的边界规模和大规模输入放在同一条横轴上，边界附近的点容易挤在一起[^tail]。

左图把向量段边界附近的实测档位等距排开，便于逐个对照。右图按实际规模使用对数横轴，展示从小规模到大规模的走势。满足两边选择条件的档位会重复显示，点值和误差棒都取自同一组记录。自定义档位不满足双图条件时，公共绘图函数会改用单图显示全部档位[^plotting]。

## 哪些文件决定图的内容

- 主题的 `presentation.plot()` 选择指标。加速比图使用 `median_speedup.rvv` 作为点值。耗时图把每个索引的平均耗时换算成每次调用的微秒数，点值和误差棒使用同一换算方法[^presentation]。[查看耗时图](../sample_consensus/normal-plane/count-within-distance/img/count-contiguous/latency.svg)
- `perf/config/plot.toml` 控制图例文字、颜色、标记和线宽。调整样式后，可以按同一运行编号重绘[^plot-style]。
- 公共函数 `series_from_summary()` 整理每档的中位数和观测范围，`save_plots()` 调用 `vecorge-plot` 导出论文版与详版[^plotting]。

## 重绘会改动哪些文件

法线平面计数按[批次实际版本](report.md#按编号核对版本)决定能否更新正式附件。只给 `RUN_ID` 选中历史补丁时，重绘只写该批目录。版本冲突或缺失时，预览和实际绘图均拒绝继续。只想验图时显式指定 `PUBLISH_REPORT=0`。

在工作台根目录使用有完整采集记录的主机。首次绘图先[安装绘图库](../../config/benchmark-plot.md#安装绘图库)。下面选中 `pcl` 版本连续访问任务的最近一次尝试。需要指定其他批次时，先[按编号定位](report.md#定位一次采集)。

```bash
topic=sample_consensus/normal-plane/count-within-distance
run_id=$(make -s print-run-id TOPIC="$topic" COUNT_VERSION=pcl BENCH=count-contiguous)
make plot TOPIC="$topic" COUNT_VERSION=pcl BENCH=count-contiguous \
  RUN_ID="$run_id" DRY_RUN=1
```

这里的预览仍会检查原始样本和汇总。默认 `PUBLISH_REPORT=1`，本例会预告以下输出位置。真正执行时，`plot` 目录中的同名图会被替换，`publish` 和 `figures` 对应的附件目录也会更新[^defaults]<sup>,</sup>[^board-make]<sup>,</sup>[^plotting]。

| 终端提示 | 位置与内容 |
| --- | --- |
| `plot` | 本批次的 `board/plot/`，含论文版与详版 |
| `publish` | 主题的 `perf/report/count-contiguous/`，含脱敏简报 |
| `figures` | 成果报告旁的 `img/count-contiguous/`，含论文版 SVG |

只想在本批次中重绘，用同一终端里的 `topic` 和 `run_id` 执行下面的命令。`PUBLISH_REPORT=0` 不更新正式附件，但仍会覆盖本批次的同名图。若要保留原图，直接跳到[在副本中重绘](#在副本中重绘)。

```bash
make plot TOPIC="$topic" COUNT_VERSION=pcl BENCH=count-contiguous \
  RUN_ID="$run_id" PUBLISH_REPORT=0
```

`[OK] plot` 后面显示输出位置。打开 `plot/paper/speedup.svg` 查看论文版，打开 `plot/detail/speedup.svg` 核对设备和采样条件。每种指标都导出论文版与详版，格式包括 PNG、SVG 和 PDF。

## 在副本中重绘

沿用预览时的 `topic` 和 `run_id`。把离线复核需要的文件放到临时目录，按主题和运行编号保留目录结构。`LOG_ROOT` 改变查找批次的位置，`PUBLISH_REPORT=0` 让正式附件保持原样。

```bash
run_dir=$(make -s print-run-dir TOPIC="$topic" COUNT_VERSION=pcl \
  BENCH=count-contiguous RUN_ID="$run_id")
plot_root=$(mktemp -d)
copy="$plot_root/$topic/$run_id/board"
mkdir -p "$copy"
cp "$run_dir"/{context.json,sample.jsonl,summary.json,report.txt} "$copy/"
make plot TOPIC="$topic" COUNT_VERSION=pcl BENCH=count-contiguous \
  RUN_ID="$run_id" LOG_ROOT="$plot_root" PUBLISH_REPORT=0
```

输出应在 `$copy/plot/`。现在可以对照[逐轮结果](report.md#配对加速比怎样计算)检查所选规模的点值和范围，或回到[总览](tutorial.md#三条命令的关系)查看整条流程。

## 参考资料

[^shared-workflow]: [共用的 BoardWorkflow 及其离线校验](../../../util/lib/python/perf/workflow.py)
[^presentation]: [每次调用耗时、表格和双子图](../../../topic/sample_consensus/normal-plane/count-within-distance/perf/util/presentation.py)
[^plotting]: [观测范围、两版图和报告附件的导出](../../../util/lib/python/perf/plotting.py)
[^tail]: [向量通道、掩码计数与尾段](../sample_consensus/normal-plane/count-within-distance/tutorial.md#累加掩码并处理尾段)
[^plot-style]: [两种方法的图例、标记和颜色](../../../topic/sample_consensus/normal-plane/count-within-distance/perf/config/plot.toml)
[^defaults]: [公共构建默认值](../../../config/default.mk)
[^board-make]: [实板目标、运行目录与参数传递](../../../topic/sample_consensus/normal-plane/count-within-distance/perf/mk/board.mk)
