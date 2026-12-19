# 从 Make 命令到板卡报告和图表

**总览** · [构建与验证](build.md) · [实板采集](board-benchmark.md) · [离线报告](report.md) · [离线绘图](plot.md)

运行 `make board-benchmark` 后，终端已经有一张表。再运行 `make report`，板卡会重新测一遍吗？如果直接运行 `make plot`，它从哪里取数？

**采集一次，就能离线回看和重绘。** 以法线平面内点计数为例，程序按索引读取点和法线，统计有多少项支持给定平面。主机把计数结果、耗时和采样条件保存在同一批记录里。报告和图都从这里取数。

## 三条命令的关系

从 `perf/mk/board.mk` 沿实线往下看，只有 `board-benchmark` 需要连接板卡。虚线表示离线命令读取采集时保存的文件。`report` 和 `plot` 各自复算并核对已有记录，可以单独运行[^board-make]<sup>,</sup>[^shared-workflow]。

```mermaid
%%{init: {"theme": "base", "themeVariables": {"background": "transparent", "lineColor": "#829eb3", "primaryTextColor": "#385b74"}, "flowchart": {"rankSpacing": 26, "nodeSpacing": 34, "padding": 10}}}%%
flowchart TD
    input(输入 make 命令) --> root(根 Makefile)
    root --> config(读取配置，选择 TOPIC)
    config --> topic(主题 Makefile)
    topic --> rules(perf/mk/board.mk)
    rules --> report(make report)
    rules --> plot(make plot)
    rules --> bench(make board-benchmark)

    subgraph host[主机 · 构建与部署]
        direction TB
        plan(登记采样计划) --> build(交叉编译与反汇编)
        build --> deploy(通过 SSH 部署)
    end
    subgraph board[板卡 · 执行测量]
        direction TB
        cpu(绑定核心) --> measure(预热、计时并核对计数)
        measure --> send(返回 JSON 样本)
    end
    subgraph files[主机 · 保存记录]
        direction TB
        sample(sample.jsonl) --> pair(按轮配对统计)
        pair --> summary(summary.json)
        pair --> detail(report.txt)
    end

    bench --> host --> board --> files
    files -.-> verify(读取已有批次，复算并核对)
    report --> verify
    plot --> verify
    verify --> table(report 打印终端表格)
    verify --> figures(plot 导出论文版和详版图表)

    classDef step fill:#eaf2f8,stroke:#adc3d4,color:#385b74
    class input,root,config,topic,rules,plan,build,deploy,cpu,measure,send,sample,pair,summary,detail,verify,table,figures step
    classDef command fill:#deedf7,stroke:#86abc6,color:#315875
    class bench,report,plot command
    style host fill:transparent,stroke:#adc3d4,color:#385b74
    style board fill:transparent,stroke:#adc3d4,color:#385b74
    style files fill:transparent,stroke:#adc3d4,color:#385b74
```

| 想弄清的问题 | 从这里开始 |
| --- | --- |
| 同一份源码怎样编译出不同的计数程序？ | [构建与验证](build.md) |
| 程序从哪里开始计时，怎样检查内点数？ | [实板采集](board-benchmark.md) |
| 为什么不能直接用表里的耗时中位数计算配对加速比？ | [离线报告](report.md) |
| 图上的点和误差棒分别从哪里取数？ | [离线绘图](plot.md) |

## 哪些步骤会自动执行

在工作台里，几种文件都写着 `make board-benchmark`。要分清哪些检查会随命令执行，先看谁在读这些文件。

| 文件 | 谁读取 | 能回答什么问题 |
| --- | --- | --- |
| `Makefile`、`.mk` 和调用的程序 | Make、Python 和板端程序 | 哪些步骤会自动执行？ |
| 主题命令页和教程 | 使用工作台的人 | 怎样运行，结果在哪里？ |
| `AGENTS.md` 和 `SKILL.md` | 项目协作者和代理 | 应做哪些检查，怎样判断通过？ |

这三个 Make 目标都没有读取技能或教程的步骤。Vecorge 验证技能给出比较方法和统计原则，PCL 验证技能给出具体检查命令。要知道某项检查是否自动发生，顺着目标依赖、目标下的命令和它们调用的程序往下找[^pcl-validation]<sup>,</sup>[^validation]。

例如，计数主题的 `board-benchmark` 会检查构建输入、调用 `perf-asm`，采集时还会探测板卡和可用核心。QEMU（指令集模拟器）里的两项检查需另行运行。`make verify` 检查模型行为，`make perf-check` 检查选定性能程序的输出。正式采集前可按[主题命令页](../../../topic/sample_consensus/normal-plane/count-within-distance/doc/run-command.md#从配置到验证)逐项核对[^board-make]<sup>,</sup>[^bench-make]。

## 配置读取与主题选择

在工作台根目录运行下面两条命令。第一条显示当前选择，第二条让 GNU Make 打印它将执行的命令。还没有板卡记录也可以试。

```bash
topic=sample_consensus/normal-plane/count-within-distance
make help TOPIC="$topic" COUNT_VERSION=pcl BENCH=count-contiguous
make -n report plot TOPIC="$topic" COUNT_VERSION=pcl BENCH=count-contiguous
```

第一行帮助应显示 `Topic: sample_consensus/normal-plane/count-within-distance`。如果只输入 `make`，默认目标也是 `help`，但工作台的默认主题是点字段，所以本例始终传入 `TOPIC`[^defaults]<sup>,</sup>[^root-make]。

### 根 Makefile 如何找到主题

根 Makefile 先根据自己的位置确定工作台根目录 `ROOT`，再依次读入三个文件。`include` 让 Make 在当前位置继续读取另一个文件。`-include` 允许本机配置文件缺省[^root-make]。

```make
ROOT := $(abspath $(dir $(lastword $(MAKEFILE_LIST))))
include $(ROOT)/config/default.mk
-include $(ROOT)/config/local.mk
include $(ROOT)/mk/env.mk
```

公共配置用 `?=` 给尚未定义的变量提供默认值。本机配置可以用普通赋值覆盖这些值，命令行赋值优先。`mk/env.mk` 把相对路径解释为工作台根目录下的路径，并解析交叉编译器、Python 和日志目录[^defaults]<sup>,</sup>[^env-make]<sup>,</sup>[^build-config]。

例如，GNU Make 内置的 `CXX` 是 `g++`。当它仍是内置值时，`mk/env.mk` 用 `CROSS_PREFIX` 拼出交叉编译器名称。若在命令行指定了 `CXX`，就使用指定的编译器。`root_path`、`tool_path` 和 `sh_quote` 怎样处理相对路径、程序名和引号，可查[路径与工具解析](../../mirror/mk/env.mk.md#路径与可执行文件)。

根 Makefile 在 `topic/` 下查找实际存在的主题入口，确认 `TOPIC` 只指定了一个已知主题后，读入这一行[^root-make]。

```make
include $(ROOT)/topic/$(TOPIC)/Makefile
```

本例选中[法线平面计数 Makefile](../../../topic/sample_consensus/normal-plane/count-within-distance/Makefile)。它选择测试驱动或性能程序，并在外层加载 [perf/mk/board.mk](../../../topic/sample_consensus/normal-plane/count-within-distance/perf/mk/board.mk)。这就解释了为什么在根 Makefile 里搜索 `board-benchmark:` 找不到定义。

| 参数 | 本例选择 | 省略时的行为 |
| --- | --- | --- |
| `TOPIC` | 法线平面内点计数 | 工作台默认选点字段 |
| `COUNT_VERSION` | `pcl`，直接读选定的 PCL 源码 | 本主题选当前默认补丁 |
| `BENCH` | `count-contiguous`，按顺序遍历 | 本主题选 `count`，打乱奇数索引 |
| `RUN_ID` | 回看时可指定已有编号 | 新采集生成编号，回看查最近尝试 |

`COUNT_VERSION` 是计数主题自己的版本变量。换主题时先看 `make help TOPIC=…`，再从主题 Makefile 找到实际读取的变量。需要了解连续、隔项和乱序三种访问的区别，可查[性能输入说明](../../../topic/sample_consensus/normal-plane/count-within-distance/doc/run-command.md#验证性能程序)[^topic-make]。

## 怎样从 Make 找到 Python

再看 `make -n report plot` 的输出。两行都调用主题的 `perf/util/workflow.py`，脚本名后依次是主题、任务、版本和动作。动作为什么一次是 `report`，另一次是 `plot`？`board.mk` 把它们写在同一条规则里[^board-make]。

```make
report report-detail plot print-run-id print-run-dir:
	@$(board_cmd) $@ $(board_store) $(board_use) $(PREVIEW_OPTION) \
	  $(if $(filter $(COUNT_CURRENT_VERSION) pcl,$(COUNT_VERSION)),$(PUBLISH_REPORT_OPTION))
```

开头的 `@` 让 Make 在正常运行时省略命令回显。中间的 `$@` 表示当前目标名。`board_cmd` 已经填好了脚本名、主题、任务和版本，`$@` 再填入这次要执行的动作。`board_store` 传入记录根目录，`board_use` 决定是否传入指定编号。

主题脚本读入主题、任务和版本，告诉公共的 `BoardWorkflow` 怎样校验计数、生成报告和画图。这个类再按动作执行。新采集分别进入 `begin()` 和 `collect_run()`，回看与绘图都进入 `offline()`。两条命令都能直接读记录，所以画图前无须先运行 `make report`[^workflow]<sup>,</sup>[^shared-workflow]。

若想亲自跑一遍，从[构建与验证](build.md)开始。主机已有完整批次时，可以直接[按编号回看](report.md#定位一次采集)。

## 参考资料

[^board-make]: [实板目标、运行目录与参数传递](../../../topic/sample_consensus/normal-plane/count-within-distance/perf/mk/board.mk)
[^shared-workflow]: [共用的 BoardWorkflow 及其离线校验](../../../util/lib/python/perf/workflow.py)
[^pcl-validation]: [PCL 计时前检查](../../../.agents/skills/pcl-workbench-validation/SKILL.md#计时前检查)
[^validation]: [Vecorge 性能对比与图表复核](../../../.agents/skills/vecorge-validation/SKILL.md#性能对比)
[^bench-make]: [性能程序的源码选择、检查与反汇编](../../../topic/sample_consensus/normal-plane/count-within-distance/perf/mk/bench.mk)
[^defaults]: [公共构建默认值](../../../config/default.mk)
[^root-make]: [根 Makefile 的配置读取、主题选择和失败处理](../../../Makefile)
[^env-make]: [路径、工具和运行编号的解析](../../../mk/env.mk)
[^build-config]: [主题构建的输入和配置优先级](../../config/topic-build.md)
[^topic-make]: [法线平面计数的版本、源文件与目标](../../../topic/sample_consensus/normal-plane/count-within-distance/Makefile)
[^workflow]: [计数主题的版本记录、计数检查与批次选择](../../../topic/sample_consensus/normal-plane/count-within-distance/perf/util/workflow.py)
