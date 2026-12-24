# 性能原始样本与配对汇总

- 一次采集对应一块目标板卡、同一批构建和一个测量任务。板端 C++ 每次成功测量输出一行 JSON（结构化文本），主机校验后追加到 `sample.jsonl`。采集完成后，主机读取该文件并写出同目录的 `summary.json`[^collector]<sup>,</sup>[^workflow]。
- 本页提供字段、单位和主题算例。接入新的测量程序时，按技能中的约定选用公共字段和主题附加字段。[性能结果格式规则](../../.agents/skills/pcl-workbench-validation/SKILL.md#性能结果格式)

## 板端运行库记录

新采集的 `context.json` 在 `board` 下记录以下字段。普通双程序和点字段实验使用各自的批次目录。球计数与 DOTMOD 的 LMUL 分组实验在 `events.jsonl` 旁保存相同的板卡字段，取自首条 `start` 事件。只有完整的原始记录通过相应验收后，才能引用该批数据[^collector]。

| 字段 | 读取方式 |
| --- | --- |
| `runtime.root`、`runtime.launcher` | 板端运行库根目录和启动器路径。系统模式分别为 `""` 和 `null` |
| `runtime.glibc_version` | 按所选方式运行 `getconf GNU_LIBC_VERSION` 得到的版本字符串 |
| `runtime.files` | 版本探测程序解析出的加载器和核心库 |
| `runtime_files` | 以部署的程序名为键。每个程序按库名记录解析符号链接后的 `path` 与文件 `sha256` |

`runtime_files` 只列出该程序启动时解析到的加载器、libc、libm、libstdc++ 及 libgcc_s。未依赖的库不填，启动以后才由程序动态打开的库不在此清单中。程序哈希与部署的支撑库哈希沿用各主题的原有证据。比较批次时先核对这些文件和[运行库配置](../config/topic-build.md#板端运行库)。版本相同仍可能对应不同构建。旧批缺少这些字段时保留原值，不按当前配置补写或合并跨环境样本。

## 原始样本

**生成与校验**

1. 真实目标板卡运行 `--measure` 采集耗时。QEMU（指令集模拟器）的 `--check` 走正确性检查，结果写入单独的检查日志[^bench-entry]<sup>,</sup>[^testing-policy]。
2. `measure()` 在预热和输出初始化后调用 `HardwareTimer::elapsed_ns()`。计时器用单调时钟 `steady_clock` 包围整个遍历循环，取得总纳秒数。计时结束后检查结果，成功才将耗时写入 `total_ns`[^bench-entry]<sup>,</sup>[^timer]。
3. 主机核对任务、方法、规模、轮号、遍数及耗时，再逐行保存[^collector]。

**字段与计算输入**

- 下例的数值用来说明格式。一次独立计时遍历两遍，每遍处理 10 点，总共处理 20 点，因此这条样本耗时为 `100 / 20 = 5` ns/点。

```json
{"benchmark":"strided_xyz_load","method":"field-wise","round":1,"points":10,"iterations":2,"warmup":1,"total_ns":100}
```

| 字段 | 含义 |
| --- | --- |
| `benchmark`、`method` | 测量任务名和本次执行的方法名，均为字符串 |
| `round` | 正整数轮号。同一组内各配对方法使用相同的轮号 |
| `points` | 本次输入的规模，取大于 0 的整数。具体含义和单位由主题命令页说明 |
| `iterations` | 计时区间内的调用次数，为正整数 |
| `warmup` | 计时开始前的预热调用次数，可以为 0 |
| `total_ns` | 整个计时区间的耗时，正整数，单位为纳秒 |

- FPFH 样本沿用 `points` 字段传递每次加权访问的邻居条目数。报告中的每调用耗时为 `total_ns / iterations`，再换算为微秒。样本附带计时前后逐箱核对的最大绝对误差。[FPFH 样本和复算入口](../../topic/features/fpfh/doc/run-command.md#离线重绘与复算)
- DOTMOD 样本用 `points` 传递图像宽度，用 `image_height` 记录图高。计时前后逐条比对检测结果，样本保留 `detections` 条数和按输出顺序计算的 `checksum`。报告将 `total_ns / iterations` 换算为毫秒每次。[DOTMOD 样本和复算入口](../../topic/recognition/dotmod/doc/run-command.md#回看和重绘)

## 配对与汇总

**先分组，再配对**

1. 按 `(points, iterations, warmup)` 分组。组内按 `round` 配对，每个轮号有一条基线记录和每个候选各一条记录。保存顺序可用于回查板卡实际执行顺序[^summarizer]。
2. 共用汇总用 `total_ns / (points × iterations)` 得到 `ns_per_point`。`points` 表示每次处理的点数时，该值的单位为纳秒/点。组内分母相同，每轮可直接用基线的 `total_ns` 除以同轮候选的 `total_ns`。大于 1 表示该轮候选用时较短[^summarizer]。
3. 每个方法取自己的多轮 `ns_per_point` 中位数。每个候选取**逐轮配对比值的中位数**。六轮时，Python 的 `statistics.median()` 取排序后的第 3、4 项平均值[^summarizer]。

**三轮算例**

- 假设每轮都处理 10 点，计时遍历两次。表中列出基线和逐字段候选的总耗时，用相同轮号计算三次配对比值。

| 轮号 | 基线耗时（ns） | 逐字段耗时（ns） | 同轮基线 ÷ 候选 |
| --- | ---: | ---: | ---: |
| 1 | 200 | 100 | 2 |
| 2 | 150 | 300 | 0.5 |
| 3 | 400 | 160 | 2.5 |

- 排序后的比值是 0.5、2、2.5，汇总的 `median_speedup.field-wise` 为 2。两列耗时各自取中位数得到 200 和 160 纳秒，所得商 1.25 对应另一种计算，板卡报告使用逐轮配对的统计量[^summarizer]。

**汇总文件字段**

| `summary.json` 字段 | 含义 |
| --- | --- |
| `source_file`、`benchmark`、`baseline` | 同目录原始样本文件名、测量任务、基线方法 |
| `groups[]` | 各组的输入规模、计时调用数、预热调用数及实际完整轮数 `round_count` |
| `groups[].rounds[]` | 按轮号排序。每轮保存 `round`、各方法的 `ns_per_point` 和各候选的 `speedup` |
| `groups[].median_ns_per_point` | 以方法名为键，值为该方法的 `ns_per_point` 中位数 |
| `groups[].median_speedup` | 以候选方法名为键，值为该候选的配对加速比中位数 |

## 报告与图中的耗时换算

- 原始样本用 `total_ns / iterations` 算纳秒/次。读取汇总时，用 `ns_per_point × points` 得到同一个值。同组的 `points` 固定，因此用 `median_ns_per_point × points` 就能算出每次调用耗时的中位数[^summarizer]。
- 纳秒换微秒除以 `1,000`，换毫秒除以 `1,000,000`。在生成表格和图时换算数值，表头和纵轴标明单位。图上的中位数与各轮观测范围一起换算。加速比是同轮耗时之比，两侧用同一单位时比值恒定。[绘图的时间单位](../config/benchmark-plot.md#图版与统计)
- FPFH 的 `_call_us()` 生成微秒/次，DOTMOD 的 `_ms_per_call()` 生成毫秒/次。两个主题各自在报告表格和绘图数据中使用同一个换算函数[^fpfh-display]<sup>,</sup>[^dotmod-display]。

## 离线复算与报告条件

- 一条原始记录用分组条件、轮号与方法名定位。出现空文件、重复记录、缺少方法、无效耗时或不符合任务的方法名时，汇总报告错误[^summarizer]。
- `make perf-summary` 读取已保存的样本，`BENCH` 要与样本中的任务一致。样本全部通过检查后，命令更新其同目录的 `summary.json`，并打印路径[^summary-cli]。[在副本上复算](../../topic/common/rvv-point-kernel/doc/run-command.md#从样本重算统计) · [测量任务清单](../topic/common/rvv-point-kernel/tutorial.md#性能程序的三种方法)
- `make report`、`make report-detail` 和 `make plot` 都会复算样本并比对保存的汇总。三者用 `context.json` 核对每个规模和完整轮号，以及计时与预热遍数。失败位置与执行顺序见 `board.log`[^workflow]。[运行选择与产物](../../topic/common/rvv-point-kernel/doc/run-command.md#回看已有报告)

## 发布板卡证据

1. 从工作台根运行所选主题的 `make board-benchmark`，得到一批原始采样。准备报告附件时，为每个 `BENCH` 选定报告所用批次。[主题命令](../../README.md#主题命令)
2. 用 `RUN_ID` 选择这批数据，再运行主题的 `make plot`。工作台复算原始样本并在本机批次的 `board/plot/` 重绘。`PUBLISH_REPORT` 默认 `1`，按主题命令页注明的配置发布。新发布的正文图放在 `doc/topic/<TOPIC>/img/`，脱敏简报 `summary.txt` 放在 `topic/<TOPIC>/perf/report/<BENCH>/`。只需在运行目录重绘时，给命令加 `PUBLISH_REPORT=0`[^publication]。[配置默认值](../config/topic-build.md)
3. 提交前核对简报、图和正式报告的输入规模、计时条件、统计口径与数值。真实运行编号、原始样本和采集日志随本机批次记录保存。

简报从该批次的终端报告生成，保留采样条件、工具链和统计表。真实运行编号、运行时间、PCL 提交标识、RVV 来源标识及系数文件指纹留在原批次。发布时清理文本中的本机绝对路径和连接信息[^publication]。

正式报告新增或重绘的曲线图采用 SVG。主题命令页注明发布版本及格式，用 `make plot DRY_RUN=1` 可核对发布位置。[主题命令](../../README.md#主题命令)

## 参考资料

[^collector]: [主机采集器的样本接收、校验与写盘](../../util/lib/python/perf/board.py)
[^workflow]: [主机工作流的采样计划、汇总校验和离线读取](../../topic/common/rvv-point-kernel/perf/util/workflow.py)
[^bench-entry]: [测量程序的预热、计时和正确性检查](../../topic/common/rvv-point-kernel/perf/include/xyz_bench.hpp)
[^testing-policy]: [主题性能测量与接入规则](../../.agents/skills/pcl-workbench-validation/SKILL.md#性能测量与测试接入)
[^timer]: [目标硬件计时器](../../util/lib/cpp/perf/timer.hpp)
[^summarizer]: [配对分组、每点耗时及中位数实现](../../util/lib/python/perf/summary.py)
[^summary-cli]: [本机复算命令的输入与原子写回](../../util/perf/summarize.py)
[^fpfh-display]: [FPFH 报告和图的微秒换算](../../topic/features/fpfh/perf/util/presentation.py)
[^dotmod-display]: [DOTMOD 报告和图的毫秒换算](../../topic/recognition/dotmod/perf/util/presentation.py)
[^publication]: [论文版绘图与脱敏简报导出](../../util/lib/python/perf/plotting.py)
