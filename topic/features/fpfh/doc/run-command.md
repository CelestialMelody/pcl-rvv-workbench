# FPFH 加权合成命令

- 在工作台根目录运行。配置需指向带普通加权分支和配套回归用例的 PCL 源码、RISC-V 支撑安装、交叉编译器和 QEMU。GNU `patch` 默认从 `PATH` 查询。[工作副本设置](../../../../AGENTS.md#工作副本设置) · [构建配置](../../../../doc/config/topic-build.md)

## 选择构建版本

- `TOPIC_VERSION=v0` 编译普通加权。
- `TOPIC_VERSION=v1` 验证三段各 11 箱的历史专用 RVV 加权。[专用实现报告](../../../../doc/topic/features/fpfh/fixed-11-bins/report.md)
- `TOPIC_VERSION=v2` 验证按实际列数执行逐邻居有序拓宽归约的统一实现。
- 缺省验证按箱块在寄存器内逐箱累加的统一实现（`TOPIC_VERSION=v3`）。普通模式从 `PCL_SOURCE` 实例化，RVV 模式从版本补丁生成的头实例化。所有符合布局与参数约定的正箱数组合进入同一助手。[当前实现教程](../../../../doc/topic/features/fpfh/tutorial.md)
- `TOPIC_VERSION=pcl` 的两种模式都读已接入寄存器内累加实现的 PCL 源码，用于直接复验。旧源码仍采用固定箱数专用分流时，通过 `TOPIC_ADOPTED_PATCH_VERSION=v1` 指定其已接入补丁。[补丁清单](../patch/README.md) · [补丁工作流程](../../../../.agents/skills/pcl-workbench-layout/references/pcl-patch.md)

**日常复验。** 使用工作台配置的 PCL 源码。

```bash
make verify TOPIC=features/fpfh TOPIC_VERSION=v1
make verify TOPIC=features/fpfh TOPIC_VERSION=pcl
make verify TOPIC=features/fpfh TOPIC_VERSION=v2
make verify TOPIC=features/fpfh TOPIC_VERSION=v3
```

### 从同一基线复验

- 可以把 PCL 提交 `9b98b6ec1` 检出到独立目录，再把下方的 `"$pcl_base"` 换成该目录的路径。
- 该基线包含最初两项原生加权用例，使用普通 FPFH 加权。当前 PCL 源码含六项原生用例，可直接复跑旧补丁及全部当前回归测试。[不同源树的用例数](test-command.md#用例来源与计数)
- 下列命令分别检查普通实现和采用各项[向量加权补丁](../patch/README.md)的构建。
- 板卡采样也可用 `PCL_SOURCE` 指定同一目录。

```bash
make verify TOPIC=features/fpfh TOPIC_VERSION=v0 PCL_SOURCE="$pcl_base"
make verify TOPIC=features/fpfh TOPIC_VERSION=v1 PCL_SOURCE="$pcl_base"
make verify TOPIC=features/fpfh TOPIC_VERSION=v2 PCL_SOURCE="$pcl_base"
make verify TOPIC=features/fpfh TOPIC_VERSION=v3 PCL_SOURCE="$pcl_base"
```

## 配置与完整验证

1. 查入口、输入和测试源。配置通过时显示 `[OK] config features/fpfh`。

```bash
make help TOPIC=features/fpfh
make check-config TOPIC=features/fpfh
make list-tests TOPIC=features/fpfh
```

2. 构建 `test_fpfh`，核对最终程序中定义的加权入口，再用 QEMU 运行。使用当前 PCL 源码时，默认的寄存器内累加实现和逐邻居归约实现均在普通、RVV 模式分别通过 9 项和 11 项。专用实现分别通过 9 项和 10 项。具名用例和筛选方法见[单项测试](test-command.md)。

```bash
make build TOPIC=features/fpfh
make verify TOPIC=features/fpfh
```

- 预览可添加 `DRY_RUN=1`。实际构建把对象、`.command` 和测试程序写入 `build/topic/features/fpfh/<version>/<mode>/`，QEMU 与符号检查日志位于 `log/topic/features/fpfh/<run_id>/<version>/`。
- 应用补丁后，加权声明和实现头生成到 `pcl-overlay/features/include/`。
- 用测试的 `<mode>/obj/test_fpfh_weighting.o.d` 和性能程序的 `perf/<mode>/obj/bench_weighted_spfh.o.d` 查对应模式实际读取的 `fpfh.hpp`，用 `prepare-pcl-overlay.log` 查补丁处理。[构建入口说明](../../../../doc/mirror/topic/features/fpfh/Makefile.md)

3. 直接复验已接入的真实 PCL 库时，按[PCL 构建与安装](../../../../doc/env/pcl/rvv.md)重建 features 模块，并用[原生测试目标](test-command.md#pcl-原生测试目标)检查预实例化调用。将 `pcl_install` 设为独立 PCL 安装目录，通过 `PCL_INSTALL` 传给工作台，普通与 RVV 各自从所选源码编译加权实例。

```bash
make verify TOPIC=features/fpfh TOPIC_VERSION=pcl PCL_INSTALL="$pcl_install"
make perf-check TOPIC=features/fpfh TOPIC_VERSION=pcl PCL_INSTALL="$pcl_install" FPFH_CHECK_PROFILE='17 33 19 scattered'
```

## 性能程序与指令

1. `list-benches` 显示 `weighted_spfh`。主题只有一项测量任务。预览可核对两种模式的共同 `-O3`、ISA（指令集架构）选项及 `-U__RVV10__`、`-D__RVV10__`。

```bash
make list-benches TOPIC=features/fpfh
make perf-build TOPIC=features/fpfh DRY_RUN=1
```

2. 构建两份 `bench_weighted_spfh`，用 QEMU 对 1、8、16、32、64 个邻居条目核对 33 个箱。每侧输出五行最大绝对误差，成功时显示 `[PASS] verify bench_weighted_spfh`。

```bash
make perf-build TOPIC=features/fpfh
make perf-check TOPIC=features/fpfh
```

- 变长候选可用 `FPFH_CHECK_PROFILE` 指定三段箱数及访问顺序，检查 1、4、8、16、32、64、128、256、512 个邻居条目。箱数在 1 至 256 之间，访问顺序为 `sequential`、`scattered` 或 `reverse-odd`。每条输出包含相对数学参考和普通浮点公式的最大绝对箱差与下标。

```bash
make perf-check TOPIC=features/fpfh TOPIC_VERSION=v2 FPFH_CHECK_PROFILE='7 5 9 scattered'
make perf-check TOPIC=features/fpfh TOPIC_VERSION=v2 FPFH_CHECK_PROFILE='17 33 19 sequential'
make perf-check TOPIC=features/fpfh TOPIC_VERSION=v3 FPFH_CHECK_PROFILE='1 1 2 sequential'
make perf-check TOPIC=features/fpfh TOPIC_VERSION=v3 FPFH_CHECK_PROFILE='11 11 11 scattered'
```

3. 导出公开入口和该模式的加权实现。读取 `log/topic/features/fpfh/<run_id>/<version>/perf/weighting-<mode>.asm`，耗时由下一节的板卡入口采集。性能程序位于 `build/topic/features/fpfh/<version>/perf/<mode>/`。

```bash
make perf-asm TOPIC=features/fpfh
make perf-asm TOPIC=features/fpfh TOPIC_VERSION=v2
make perf-asm TOPIC=features/fpfh TOPIC_VERSION=v3
```

- 逐邻居归约实现的反汇编核对跨步读、float 乘/加、拓宽有序归约与 double 乘法后的窄化写回。
- 寄存器内累加实现的反汇编核对跨步读、float 乘/加、double 逐箱拓宽累加与段和归约，以及 double 缩放后的窄化写回。

## 板卡测量与报告

- `board-benchmark` 沿用三段各 11 箱和倒序奇数行的配对测量。统一加权的多箱数实验同时构建11/11/11 专用分流 和所选候选的性能程序，在目标板上按箱数组合及读取顺序采集三个程序。性能程序接受 `--measure METHOD NEIGHBORS ITERATIONS ROUND WARMUP B1 B2 B3 ORDER`，其中 `METHOD` 是对应程序的 `compiler-auto-vec` 或 `rvv`。[实验条件及复算口径](../../../../doc/topic/features/fpfh/report.md#实验设计)

1. 用 `BOARD_TARGET` 指定已配置的板卡 SSH 目标。通过 `BOARD_CPU` 指定核心，省略时选可用的首个 RVV 核。板卡需有 Python 3、`taskset` 和与二进制兼容的系统运行库。采样在私有目录部署两份程序与同一批 PCL 支撑库，开始前校验传输内容、CPU 与实际向量位宽[^board]<sup>,</sup>[^worker]。

```bash
make check-board TOPIC=features/fpfh
make board-benchmark TOPIC=features/fpfh DRY_RUN=1
```

2. 默认用 4、6、8、12、16、24、32、48、64、96、128 个邻居条目，共 11 个规模档位。每档六轮，每轮两种方法各产生一条样本，共 132 条。奇数轮普通 C++ 先运行，偶数轮显式 RVV 先运行。一个条目为零距离。每条样本预热 2,048 次调用，计时 32,768 次。采样完成后显示 `[PASS] board weighted_spfh` 和汇总表。

```bash
make board-benchmark TOPIC=features/fpfh
```

| 配置 | 用法 |
| --- | --- |
| `BOARD_SIZES` | 空格分隔的互异邻居条目数，每项 1 至 4,096 |
| `BOARD_ROUNDS` | 每档配对轮数，正整数 |
| `BOARD_ITERATIONS` | 各样本的计时调用次数，正整数 |
| `BOARD_WARMUP` | 各样本的预热调用次数，可取 0 |

- 例如预览 16 和 64 个邻居各两轮的冒烟计划时，横轴有两档，计划采集 8 条原始样本。

```bash
make board-benchmark TOPIC=features/fpfh DRY_RUN=1 BOARD_SIZES='16 64' BOARD_ROUNDS=2
```

3. 从最近一次板卡尝试取运行编号。也可直接给 `RUN_ID` 选择其他成功批次。报告和图会重新读取原始样本并核对汇总及逐箱误差。

```bash
run_id=$(make -s print-run-id TOPIC=features/fpfh)
make report TOPIC=features/fpfh RUN_ID="$run_id"
make report-detail TOPIC=features/fpfh RUN_ID="$run_id"
```

### 回落区间扩档复测

- 固定箱数专用实现的历史首次扫描在 128 个邻居条目时观察到加速比回落。下列命令选择专用补丁，重测原 11 档，在 96–144 附近加密并扩展到 512，共 21 档、252 条原始样本。每条计时 8,192 次调用，每档六轮，预热 2,048 次。[历史报告](../../../../doc/topic/features/fpfh/fixed-11-bins/report.md)

```bash
make board-benchmark TOPIC=features/fpfh TOPIC_VERSION=v1 \
  BOARD_SIZES='4 6 8 12 16 24 32 48 64 96 104 112 120 128 136 144 160 192 256 384 512' \
  BOARD_ROUNDS=6 BOARD_ITERATIONS=8192 BOARD_WARMUP=2048
```

## 离线重绘与复算

- 在 Make 使用的 Python 环境[安装 vecorge-plot](../../../../doc/config/benchmark-plot.md#安装绘图库)。每次从已完成的运行绘制每调用耗时和配对加速比。论文版与详版分别保存在 `plot/paper/` 和 `plot/detail/`，各有 PNG、SVG 和 PDF。

```bash
run_id=$(make -s print-run-id TOPIC=features/fpfh)
make plot TOPIC=features/fpfh RUN_ID="$run_id"
```

- 发布当前寄存器内累加实现的配对基准附件时，给相应批次的重绘命令加 `PUBLISH_REPORT=1`，主题的 `perf/report/weighted_spfh/` 保存脱敏简报和论文版 PNG。历史专用实现的附件归档于 `perf/report/fixed-11-bins/`。选择旧实现重绘时从批次目录取图。[发布板卡证据](../../../../doc/output/perf.md#发布板卡证据)
- 接入后实际 Release 共享库的独立三程序测量简报保存在 `perf/report/weighted_spfh/installed-release/summary.txt`，默认箱数的实板配对图及条件见[实际共享库复测](../../../../doc/topic/features/fpfh/report.md#接入后的实际-release-共享库复测)。该批完整原始样本和库链接、加载证据由接入阶段记录。

- 共用样本字段 `points` 在本主题表示邻居条目数。每调用耗时 `µs/call = total_ns / (1000 × iterations)`，配对加速比取同档同轮的普通 C++ 耗时除以 RVV 耗时。下面从一份样本副本重算 `summary.json`。

```bash
run_dir=$(make -s print-run-dir TOPIC=features/fpfh)
scratch=$(mktemp -d)
cp "$run_dir/sample.jsonl" "$scratch/sample.jsonl"
make perf-summary TOPIC=features/fpfh SAMPLE_FILE="$scratch/sample.jsonl"
cmp "$run_dir/summary.json" "$scratch/summary.json"
```

## 多程序加速比绘图

当前成果报告的前三幅图使用统一寄存器累加测量的顺序读取、分散读取和默认箱数补测三个批次。`plot_comparison.py` 从各批次原始 `sample.jsonl` 和 `context.json` 重新配对三种程序，并以通用 C++ 实现（`compiler-auto-vec`）为统一基线计算11/11/11 专用分流 与当前 RVV 的各轮加速比。它核对三份程序的部署校验值及保存的配对汇总，用同一组中位数和最小、最大值生成论文版与详版。

在工作台根目录按相应采样记录填写三个实际批次目录。完整输出包括两版 PNG、SVG、PDF 和逐个系列点的 `plot-points.tsv`。

```bash
.venv/bin/python topic/features/fpfh/perf/util/plot_comparison.py \
  --sequential "$sequential_run" --scattered "$scattered_run" \
  --default-extra "$default_extra_run" --output "$plot_output"
```

- 报告使用 `plot/paper/` 中的 `current-speedup-by-bins.svg`、`default-cumulative-speedup.svg`、`nondefault-cumulative-speedup.svg`，可从对应批次复算并在核对图面后复制到报告旁的 `img/`。本机阶段记录实际运行编号、导出日志及详版。 第四幅窄箱图来自通用 C++ / 当前 RVV 的两程序补测，完整分档数据和复算方法在本机阶段保存。[窄箱补测](../../../../doc/topic/features/fpfh/report.md#窄箱数的补测与分流条件)

## 查看产物

| 位置 | 内容 |
| --- | --- |
| `board/build/` | 本批编译与链接命令、诊断和最终程序反汇编 |
| `board/context.json` | 采样计划与状态、板卡环境、编译选项、PCL revision、部署文件的 SHA-256 和逐箱检查上界 |
| `board/board.log`、`board/sample.jsonl` | 实际执行顺序、部署诊断与逐条原始样本。样本增加 `max_abs_error`，为计时前后两次检查的最大绝对箱差 |
| `board/summary.json`、`board/report.txt` | 配对统计与离线可重印的完整文本 |

- `make print-run-dir TOPIC=features/fpfh` 默认显示寄存器内累加实现最近的板卡批次。
- 用 `TOPIC_VERSION=pcl` 选择直接编译 PCL 的最近批次，或用 `RUN_ID` 指定已有批次。
- 采样失败时先查 `context.json` 和构建或 SSH 日志，再以新的 `RUN_ID` 重跑。

## 修改展示配置

- [展示代码](../perf/util/presentation.py)在采集前和每次 `make report`、`make report-detail` 时读取[报告文案](../perf/config/report.toml)。重印保留采集时的 `report.txt`。[报告字段](../../../../doc/config/benchmark-report.md)
- 选用同一批记录执行 `make plot PUBLISH_REPORT=0`，程序读取[绘图配置](../perf/config/plot.toml)并替换本机 `board/plot/` 下的同名图。改图例可比较两版 SVG。改时间单位还要检查点值和观测区间。[绘图字段](../../../../doc/config/benchmark-plot.md)

## 参考资料

[^board]: [主机部署、轮换、校验与写盘](../../../../util/lib/python/perf/board.py)
[^worker]: [板端核心绑定、运行环境和私有目录](../../../../util/lib/python/perf/board_worker.py)
