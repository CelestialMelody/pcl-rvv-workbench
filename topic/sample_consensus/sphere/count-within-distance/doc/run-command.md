# 运行球模型内点计数主题

- 在工作台根目录运行本页命令。
- 构建使用 RISC-V 交叉工具链、QEMU（指令集模拟器）、当前 PCL 源码及其支撑安装。
- 首次运行前按[工作台配置](../../../../../README.md#配置与预览)核对工具和依赖位置。
- 默认实现在公开计数入口核对点型和字节偏移范围，再选择普通计数或显式 RISC-V 向量扩展（RVV）计数。[补丁清单](../patch/README.md)

## 复算双程序归档

在根目录的同一终端设置主题。只回看数据需要 Python 3.11 以上、工作台终端依赖和已安装的[绘图库](../../../../../doc/config/benchmark-plot.md#安装绘图库)，无需 PCL 安装或板卡。

```bash
sphere_topic=sample_consensus/sphere/count-within-distance
```

用[八批配对表](../perf/data/count.csv)分开重算各批普通与向量计数，输出 87 行。提前收窄阈值的尾批有 10 档，其余七批各有 11 档。每批只与自身同轮普通侧比较。

```bash
make count-history TOPIC="$sphere_topic" RUN_ID=archive
```

只重绘按布局分段读取的 11 档主批，核对 65,536 项的普通/分段中位数约 4.0608。输出在 `log/topic/<主题>/count-history/archive/`，含 report.txt、summary.json 和 plot 下的两版图，不替换原图。以下归档目标不指定版本或分组，`RUN_ID` 只选择本次离线产物目录。

```bash
make count-history-plot TOPIC="$sphere_topic" RUN_ID=archive PUBLISH_REPORT=0
```

## 配置与验证

- 用 `make help` 查看主题目标。
- 配置检查成功时显示 `[OK] config`。
- 使用含两项新增原生测试的 PCL 源码时，默认验证在普通模式运行 14 项，显式 RVV 模式运行 15 项。[单项测试](test-command.md)
- 两种模式通过后显示 `[PASS] verify`。

```bash
sphere_topic=sample_consensus/sphere/count-within-distance
make help TOPIC="$sphere_topic"
make check-config TOPIC="$sphere_topic"
make verify TOPIC="$sphere_topic"
```

## 直接复验 PCL 源码

- 将 `PCL_SOURCE` 指向已接入球模型 RVV 计数的源码树。
- `TOPIC_VERSION=pcl` 让普通与向量两侧直接读取这棵源码树的球模型头文件。
- 两侧由测试程序实例化模板，分别用 `-U__RVV10__` 和 `-D__RVV10__` 选择计数路径。
- `verify` 应通过普通模式 14 项和 RVV 模式 15 项。
- RVV 多出的一项直接对比临界点的普通计数与公开计数。[原生用例](test-command.md#原生调用与计数)
- 再用 `perf-asm` 确认最终程序中 `PointXYZ` 使用索引分段加载。
- 若提示缺少 `vluxseg3ei32.v`，先核对 `PCL_SOURCE` 是否包含当前球模型的分段读法。

```bash
sphere_topic=sample_consensus/sphere/count-within-distance
make check-config TOPIC="$sphere_topic" TOPIC_VERSION=pcl
make verify TOPIC="$sphere_topic" TOPIC_VERSION=pcl
make perf-check TOPIC="$sphere_topic" TOPIC_VERSION=pcl
make perf-asm TOPIC="$sphere_topic" TOPIC_VERSION=pcl
```

- 使用预实例化版本时，需从接入后的源码[重建并安装 sample_consensus 模块](../../../../../doc/env/pcl/compilation.md#更新-pcl-模块库)。
- 调用方从安装头读取声明后，按[编译与加载来源检查](../../../../../doc/env/pcl/compilation.md#编译与加载来源检查)确认实际加载的共享库与符号绑定。

## 核对构建来源

- 默认实现按索引分段读取相邻 XYZ，有间隔时逐字段读。
- 两种读法都用双精度计算界限，按 z、y、x 的顺序累加平方项。
- 单独运行普通 C++ 基线时指定 `TOPIC_VERSION=v0`。
- 两项已注册坐标的自定义点型回退用例可用默认实现和普通基线复跑。[单项测试](test-command.md#索引和回退)
- 复现提前将阈值转为单精度的路径时指定 `TOPIC_VERSION=v1`[^build]。
- 复现加入入口检查前的双精度界限实现时指定 `TOPIC_VERSION=v2`[^build]。
- 上述两种历史补丁在普通和显式 RVV 模式下各运行 12 项。
- 复现曾在零阈值和正阈值多计一点的累加顺序时，指定 `TOPIC_VERSION=v3`。[边界用例](test-command.md#阈值和计算次序)
- 检查点型并按 x、y、z 累加时，两种模式各运行 14 项。改为按 z、y、x 累加后，默认加入 RVV 临界点回归测试。
- 两种构建模式采用相同的优化级别和目标指令集。
- 普通模式允许编译器自动向量化。

```bash
make verify TOPIC="$sphere_topic" TOPIC_VERSION=v0
```

- `perf-check` 用 QEMU 检查六种索引规模的公开计数。
- 8192 个索引的工作负载应返回 1660 个内点。

```bash
make perf-check TOPIC="$sphere_topic"
```

- `perf-asm` 检查最终测量程序的反汇编。
- 默认实现的公开入口含点云大小分支。
- 对 `PointXYZ`，当前实现使用一条 `vluxseg3ei32.v` 读取 XYZ。
- 逐字段读取并按 z、y、x 累加时（`TOPIC_VERSION=v4`），应看到三条 `vluxei32.v`。
- 两者都要检查索引加载、球壳上下界比较、`vmand.mm` 和 `vcpop.m`。

```bash
make perf-asm TOPIC="$sphere_topic"
```

- 从 `build/topic/<TOPIC>/<版本>/perf/count/<模式>/obj/bench_sphere_count.o.d` 查看实际头文件依赖。
- 从相邻的 `.o.command` 查看编译参数。
- 普通模式的球模型头文件来自 `PCL_SOURCE`。
- 选择补丁版本时，显式 RVV 模式的两个球模型头文件来自本次构建的 `pcl-overlay`[^build]。
- 选择 `pcl` 时，两个模式的球模型依赖均应来自 `PCL_SOURCE`。
- 反汇编日志位于 Make 输出所指向的 `log/topic/<TOPIC>/<run_id>/<版本>/perf/count/`。

## 从已应用补丁的副本复跑

- `PCL_SOURCE` 可以使用已接入优化的 PCL 工作树或已应用相同补丁的隔离副本。
- `TOPIC_ADOPTED_PATCH_VERSION` 默认识别按布局选择读法的补丁（`v5`）[^build]。
- 若源码逐字段读取并按 z、y、x 累加，设 `TOPIC_ADOPTED_PATCH_VERSION=v4`。
- 若副本检查点型并按 x、y、z 累加，设 `TOPIC_ADOPTED_PATCH_VERSION=v3`。
- 工作台先在构建副本反向应用已含补丁，再应用 `TOPIC_VERSION` 所选补丁[^overlay]。
- 用以下命令分别复跑逐字段读取和按布局选择读法的实现。

```bash
make verify TOPIC="$sphere_topic" TOPIC_VERSION=v4
make perf-asm TOPIC="$sphere_topic" TOPIC_VERSION=v4
make verify TOPIC="$sphere_topic" TOPIC_VERSION=v5
make perf-asm TOPIC="$sphere_topic" TOPIC_VERSION=v5
```

## 比较取点方式

- [取点对照](../../../../../doc/topic/sample_consensus/sphere/count-within-distance/report.md#附录-取点方式逐档对照)中，两种实现均按 z、y、x 累加，区别在于始终逐字段读取还是按点内坐标间隔选择读法。
- 用上面的 `perf-asm` 命令分别核对两份程序的加载指令。
- 两种版本共用[计数程序](../perf/src/bench_sphere_count.cpp)的点云、球参数、参考值和计时范围。
- 程序默认每四个索引交换前两个。
- 历史直编对照固定 m2。递增使用 iota，完全打乱用 std::mt19937 种子 12345 和 std::shuffle。三程序逐轮轮换首位，三种顺序各 13 档。另有局部换位短尾和乱序两批补测。
- [归一化表](../perf/data/access.csv)共 684 行，每行保留同一轮的普通、逐字段与分段总纳秒。各组先分别取同轮普通/逐字段及普通/分段，再求中位数。逐字段/分段只用于分析读法。
- [设置主题](#复算双程序归档)后从工作台根运行。检查 17 项局部换位的普通/逐字段约 0.9669、普通/分段约 1.7099。完整报告另有逐轮表。

```bash
make access-report TOPIC="$sphere_topic" RUN_ID=archive
```

```bash
make access-report-detail TOPIC="$sphere_topic" RUN_ID=archive
```

```bash
make access-plot TOPIC="$sphere_topic" RUN_ID=archive PUBLISH_REPORT=0
```

- 到 `log/topic/<主题>/v5/access/archive/analysis/history/` 查看逐轮统计和 plot 下的三幅双版图。图只取每轮计时 32 次的主对照。补测保留在简报和统计表内。
- 下方常规采集每批只对比普通与一种向量实现，无法用两批计时重建三方法同轮数据。

## 采集板卡样本

- 实板采集需要可用的 SSH（远程登录）与目标板卡配置。
- 先用 `make check-board` 确认目标板卡。
- 多主题共用一块板卡时逐批计时。

```bash
make check-board TOPIC="$sphere_topic" TOPIC_VERSION=pcl
```

```bash
make board-benchmark TOPIC="$sphere_topic" TOPIC_VERSION=pcl BOARD_ITERATIONS=200
```

- 上面的命令复现[报告](../../../../../doc/topic/sample_consensus/sphere/count-within-distance/report.md#实验设置)所用的 11 个规模，每档 6 轮。
- 每个规模和轮次各采一条普通 C++ 样本和一条显式 RVV 样本。
- 报告每条样本先预热 5 次，再计时 200 次公开调用。
- 省略 `BOARD_ITERATIONS=200` 时，每条样本默认计时 30 次。
- 可用 `BOARD_SIZES`、`BOARD_ROUNDS`、`BOARD_ITERATIONS` 和 `BOARD_WARMUP` 覆盖采样默认值[^sampling]。
- `points` 表示一次调用传入的索引数，每个索引访问一个 `PointXYZ`。
- 每四项交换前一对索引，在按索引取数时保留局部性。
- `inliers` 保存实际内点数。
- `expected_inliers` 保存双精度径向距离得到的参考内点数。
- 采样逐条核对两种内点数，并检查同一规模的配对计数一致[^format]。
- 计时覆盖已准备好模型的公开调用，包括模型检查、分流、索引循环和返回计数。
- 点云生成、索引设置、预热与参考计算在计时区间外。

## 回看与重绘

- 用指定版本和对应的 `RUN_ID` 选择板卡记录。
- 省略编号时，`print-run-id` 返回该版本最近一次板卡尝试的编号。
- 报告主批直接编译 PCL 源码中的球模型计数。
- 简报的 `implementation` 行应显示 `RVV, PCL segmented XYZ`，`sampling` 行应显示 `200 timed`。[实板逐档结果](../../../../../doc/topic/sample_consensus/sphere/count-within-distance/report.md#附录-实板逐档结果)

```bash
sphere_run=$(make --no-print-directory print-run-id TOPIC="$sphere_topic" TOPIC_VERSION=pcl)
make print-run-dir TOPIC="$sphere_topic" TOPIC_VERSION=pcl RUN_ID="$sphere_run"
```

```bash
make report TOPIC="$sphere_topic" TOPIC_VERSION=pcl RUN_ID="$sphere_run"
```

```bash
make report-detail TOPIC="$sphere_topic" TOPIC_VERSION=pcl RUN_ID="$sphere_run"
```

```bash
make plot TOPIC="$sphere_topic" TOPIC_VERSION=pcl RUN_ID="$sphere_run" PUBLISH_REPORT=0
```

- `make plot` 从指定批次的原始样本复算后重绘。
- 直接编译 PCL 或使用按布局读取的默认补丁时，`make plot` 默认导出公开简报和论文版 SVG[^publication]。
- 回看其他批次时，在 `make plot` 后加 `PUBLISH_REPORT=0` 将重绘结果保存在批次目录内[^publication]。
- 批次文件位于 `log/topic/<TOPIC>/<版本>/<run_id>/board/`。
- 提前将阈值转为单精度的历史批次路径省略版本目录。
- `sample.jsonl` 保存原始样本。
- `context.json` 保存采集状态与构建归属。
- 新批次的 `build.xyz_load` 记录 `PointXYZ` 的实际取点指令。
- `summary.json` 保存配对统计。
- `report.txt` 保存完整终端报告。
- 重绘产物保存在所选批次的 `plot/`。
- 回看旧批次时，在相应命令中指定[补丁版本](../patch/README.md)和对应批次编号。

## 修改展示配置

- [报告配置](../perf/config/report.toml)由 [presentation.py](../perf/util/presentation.py) 的 `load_report_text` 读取。常规采集在连接前取文案，`report`、`report-detail` 及归档重印和正式导出均重读当前配置。修改 `notes` 第一条，重印同一编号应只改变说明。报告列按 µs/次计算。
- [绘图配置](../perf/config/plot.toml)由同一文件的 `plot_options` 读取。常规系列用 `series.rvv`，读法对照用 fields、segment，分组对照用 m2、m1。修改 `series.m1.label` 后用相同编号重绘，右侧标题与图例应同步变化。把 `axes.time_unit` 从 us 改为 ms 时，常规耗时图的点和棒端同时除以 1,000，加速图与报告数值不变。
- 检查配置时先用副本。删除配置、给表头少写一列、将点形改成 invalid-marker 或单位改成 minutes，应提示对应 TOML 和原因，Make 非零退出。修正后按原编号复验。参看[报告字段](../../../../../doc/config/benchmark-report.md#共用报告入口)和[绘图字段](../../../../../doc/config/benchmark-plot.md#每调用耗时图)。

### 导出论文版与简报

- 先用 `PUBLISH_REPORT=0` 核对两种版式。对上述 `plot`、`access-plot` 或下文的 `lmul-plot`，确认批次、程序、单位和范围后，才可在准备发布的副本中改为 `PUBLISH_REPORT=1` 重跑。默认值为 1，会替换本项的图目录及简报目录。
- 双程序的当前补丁和 PCL 直编共用 count 目录。正文原图来自 PCL 直编分段主批，其他批次重绘时务必传 0。三程序归档分别使用 access 和 lmul，新采分组使用 lmul-replay。图片在 `doc/topic/<主题>/img/<任务>/`，简报在 `topic/<主题>/perf/report/<任务>/summary.txt`，配对输入独立保存在 perf/data。
- 论文版与详版都导出 PNG、SVG、PDF。正式图只取论文版 SVG。详版和含真实编号、设备状态的本机日志保留在原运行目录。

## V5 分组对照

[主题 Makefile](../Makefile) 只在 `TOPIC_VERSION=v5` 接受显式的 `SPHERE_LMUL`，可选 `m2`（默认）和 `m1`。省略该变量时，`v0` 到 `v5` 及 `pcl` 沿用原入口。其他版本显式传分组、空值、多个值或未知值都会报错。分组三程序目标一次选择两种分组，从默认 V5 调用。单独选 m1 时禁止旧的双程序采集、报告、绘图和批次查询，以免样本归到默认 V5。

### 先复算历史样本

在工作台根目录运行。复算用 Python 3.11 或更新版本，绘图需要[绘图库](../../../../../doc/config/benchmark-plot.md)。下列命令不连接板卡。

```bash
sphere_topic=sample_consensus/sphere/count-within-distance
make lmul-report TOPIC="$sphere_topic" RUN_ID=archive PUBLISH_REPORT=0
```

```bash
make lmul-report-detail TOPIC="$sphere_topic" RUN_ID=archive
```

```bash
make lmul-plot TOPIC="$sphere_topic" RUN_ID=archive PUBLISH_REPORT=0
```

默认从[首轮配对表](../perf/data/lmul.csv)复算。每行对应三条原计时，54 行覆盖 162 条样本。程序先核对表摘要、输入、轮号、内点数、预热与计时次数。主组普通/m2、普通/m1 应为 4.0453、3.3416，另列 m2/m1 为 0.8253，百万项乱序约为 0.9972。[九组结果与解释](../../../../../doc/topic/sample_consensus/sphere/count-within-distance/report.md#固定分段读取的分组对照)

输出在 `log/topic/<主题>/v5/lmul/archive/analysis/history/`。两幅子图分别为普通/m2 和普通/m1，九个离散位置相同。Swap、Asc.、Mix 表示局部换位、递增和完全乱序。点为同轮比值的中位数，竖线取最小至最大值。大于 1 表示该向量程序更快。

### 从保留的原始记录重建配对表

只有保留了对应批次原件时才需执行此步。设置 `LMUL_RAW` 指向原始 162 行文件。将 `ORDERED`、`LOCAL`、`SHUFFLED`、`TAIL`、`RANDOM` 分别指向递增、局部换位、乱序主测及两批补测的目录，每个目录含 context.json、sample.jsonl。使用新的输出目录。

```bash
study_dir=$(mktemp -d)
```

```bash
python3 -B "topic/$sphere_topic/perf/util/pairs.py" lmul "$study_dir/lmul.csv" "$LMUL_RAW"
```

```bash
python3 -B "topic/$sphere_topic/perf/util/pairs.py" access "$study_dir/access.csv" \
  "$ORDERED" "$LOCAL" "$SHUFFLED" "$TAIL" "$RANDOM"
```

```bash
cmp "$study_dir/lmul.csv" "topic/$sphere_topic/perf/data/lmul.csv"
```

```bash
cmp "$study_dir/access.csv" "topic/$sphere_topic/perf/data/access.csv"
```

两次比较都应无输出且退出零。原直编批次的向量侧均标为 rvv，按外层 variant 和六种顺序区分，再逐一核对[点号摘要](../perf/data/inputs.json)。脚本拒绝覆盖既有文件。也可通过 `SPHERE_SAMPLES="$LMUL_RAW"` 直接复算原批，原件与公开配对表使用相同的统计口径。

### 重放与验证

使用具备当前点字段接口的 PCL 源码和匹配安装。在上文定义 `sphere_topic` 后运行。

```bash
make check-config TOPIC="$sphere_topic" TOPIC_VERSION=v5
make verify TOPIC="$sphere_topic" TOPIC_VERSION=v5
make verify TOPIC="$sphere_topic" TOPIC_VERSION=v5 SPHERE_LMUL=m1
for group in m2 m1 m2; do
  make perf-check perf-asm TOPIC="$sphere_topic" TOPIC_VERSION=v5 SPHERE_LMUL="$group"
done
make lmul-check TOPIC="$sphere_topic" RUN_ID=groups
python3 -B "topic/$sphere_topic/perf/util/test_lmul.py"
```

- 两组完整测试均应通过普通 14 项、RVV 15 项。[尾批与分组检查](test-command.md#分组变体)
- 默认程序在 `build/topic/<主题>/v5/perf/count/`，m1 在 `v5/m1/perf/count/`。各自的 `rvv/obj/bench_sphere_count.o.d` 应引用本组副本的球模型头。m1 同时从副本读取 `rvv_point_traits.h` 和 `impl/rvv_point_load.hpp`。普通模式直接读取 PCL 源码。切回默认时应再次看到 e32,m2。
- `lmul-check` 为两组各在 `perf/count` 前加一层 `study/`，从 QEMU 检查九组公开计数和模型中的点号摘要，核对最终 XYZ 索引分段加载与掩码计数时的分组。预期输出 `Verified 27 counts and index digests`。在 `log/topic/<主题>/groups/v5/` 下查 `study/perf/count/count-rvv.asm` 与 `m1/study/perf/count/count-rvv.asm`。普通程序取默认组的一份。
- 首轮直接编译 PCL 并读取实际点号文件。重放从 V5 补丁生成副本，用[共用点号函数](../../../../common/rvv-point-kernel/perf/include/xyz_index_input.hpp)生成三种排列。乱序使用 mt19937 种子 12345 和 std::shuffle。不同标准库生成的排列可能不同，实际摘要不匹配时停止。

### 新批次的同轮采集

只有需要新数据时才运行。先在本机配置 `BOARD_TARGET` 和 `BOARD_CPU`，使用空闲的 Jupiter，复现首轮选 CPU 4。板端需要 Python 3、taskset、tar、sha256sum。默认锁为当前工作台根的 `build/jupiter-board-sampling.lock`。多个副本共享板卡时将 `SPHERE_LOCK` 设为同一绝对路径。采集器内部加锁，外层不要重复加锁。

```bash
sphere_lock="$PWD/build/jupiter-board-sampling.lock"
batch="sphere-$(date -u +%Y%m%dT%H%M%S)"
make lmul-smoke TOPIC="$sphere_topic" RUN_ID="$batch-smoke" SPHERE_LOCK="$sphere_lock"
```

冒烟仅在局部换位 65,536 项各预热一次、计时两次，三条记录只写入独立的 events.jsonl。以下完整命令会新采 162 条。两种命令均自动先做 `lmul-check`，板端检查核心空闲情况和向量位宽，部署、预热、交错与清理共用一次锁。使用未占用的批次编号。

```bash
make lmul-board TOPIC="$sphere_topic" RUN_ID="$batch" SPHERE_LOCK="$sphere_lock"
samples="log/topic/$sphere_topic/v5/lmul/$batch/sample.jsonl"
make lmul-report lmul-plot TOPIC="$sphere_topic" SPHERE_SAMPLES="$samples" RUN_ID="$batch" PUBLISH_REPORT=0
```

只有新批次的样本才指定上一步的 `SPHERE_SAMPLES`。新记录的外层 `variant` 和内层 `method` 必须同时为 plain、m2 或 m1，同一批次的 `run` 必须一致。批次目录的 hashes、board.log 和 events.jsonl 保存部署摘要、诊断和实际顺序，完整配对通过后才写 sample.jsonl。复算写入该批的 `analysis/replay/`。普通双程序的 `BOARD_ITERATIONS` 等覆盖项不改变本对照的固定计划。

## 参考资料

[^build]: [球模型计数补丁](../patch/README.md)
[^overlay]: [补丁副本的正反向检查](../../../../../.agents/skills/pcl-workbench-layout/references/pcl-patch.md#基线补丁的正反向检查)
[^sampling]: [采样默认值](../perf/config/sampling.mk)
[^format]: [性能记录字段与配对汇总](../../../../../doc/output/perf.md)
[^publication]: [发布板卡证据](../../../../../doc/output/perf.md#发布板卡证据)
