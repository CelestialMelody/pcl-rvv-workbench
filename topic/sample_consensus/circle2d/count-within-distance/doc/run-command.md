# Circle2D countWithinDistance 的运行与复算

从工作台根目录使用 Bash。准备支持 `pcl/rvv_point_traits.h` 的 PCL 源码、匹配安装、交叉工具和 QEMU。离线报告需要 Python 3.11 以上、工作台公共配置模块和 vecorge-console，画图还要支持双子图的 vecorge-plot。见[配置说明](../../../../../doc/config/topic-build.md)、[实现](../../../../../doc/topic/sample_consensus/circle2d/count-within-distance/tutorial.md)、[结果](../../../../../doc/topic/sample_consensus/circle2d/count-within-distance/report.md)。

## 选择输入

```bash
t=sample_consensus/circle2d/count-within-distance
b=shuffle-10
```

`BENCH` 前半是点号顺序。ascending 表示递增，local 每四项交换前两项，shuffle 用固定种子全排列。后半为目标命中百分数，取 10、50 或 90。命中数向下取整。同一比例和规模切换顺序不改变云。

## 编译和测试

日常默认 `TOPIC_VERSION=pcl`，直接从生产源码实例化通用侧和方案 B。此入口计数在 y 紧邻 x 时分段加载，否则逐字段读取。核对 PCL_SOURCE 和 PCL_INSTALL 指向匹配的源码及安装。先读[版本说明](../patch/README.md)。下列命令使用同一终端。历史多方法比较只接受已采集的原始批次，见下文。

```bash
opts=("TOPIC=$t" "BENCH=$b" TOPIC_VERSION=pcl RUN_ID=check-circle)
```

```bash
make check-config "${opts[@]}"
```

```bash
make verify "${opts[@]}"
```

两种模式各通过五例。单项筛选和大偏移见[用例说明](test-command.md)。

```bash
make perf-check "${opts[@]}"
```

每个程序输出 153 行校验值，字段依次为入口、方法标识、输入、索引数、云摘要及点号摘要。相同输入的两种方法应完全一致。

```bash
make perf-asm "${opts[@]}"
```

检查 `log/topic/$t/check-circle/pcl/perf/$b/bench-*.asm`。请在本入口或其内联调用处检查 vluxseg2ei32.v 和 vcpop.m。同一程序可能包含其他入口的指令。`build/topic/$t/pcl/perf/$b` 的 .command 和 .d 记录宏与实际头文件。换版本后同步替换目录中的 pcl。

## 历史三程序规模对照

这里沿用历史样本标识。v0 是通用程序，v1 逐字段，v2 相邻分段。旧各入口分别构建，两份双程序实测不能拼接成这个三方批次。新计时用文末的双程序命令。填入已有编号及相应日志根，重新报告或画图时建议使用日志副本。

```bash
read -r -p "Existing series ID: " id
study=("TOPIC=$t" SERIES=scale "RUN_ID=$id")
```

12 档为 64、256、1024、1536、2048、3072、4096、8192、16384、24576、32768、65536。每档每种输入三方法六种排列各一轮，预热 3 次，计时 max(4, ⌊65536 / 点数⌋) 次。三种点号顺序和三种目标比例共 1944 条。每种组合在 `log/topic/$t/series/scale/$id/board` 的 sample.jsonl 中以 benchmark 和方法标识区分。context.json 记录程序摘要、编译器、运行库、内核、核心及向量位宽，.command 和 .d 记录实际输入。

### 已采规模批离线复算

已有记录只需设置同样的 study。若使用独立日志目录，各步指定同一 `LOG_ROOT`，不依赖板卡。`series-check` 按完整计划检查顺位、时间条件、命中、同云与排列摘要，重新汇总并对照 summary.json。`series-report` 重写批次内 report.txt，含每项纳秒、每调用微秒、通用除以候选和另列的逐字段除以分段比值。

```bash
make series-check "${study[@]}"
```

```bash
make series-report "${study[@]}"
```

```bash
make series-plot "${study[@]}" PUBLISH_REPORT=0
```

检查 `plot/paper` 与 `plot/detail` 的 ns_per_point 和 speedup。左右栏分别用同批 ascending 和 shuffle，同一比例只改变排列。local 在表中单列。报告配置的 scale、direct 控制列名，绘图配置的 comparison 控制面板、每项时间轴和详版条件，方法标签和样式与单独重印共用。`time_unit` 只改变双程序和历史图的每调用单位，规模图固定为 ns/项。

仅在获准替换正式附件、完成同批复核后执行下式。覆盖 `perf/report/scale/summary.txt` 和正文 `img/scale/`，不改历史附件。

```bash
make series-plot "${study[@]}" PUBLISH_REPORT=1
```

## 从上游重放或直接验源码

日常使用已有成员特征头的 PCL 源码，`TOPIC_VERSION=pcl` 直接实例化该源码。未接入的源码用此选项不能证明运行了候选。若从干净上游开始，请准备与目标架构匹配的安装并在工作台外选择新目录。

```bash
read -r -p "New PCL directory: " tree
```

```bash
git clone https://github.com/PointCloudLibrary/pcl.git "$tree"
```

```bash
git -C "$tree" checkout --detach c4cd7d4b8223559a8a33199184ed091ff8d4e3ed
```

```bash
git -C "$tree" apply --check --whitespace=error-all "$PWD/topic/$t/patch/baseline/rvv_point_traits.h.patch"
```

```bash
git -C "$tree" apply --whitespace=error-all "$PWD/topic/$t/patch/baseline/rvv_point_traits.h.patch"
```

```bash
make verify TOPIC="$t" PCL_SOURCE="$tree" TOPIC_VERSION=v2
```

从上游普通头开始，不要预先往源码树叠加实现。原生测试使用匹配的 sample_consensus 动态库。

## 重印历史定点与独立复测

以下仅适用于早期归档，与新规模批分开存储。使用已有 Jupiter 三方法原始文件 `sample.jsonl` 和同目录 `context.json`。下文的 MAIN_FILE 是主批样本的实际路径。原文件需包含完整 1,512 条，按每种输入六种执行顺位排列。每行保留 entry、version、method、benchmark、order、rate、points、inliers、iterations、warmup、round、total_ns、cloud_digest 和 index_digest。方法映射与校验见[归一化说明](../../../../../doc/mirror/topic/sample_consensus/circle2d/count-within-distance/perf/util/archive.py.md)。

```bash
read -r -p "Main sample.jsonl path: " MAIN_FILE
```

```bash
trial=("TOPIC=$t" ARCHIVE=main "BENCH=$b" RUN_ID=paired-circle)
```

```bash
make normalize "${trial[@]}" SAMPLE_FILE="$MAIN_FILE"
```

每个输入生成 72 条归一化记录。已存在的编号会报错，复跑时直接重印或更换编号。归档含通用、逐字段、相邻分段，省略 `TOPIC_VERSION`。若指定 `LOG_ROOT`，后续命令也要带同一值。

计数复测只支持 shuffle，另取 648 条的复测原件，每种输入 216 条，六档各十二轮。以下步骤把 trial 切换为复测，主批与复测分目录。

```bash
read -r -p "Repeat sample.jsonl path: " REPEAT_FILE
```

```bash
trial=("TOPIC=$t" ARCHIVE=repeat BENCH=shuffle-10 RUN_ID=repeat-circle)
```

```bash
make normalize "${trial[@]}" SAMPLE_FILE="$REPEAT_FILE"
```

## 重印、重绘和发布

```bash
make print-run-dir "${trial[@]}"
```

主批目录为 `log/topic/$t/archive-main/$b/paired-circle/board`。复测根下使用 archive-repeat 和复测编号。 其中 sample.jsonl 是规范化副本，summary.json 为同轮汇总，report.txt 保留导入或采集时的明细。

```bash
make report "${trial[@]}"
```

```bash
make report-detail "${trial[@]}"
```

```bash
make plot "${trial[@]}" PUBLISH_REPORT=0
```

离线命令核对计划、归属及已存汇总，不再连接板卡。检查 `plot/paper`、`plot/detail` 的 latency 与 speedup，均有 SVG、PNG 和 PDF。错误编号、未完成批次、缺样、错误顺位或摘要变化会失败。

[报告文案](../perf/config/report.toml) 由 `perf/util/presentation.py` 的 `load_report_text` 在采集、导入和每次重印时读取。修改 notes 后用相同编号重印。`plot` 重新读取[图表配置](../perf/config/plot.toml)，改 `series.fields.label` 可检查图例。`axes.time_unit` 从 us 改为 ms 时纵轴数值和误差棒端点缩小到千分之一，报告表仍用 µs。缺文件或无效字段应失败，恢复后重跑。

以下步骤会替换对应的正式图与简报。仅在获得授权、核对批次和两版图后执行。

```bash
make plot "${trial[@]}" PUBLISH_REPORT=1
```

主批正文图位于 `doc/topic/$t/img/main-$b/`，简报位于 `topic/$t/perf/report/main-$b/summary.txt`。复测使用 repeat- 前缀。 双程序采集只有源码直验版本可直接导出同名 BENCH 目录，其他版本只重绘本机图，避免覆盖。

## 核对安装库

常规 verify 和 perf-check 直接编译头。核对安装库时，另用相同架构的 Release 安装构建消费程序，使用安装 include 和 lib，只包含公开声明头，不定义 PCL_NO_PRECOMPILE。检查对象中目标成员为未定义引用，链接 pcl_sample_consensus 和 pcl_common。运行时用加载器 --list 核对实际库，再用 LD_DEBUG=bindings 确认入口绑定，检查每个库中的目标函数反汇编。只切换程序宏不能切换已编译动态库中的实现。

## 新采双程序批次

普通和显式程序都由驱动实例化，使用相同 PCL 源码与不同项目宏。此处不测已预实例化的动态库。与历史归档、安装库复验分开记录。

在本机配置中指定 BOARD_TARGET 与 BOARD_CPU。选取未占用的编号，多个副本同时用一块板时指定同一绝对锁路径，采集命令内部只加一次锁。这里示范使用开发工作台根目录的锁。

```bash
trial=("TOPIC=$t" "BENCH=$b" TOPIC_VERSION=pcl RUN_ID=paired-live)
```

```bash
make check-board "${trial[@]}"
```

```bash
make board-benchmark "${trial[@]}" BOARD_LOCK="$PWD/build/jupiter-board-sampling.lock"
```

默认八档、五轮、两种方法，共 80 条。`log/topic/$t/pcl/$b/paired-live/board` 下检查 context.json 和 board.log。沿用上面的重印命令。两个分开采集的双程序批次不能代替同一轮的三方实验。

检查拆分后的热点时，先定位公开入口，再跟入对应的 `countWithinDistanceStandard` 和 `countWithinDistanceRVV`。编译器可能内联成员，此时查实际循环所在位置。用 `CPPFLAGS=-DNDEBUG` 另验 Release 的乘加顺序。
