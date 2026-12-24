# DOTMOD 主题命令

- 从工作台根目录运行。通过 `TOPIC=recognition/dotmod` 选择点积模板匹配，使用配置所选 PCL 源码和支撑安装的配置头。验证驱动额外使用 GoogleTest 与 QEMU。[配置与安装](../../../../README.md#配置与预览)
- 入口覆盖公开的 `pcl::DOTMOD::detectTemplates()`。普通侧保留窗口子图，RVV 侧直接读取窗口，两侧共用响应缓冲区复用。[实现教程](../../../../doc/topic/recognition/dotmod/tutorial.md)

## 选择构建版本

- `TOPIC_VERSION=v0` 编译普通检测。
- 默认验证直接窗口评分（`TOPIC_VERSION=v1`）。普通模式编译 `PCL_SOURCE` 的 `dotmod.cpp`，RVV 模式编译版本补丁生成的 `dotmod.cpp`。
- `TOPIC_VERSION=pcl` 的两种模式都编译已接入的 PCL 源码，用于直接复验。[补丁清单](../patch/README.md) · [补丁工作流程](../../../../.agents/skills/pcl-workbench-layout/references/pcl-patch.md)

**日常复验。** 使用工作台配置的 PCL 源码。

```bash
make verify TOPIC=recognition/dotmod TOPIC_VERSION=v1
make verify TOPIC=recognition/dotmod TOPIC_VERSION=pcl
```

## 从同一基线复验

从工作台根执行。将 `PCL_REPO` 设置为本机包含下列[官方上游提交](https://github.com/PointCloudLibrary/pcl/commit/c4cd7d4b8223559a8a33199184ed091ff8d4e3ed)的 PCL 仓库路径。保留工作台配置所需的交叉工具链、依赖、PCL 安装配置头和 QEMU。下面只在新目录创建源码副本，不更改原仓。初始化一个空仓库可避免副本位于其他仓库内时 Git 按父仓路径过滤补丁。

```bash
set -eo pipefail
upstream=c4cd7d4b8223559a8a33199184ed091ff8d4e3ed
pcl_base=$(mktemp -d)
git -C "${PCL_REPO:?请设置本机 PCL 仓库路径}" archive "$upstream" | tar -x -C "$pcl_base"
git -C "$pcl_base" init -q
prereq="$PWD/topic/recognition/dotmod/baseline/upstream.patch"
git -C "$pcl_base" apply --check --whitespace=error-all "$prereq"
git -C "$pcl_base" apply --whitespace=error-all "$prereq"
test -s "$pcl_base/test/recognition/test_dotmod.cpp"
```

[前置增量](../baseline/upstream.patch)补入 PCL 检测用例和响应缓冲区复用，此时仍按普通方式评分。继续在同一终端验证普通路径和四个显式分组。使用新的构建和日志目录区分日常直验与历史重放。

```bash
replay=$(mktemp -d)
args=(TOPIC=recognition/dotmod PCL_SOURCE="$pcl_base" BUILD_ROOT="$replay/build" LOG_ROOT="$replay/log")
make "${args[@]}" TOPIC_VERSION=v0 verify perf-check perf-asm
for m in m1 m2 m4 m8; do
  make "${args[@]}" TOPIC_VERSION=v1 DOTMOD_LMUL="$m" verify perf-check perf-asm || exit 1
done
```

普通模式通过七项。每组的普通和 RVV 模式也各通过七项。查看 [测试与分组说明](test-command.md)核对输出。默认分组的测试副本在 `$replay/build/recognition/dotmod/v1/pcl-overlay`，非默认组在 `v1` 与 `pcl-overlay` 之间多一层分组名。核对副本中的 `recognition/src/dotmod.cpp` 和最终指令。需要复测时保持相同的 `PCL_SOURCE` 和依赖条件，另选新运行编号。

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
- `verify` 检查最终符号，在 QEMU 为每个构建模式运行 7 项。用 `TEST_FILTER` 选择具名用例。空选择返回非零。[单项测试](test-command.md)
- 每个对象旁的 `.command` 和 `.d` 保存在 `build/topic/recognition/dotmod/<version>/<mode>/obj/`。用 `dotmod.o.command` 核对编译的 `.cpp`，用 `dotmod.o.d` 核对对应的 `dotmod.h`。补丁应用过程见 `log/topic/recognition/dotmod/<run_id>/<version>/prepare-pcl-overlay.log`。加 `DRY_RUN=1` 可预览命令。

## 检查性能程序

```bash
make perf-check TOPIC=recognition/dotmod
```

```bash
make perf-asm TOPIC=recognition/dotmod
```

- `perf-check` 构建两份 `bench_dotmod_detect_templates` 并运行非计时检查。在 32×24、36×27 和 64×48 图像上比较完整检测列表，分别应得到 32、72 和 640 条。另核对 96、128、256 格图宽及 12 个非整周期和批长边界窗口。两边同尺寸的校验值一致。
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

## 修改展示配置

- [展示代码](../perf/util/presentation.py)在采集前和每次 `make report`、`make report-detail` 时读取[报告文案](../perf/config/report.toml)。重印保留采集时的 `report.txt`。[报告字段](../../../../doc/config/benchmark-report.md)
- 选用同一批记录执行 `make plot PUBLISH_REPORT=0`，程序读取[绘图配置](../perf/config/plot.toml)并替换本机 `board/plot/` 下的同名图。改图例可比较两版 SVG。改时间单位还要检查点值和观测区间。[绘图字段](../../../../doc/config/benchmark-plot.md)

## 从归档重绘五程序结果

双程序的 `report` 和 `plot` 读取普通检测与默认直接评分的同批记录。要核对四种分组之间的差距，使用本节的 `lmul-*` 入口。两套入口的运行号、输入和汇总范围不同，分别复跑。分组图以同轮通用耗时除以各组耗时，简报最后三列另给出 m8 与 m1 的直接对照，`lmul-detail` 追加每轮总纳秒。

不需要板卡。选择下列命令中的一个归档名即可重印。使用新 RUN_ID，PUBLISH_REPORT=0 只向日志目录写入。

```bash
make TOPIC=recognition/dotmod DOTMOD_ARCHIVE=narrow-1 RUN_ID=review \
  PUBLISH_REPORT=0 lmul-dir lmul-report lmul-detail lmul-plot
```

- [归档清单](../perf/data/lmul/manifest.json)的键是可用名称。narrow-1、narrow-2、narrow-3 分别对应三个独立批次。controlled-1、controlled-2 与 fixed-1 比较有效宽度，edges-1、edges-2 检查容量边界，height-1 和 shallow-1 改变高度。每个名称只读取一份同名 CSV。不要合并不同批次的原始耗时。
- [读取程序](../perf/util/group_data.py)先查文件摘要与对应计划，再按行检查顺序、方法、输入、计时边界和输出。归档记录不需要私有部署文件。增删或更换一行会使重放失败。
- 结果在 LOG_ROOT 下 recognition/dotmod/&lt;RUN_ID&gt;/lmul/archive/&lt;归档名&gt;。省略 DOTMOD_ARCHIVE 则按本机原始批次重放。两种来源共享统计和绘图代码。分组目标不能用 DOTMOD_ARCHIVE 发起新采集。

## 比较直接评分的寄存器分组

先用[非零起点的跨批验证](test-command.md#非零起点与不同格宽)核对有效宽度。图像宽度决定行跨度，评分宽度是模板像素宽度除以每格像素数的整数商。[教程算例](../../../../doc/topic/recognition/dotmod/tutorial.md#257-格怎样累计六次命中)解释怎样检查两行得分。

从工作台根运行。仅 v1 支持显式 DOTMOD_LMUL，取 m1、m2、m4 或默认 m8。通用模式始终走原 C++。m8 沿用原目录，其余在 v1 下按分组隔离。在 v0 或 pcl 上指定分组、用非默认分组运行原双程序采集或回看都会失败。[分组原理](../../../../doc/topic/recognition/dotmod/tutorial.md#一行需要几批)

```bash
T=recognition/dotmod
for m in m1 m2 m4 m8; do
  make TOPIC=$T DOTMOD_LMUL=$m verify perf-check perf-asm || exit 1
done
make TOPIC=$T lmul-test lmul-build
```

五程序使用独立目标，省略 DOTMOD_LMUL。首次采集先运行 check-board 及 pilot。DOTMOD_LOCK 由采集器读取，应设为同一板卡所有任务共用的绝对锁路径，不再外套锁。每次使用新 RUN_ID。运行时检查 CPU、部署哈希、VLEN、分批与有序输出。锁内重新部署、预热与清理，退出锁后复算。采集依赖板端 Python 3、taskset、ldd 和可非交互连接的 SSH。

```bash
make TOPIC=$T check-board
make TOPIC=$T lmul-board DOTMOD_PROFILE=pilot DOTMOD_BATCH=1 \
  DOTMOD_LOCK="${board_lock:?}" RUN_ID="${pilot_id:?}"
for b in 1 2 3; do
  make TOPIC=$T lmul-board DOTMOD_PROFILE=narrow DOTMOD_BATCH=$b \
    DOTMOD_LOCK="$board_lock" RUN_ID="${prefix:?}-$b" || exit 1
done
```

- narrow 固定 24×16，图宽 32、64、96、128、256，每条计 64、6、3、3、1 次。各档十轮，五个循环排列及其反序，每种方法每个位置两次。DOTMOD_BATCH 取 1、2、3，改变基础顺序及轮序。
- height 固定 56×32 个位置，窗高 4、8、16、32。controlled 固定 32×16 个位置，fixed 固定 272×24 图。后两者窗高 16，宽 24、32、48、64、96、128、192、256。shallow 将 controlled 的窗高改成 4，保留 32×16 个起点和原图步幅。edges 查四个批长两侧，holdout 预留 40、56、80、112、160、224。诊断每档五轮，pilot 仅一轮。[参数与顺序](../perf/util/groups.py)
- 每批 LOG_ROOT 下 recognition/dotmod/&lt;RUN_ID&gt;/lmul 中的 plan.json 和 events.jsonl 是离线重放最小输入。将两者复制到空日志根的同一相对位置。若保留原始 build，须同时保留 objects 供来源检查。不要以旧双程序或三程序样本填充。
- [复算脚本](../perf/util/group_report.py) 每次重新核验计划和有序校验值，读取[表格](../perf/config/lmul/report.toml)，绘图时另读[图例](../perf/config/lmul/plot.toml)。summary.json 依次保存中位数、最小、最大。brief.txt 和 detail.txt 分别由简报和明细入口写入，plot 下有两版图。仅写日志，不发布。

```bash
make TOPIC=$T RUN_ID="$prefix-1" PUBLISH_REPORT=0 lmul-dir lmul-report lmul-detail lmul-plot
```

## 单行与分流诊断

```bash
make TOPIC=recognition/dotmod lmul-diagnostics
make TOPIC=recognition/dotmod lmul-probes
```

第一条只需工作台 Python 环境。它从[独立诊断样本](../perf/data/lmul/README.md)核对行数、顺序、条件与输出后打印中位数。行微测的单位是每次指令链或每行纳秒。分流表先列通用总耗时除以同轮各实现总耗时，末列另报分流相对固定组或强制 m8 入口的耗时比和范围。

第二条使用默认 v1、交叉工具链及 QEMU，先构建四组并检查最终指令，再在 build/topic/recognition/dotmod/v1/probes 生成独立诊断程序。没有修改生产类或默认选择。仅在目标板和共用锁内计时。row-m1、row-m2、row-m4、row-m8 加 --check 做无计时验证，不带参数时输出逐项 CSV。select 和 forced/select 的检查命令与性能程序相同。下例在板端二进制目录执行，仅做校验。

```bash
./select --validate select 256 32 224 16 3 1 1
./forced/select --validate forced 256 32 224 16 3 1 1
```

计时用 --window 替换 --validate。位置参数依次为实现、图宽高、窗宽高、调用次数、轮号、预热次数。值为正，预热可为零，图高大于窗高，图宽至少比窗宽多 7 格，图尺寸不超过 1024。实际检测计时上下界见[教程](../../../../doc/topic/recognition/dotmod/tutorial.md#从调用到计时)。
