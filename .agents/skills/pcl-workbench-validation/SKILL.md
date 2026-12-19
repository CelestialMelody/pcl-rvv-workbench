---
name: pcl-workbench-validation
description: 在 PCL RVV 工作台优化前核对输入约定，或核对编译选项、用 QEMU 检查正确性、接入性能程序、采集板卡样本、离线复算和验收测量图。
---
# 主题正确性与性能验证

- 本页说明 PCL 主题怎样构建、判定和测量。
- 验证资产的取舍、独立预期值和测量依据采用 [Vecorge 验证规则](../vecorge-validation/SKILL.md)。
- 工作台工具自身的检查见[工具验收](#工具验收)。

## 实施前查 PCL 输入

- 涉及点云读写时，按[点云读写方式](../../../doc/workflow/point-access.md)检查公共助手、布局反例和当前函数的配对耗时。
- 迁移点字段接口时，按普通入口区分 `Fields`、`XYZMembers`、数组和访问函数。分别验证缺字段、注册别名、间隔、只读目标以及不依赖注册的路径。逐侧追踪 `offsetsFitU32` 的原云实参，用超界点号和短索引列表验证回退。复验历史补丁时同时核对两侧所含的公共头。
- 优化或迁移涉及浮点计算、阈值判定，或两条路径输出不一致时，按[数值差异处理流程](../../../doc/workflow/numerical-differences.md)主动构造边界用例，验证通用修法后再判断剩余误差。
- 在 PCL 官方 API 文档里搜索类名或函数名。查看类说明、参数说明和备注，确认调用者需要传入什么数据，是否需要提前处理。[PCL 官方 API 文档](https://pointclouds.org/documentation/)
- 文档里的 `Definition at line` 可以找到源码文件。回到工作台选用的 PCL 版本，查看实际调用和库自带的测试，确认数据从哪里来、调用前做过哪些处理。[通用核对步骤](../vecorge-validation/SKILL.md#优化前核对输入约定)
- 新增布局、数值检查或回退时，写明它保护的接口约定、调用方已经保证的条件及适合检查的位置。用最小用例区分常规输入和触发输入，核对实际分流和输出。检查条件每次调用只需确认一次时，放在入口。需要逐批或逐点检查时，说明原因并用对应输入验证。

## 验证资产与保留

- 工作台维护的测试和性能程序分别放在主题的 `test/` 与 `perf/`，命令、输入和结果路径见主题的命令页。
- 选用 PCL 库中已有测试时，先看它调用哪个函数、什么输入能触发要查的行为，以及结果出错时哪条断言会失败。
- PCL 库中已有测试用例已覆盖要查的行为，且能随主题构建并运行时，优先在主题 Makefile 中直接列入 `$(PCL_SOURCE_ROOT)/test/` 下的测试文件。
- 其余待查行为用 `test/src/case/` 中的工作台用例提供。
- 在主题的 `doc/test-command.md` 写明用例来源。为检查不同故障的用例分别给出可单独复跑的命令。
- 临时脚本和测试数据按[通用验证规则](../vecorge-validation/SKILL.md#正确性与工具验收)存入对应的 `tmp/` 阶段。

## 测试目的与判定

- 拷贝和算术用例的结果按[通用验证规则](../vecorge-validation/SKILL.md#正确性与工具验收)判定。
- 验证失败返回非零。
- 筛选不到预期用例或预期用例全部跳过时，入口明确报告。

## 程序与说明

- GoogleTest 运行用例优先按一例一份 `.cpp` 组织，由驱动链接。需要多处使用的输入和辅助函数由测试共享。
- 只做 `static_assert` 或模板实例化的源文件单列。核对运行数量时看 `verify` 日志中实际运行的用例数[^topic-make]。
- 测量同一操作的多个实现可共用性能程序。说明各方法使用的输入和计时边界。
- 测试、性能程序和专用脚本随主题维护，多个主题共用的工具放入 `util/`[^design]。
- 测试注释就近解释输入为何这样设置、断言在检查什么。语言按[注释与语言阶段](../pcl-workbench-authoring/SKILL.md#注释与语言阶段)选择。

## 编译模式与基线

- 当前两种模式默认都用 `-O3` 和同一含 V 扩展的目标指令集。优化级别由 `CXXFLAGS` 配置，指令集和向量位宽由 `ARCH_FLAGS` 配置[^defaults]。

| 构建模式              | 项目宏                     | 正确性驱动               | 性能程序                                  |
| --------------------- | -------------------------- | ------------------------ | ----------------------------------------- |
| `compiler-auto-vec` | `-U__RVV10__` 取消宏定义 | 关闭项目宏时的接口和行为 | 普通 C++ 路径，允许自动向量化             |
| `rvv`               | `-D__RVV10__` 定义宏     | 启用项目宏后的接口和实现 | 主题选定的显式 RVV（RISC-V 向量扩展）路径 |

- `__RVV10__` 决定编译时是否纳入受宏控制的显式 RVV 代码。启用后，有些函数会在每次调用时检查输入的尺寸、布局或参数。符合 RVV 实现要求时调用该实现，其他合法输入交给回退实现。
- 用[性能构建预览](../../../topic/common/rvv-point-kernel/doc/run-command.md#核对性能构建参数)核对编译选项。怀疑构建用了别处的 PCL 源码、头文件或库时，查[编译与加载来源](../../../doc/env/pcl/compilation.md#编译与加载来源检查)。
- 确认生成的指令和实际分流时，按[通用验证规则](../vecorge-validation/SKILL.md#确认比较对象)查最终程序的反汇编和运行结果[^bench-modes]。
- 调试时可将 `CXXFLAGS` 中的 `-O3` 换成 `-O0`，保留其余选项。Make 仍在 `CXXFLAGS` 之后按模式传入 `-U__RVV10__` 或 `-D__RVV10__`。
- 要验证程序能在无 V 环境运行，在 `ARCH_FLAGS` 中使用不含 V 的目标指令集，并链接匹配的库。
- 两种模式的用例源、实际运行数量和筛选方式见各主题命令页[^topic-make]。

### 候选实现来源

- 用头文件副本试验候选时，从对象旁的 `.o.d` 核对编译器实际读取的头文件。需要核对 `-I` 搜索顺序或宏时，查同一对象的 `.o.command`。
- 交付新增或改写的候选补丁时，在与补丁基线匹配的 PCL 源码副本运行 `git apply --check --whitespace=error-all`，记录检查的补丁及结果。[源码格式与补丁空白](../../../doc/workflow/pcl-patch.md#源码格式与补丁空白)
- 验证 PCL 接入补丁时，在隔离的 PCL 源码副本应用补丁。测试仍可由工作台组织。待测实现的依赖记录应指向副本中的 PCL 头、源码及正常依赖。
- 候选编入重建的 PCL 库时，从链接命令确认选用的库。使用共享库时，还要在实际运行环境确认加载的文件和符号绑定。[编译与加载来源检查](../../../doc/env/pcl/compilation.md#编译与加载来源检查)
- 确认源码或库的来源后，按通用规则核对实际调用的函数或内联指令。[确认比较对象](../vecorge-validation/SKILL.md#确认比较对象)

## 性能测量与测试接入

### 计时前检查

- 两侧的对照条件、测量记录、规模选择、扩档与图表复核由 [Vecorge 性能对比规则](../vecorge-validation/SKILL.md#性能对比)规定。
- 在 QEMU（仿真器）中用 `make verify` 运行正确性驱动，用 `make perf-check` 核对两份性能程序的输出。验收计时保护时，可以在 QEMU 核对采样请求是否被拒绝。
- 用 `make perf-asm` 查最终程序的被测函数。各主题支持的目标和参数见命令页。

### 性能结果格式

- 接入主题测量程序时，按通用规则定义输入、样本和统计指标，并沿用工作台的采集和汇总入口。[样本与汇总格式](../vecorge-validation/SKILL.md#样本与汇总格式)
- 每次成功计时输出一行 JSON。公共字段为 `benchmark`、`method`、`round`、`points`、`iterations`、`warmup` 和 `total_ns`。`total_ns` 保存整个计时区间的总纳秒数，主机核对采样计划后把记录写入 `sample.jsonl`。字段类型和取值见格式页[^sample-format]。
- `points` 记录输入规模。主题命令页写明它的含义和单位。
- 同一批次中，每个规模值对应一种输入设置。同一规模要测不同输入时，按设置分批采样，用各自的 `RUN_ID` 回查。已有不同 `BENCH` 时，分别运行对应任务。
- 其他条件可写在 `context.json` 或主题附加字段中。说明附加字段的含义与核对方式，有单位的值标明单位。
- 共用汇总写出 `summary.json`，按 `(points, iterations, warmup)` 分组，在组内按 `round` 配对。`ns_per_point` 按 `total_ns / (points × iterations)` 计算。[分组、字段和算例](../../../doc/output/perf.md#配对与汇总)
- 报告和图先确定展示的是每次调用还是单位工作量的耗时，再从同一批汇总换算成便于阅读的单位。每次调用的耗时为 `total_ns / iterations` 纳秒/次，展示时可换成微秒/次或毫秒/次。表头和纵轴标明单位，图上的点值和误差棒采用同一换算。[报告与图中的耗时换算](../../../doc/output/perf.md#报告与图中的耗时换算)

### 实板采集与离线汇总

1. 新采一批时，按主题命令页确认比较方法、输入规模和计时边界。用 `make check-board` 确认板卡和可用核心，再运行 `make board-benchmark`，将正确性日志与板卡样本分别保存。
2. 查询已有批次时，用 `TOPIC` 和 `RUN_ID` 指定记录。主题有多个测量任务时，离线命令同时指定该批的 `BENCH`。用 `make print-run-dir` 查到这一批的目录。
3. `context.json` 中的 `complete` 表示采集完成。主机将校验通过的板卡样本逐行写入 `sample.jsonl`。同目录保存 `summary.json` 和采集时的 `report.txt`。失败时查 `context.json` 和同批日志[^sample-format]。
4. 用 `make report` 或 `make report-detail` 查看报告，用 `make plot` 重绘。它们在主机读取该批样本，并核对复算的汇总与保存的汇总是否一致。
5. 主题提供 `perf-summary` 时，可复制 `sample.jsonl` 到临时目录，运行 `make perf-summary` 并用 `SAMPLE_FILE` 指向副本，再把生成的 `summary.json` 与原批汇总比较。[字段、单位与配对算例](../../../doc/output/perf.md#配对与汇总)

### 测量图验收

- 生成、重绘或审阅测量图时，按照 [AGENTS.md 的绘图入口](../../../AGENTS.md#本项目技能)使用绘图库技能。用报告指向的同批样本复算图值，并按报告中的阅读宽度检查标记、误差棒和刻度。[工作台复核方法](../../../doc/config/benchmark-plot.md#复核导出)

### 测试接入 PCL

先按[测试归属](../../../doc/workflow/pcl-patch.md#测试归属)逐项判断复用、留在工作台或单列 PCL 候选，确认目标架构上实际执行的断言及未覆盖的行为。

1. 按[正确性用例的选择](../../../doc/workflow/pcl-patch.md#怎样挑选正确性用例)核对公开行为、架构差异和允许的误差。
2. 交给 PCL 维护的用例按[通用测试规则](../vecorge-validation/SKILL.md#交给目标库维护的测试)整理，放在 PCL 的 `test/` 对应模块。
3. 按[测试补丁的存放位置](../../../doc/workflow/pcl-patch.md#测试补丁放在哪里)区分阶段评审与主题复跑。
4. 生产源码和测试分别审查、验证，写入与提交范围分别按本次授权确定。
5. 按[测试接入与复验](../../../doc/workflow/pcl-patch.md#测试接入与复验)核对原生目标、主题筛选和历史版本的实际执行结果。
6. 分流检查、反汇编核对和性能测量随工作台主题维护。

## 工具验收

- 按[通用工具验收](../vecorge-validation/SKILL.md#正确性与工具验收)检查构建与终端入口。工作台的实际命令见[命令执行教程](../../../doc/topic/console/tutorial.md#动手核对)，各调用层向外传递的返回值见[工作台退出码](../../../doc/topic/console/tutorial.md#工作台退出码)。

## 参考资料

[^topic-make]: [点字段主题的源集合、编译覆盖及运行分组](../../../topic/common/rvv-point-kernel/Makefile)

[^defaults]: [工作台默认优化级别、指令集与向量位宽](../../../config/default.mk)

[^bench-modes]: [性能程序的两种模式与宏开关](../../../topic/common/rvv-point-kernel/perf/mk/bench.mk)

[^design]: [工作台构建和主题职责](../pcl-workbench-layout/SKILL.md#主题资产与证据)

[^sample-format]: [目标硬件样本与原始结果格式](../../../doc/output/perf.md#原始样本)
