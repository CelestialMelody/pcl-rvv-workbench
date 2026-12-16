# DOTMOD 主题命令

- 从工作台根目录运行。通过 `TOPIC=recognition/dotmod` 选择点积模板匹配，使用配置所选 PCL 源码和支撑安装的配置头。验证驱动额外使用 GoogleTest 与 QEMU。[配置与安装](../../../../README.md#配置与预览)
- 入口覆盖公开的 `pcl::DOTMOD::detectTemplates()`。普通侧保留窗口子图，RVV 侧直接读取窗口，两侧共用响应缓冲区复用。[实现教程](../../../../doc/topic/recognition/dotmod/tutorial.md)

## 选择构建版本

- `TOPIC_VERSION=v0` 编译普通检测。
- 默认验证直接窗口评分（`TOPIC_VERSION=v1`）。普通模式编译 `PCL_SOURCE` 的 `dotmod.cpp`，RVV 模式编译版本补丁生成的 `dotmod.cpp`。
- `TOPIC_VERSION=pcl` 的两种模式都编译已接入的 PCL 源码，用于直接复验。[补丁清单](../patch/README.md) · [补丁工作流程](../../../../doc/workflow/pcl-patch.md)

**日常复验。** 使用工作台配置的 PCL 源码。

```bash
make verify TOPIC=recognition/dotmod TOPIC_VERSION=v1
make verify TOPIC=recognition/dotmod TOPIC_VERSION=pcl
```

**从同一基线复验**

- 可以把 PCL 提交 `b08aee9ac` 检出到独立目录，再把下方的 `"$pcl_base"` 换成该目录的路径。
- 该基线已经复用响应缓冲区，仍按普通方式评分。
- 两条命令分别检查普通实现和采用[向量评分补丁](../patch/README.md)的构建。
- 板卡采样也可用 `PCL_SOURCE` 指定同一目录。

```bash
make verify TOPIC=recognition/dotmod TOPIC_VERSION=v0 PCL_SOURCE="$pcl_base"
make verify TOPIC=recognition/dotmod TOPIC_VERSION=v1 PCL_SOURCE="$pcl_base"
```

## 构建和验证

```bash
make check-config TOPIC=recognition/dotmod
```

```bash
make build TOPIC=recognition/dotmod
```

```bash
make verify TOPIC=recognition/dotmod
```

- `build` 为所选版本生成 `test_dotmod`。`compiler-auto-vec` 取消定义 `__RVV10__`，`rvv` 定义它。两边从选定 PCL 源树编译 `quantizable_modality.cpp`、`mask_map.cpp`，共用 `-O3` 与含 RVV 的指令集。[构建入口说明](../../../../doc/mirror/topic/recognition/dotmod/Makefile.md)
- `verify` 检查最终符号，在 QEMU 为每个构建模式运行 5 项。用 `TEST_FILTER` 选择具名用例。空选择返回非零。[单项测试](test-command.md)
- 每个对象旁的 `.command` 和 `.d` 保存在 `build/topic/recognition/dotmod/<version>/<mode>/obj/`。用 `dotmod.o.command` 核对编译的 `.cpp`，用 `dotmod.o.d` 核对对应的 `dotmod.h`。补丁应用过程见 `log/topic/recognition/dotmod/<run_id>/<version>/prepare-pcl-overlay.log`。加 `DRY_RUN=1` 可预览命令。

## 检查性能程序

```bash
make perf-check TOPIC=recognition/dotmod
```

```bash
make perf-asm TOPIC=recognition/dotmod
```

- `perf-check` 构建两份 `bench_dotmod_detect_templates` 并运行非计时检查。在 32×24、36×27 和 64×48 图像上比较完整检测列表，分别应得到 32、72 和 640 条。两边同尺寸的校验值一致。
- `perf-asm` 检查最终程序中调用公开入口的指令、入口到两种实现的分流以及 RVV 的字节评分指令。日志名为 `dotmod-<mode>.asm`。
- 仅生成两份性能程序及编译记录时可以运行 `perf-build`。

```bash
make perf-build TOPIC=recognition/dotmod
```
- 性能二进制与构建记录在 `build/topic/recognition/dotmod/<version>/perf/`，QEMU 输出与反汇编在 `log/topic/recognition/dotmod/<run_id>/<version>/perf/`。采样期间重建的二进制有批次专用目录。

## 实板采样

- 在本机配置填写板卡和绑核选择。确认 SSH（远程登录）密钥可由非交互连接使用，再预检板型和目标核心。[配置字段](../../../../doc/config/topic-build.md)

```bash
make check-board TOPIC=recognition/dotmod
```

```bash
make board-benchmark TOPIC=recognition/dotmod
```

- 默认取 32、48、64、96、128、192、256、320、384、448、512 格图宽。图高为图宽的 3/4。固定 24×16 格模板、8 个模板、2 个合成模态、`bin_size=1` 和阈值 0.9。每档 6 轮，两边逐轮交换先后。每条样本先检查一次完整结果，再预热 1 次并计时 3 次，计时后再检查一次。
- 每次计时包括清空已有输出与一次完整检测。输入构造、模板登记、预热和结果核对在计时外。两侧均按调用复用输出容量，并在生产入口内复用按模板数分配的响应缓冲区。
- `BOARD_SIZES` 可指定 32–1024 之间、能被 4 整除的不同宽度。用 `BOARD_ROUNDS`、`BOARD_ITERATIONS` 和 `BOARD_WARMUP` 覆盖配对轮数、计时调用数与预热数。预热可取 0，仍先做一次检查。板端每条样本限时 120 秒，扩档时可用更少的计时调用并在同一条件下复测重叠档。选择新规模或改变计时条件时可先预览。

```bash
make board-benchmark TOPIC=recognition/dotmod DRY_RUN=1 \
  BOARD_SIZES='32 64' BOARD_ROUNDS=2
```

- 采集成功后显示简报。按 `RUN_ID` 在 `log/topic/recognition/dotmod/<run_id>/board/` 找到 `build/`、`board.log`、`context.json`、`sample.jsonl`、`summary.json` 和 `report.txt`。默认板卡二进制目录为 `build/topic/board/<run_id>/recognition/dotmod/perf/`。板端用单调时钟采样，仿真器用于检查执行与输出。[样本字段](../../../../doc/output/perf.md#原始样本)

### 复测小尺寸

- 复测沿用主批的每条样本设置，保留宽度 32、48、64 格，并在 32 到 48 格之间增加 36、40、44 格。每档 12 轮，共 144 条样本。[补测结果](../../../../doc/topic/recognition/dotmod/report.md#附录-b-小尺寸补测)

```bash
make board-benchmark TOPIC=recognition/dotmod \
  BOARD_SIZES='32 36 40 44 48 64' BOARD_ROUNDS=12
```

## 回看和重绘

```bash
make print-run-id TOPIC=recognition/dotmod
```

```bash
make report TOPIC=recognition/dotmod
```

```bash
make report-detail TOPIC=recognition/dotmod
```

```bash
make plot TOPIC=recognition/dotmod
```

- 发布正式报告的附件时，用 `RUN_ID` 选定报告对应批次，并给重绘命令加 `PUBLISH_REPORT=1`。主题的 `perf/report/dotmod_detect_templates/` 保存脱敏简报和论文版 PNG。[发布板卡证据](../../../../doc/output/perf.md#发布板卡证据)

- 省略 `RUN_ID` 时，根据 `TOPIC_VERSION` 选择该版本最近一次板卡尝试。用打印的编号作为 `RUN_ID` 可精确选择历史批次。失败批次可在 `board.log` 与 `context.json` 查原因。
- 简报显示每次调用的耗时中位数和同轮配对加速比。明细同时列每轮耗时与比值。绘图入口将同一批汇总导出为论文版与详版的 PNG、SVG 和 PDF，位于 `board/plot/paper/` 和 `board/plot/detail/`。复画成果报告的图时，显式选择 11 档主批的 `RUN_ID`。[安装绘图库](../../../../doc/config/benchmark-plot.md#安装绘图库) · [成果报告](../../../../doc/topic/recognition/dotmod/report.md)

- 下面的命令在样本副本上复算。协议中的 `points` 在本主题表示图宽，耗时由每条 `total_ns / iterations` 换为毫秒每次。配对加速比取同轮普通侧总纳秒除以 RVV 侧总纳秒。

```bash
run_dir=$(make --no-print-directory print-run-dir TOPIC=recognition/dotmod)
scratch=$(mktemp -d)
cp "$run_dir/sample.jsonl" "$scratch/sample.jsonl"
make perf-summary TOPIC=recognition/dotmod SAMPLE_FILE="$scratch/sample.jsonl"
cmp "$run_dir/summary.json" "$scratch/summary.json"
```
