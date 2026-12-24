# 复跑单精度自然对数

从工作台根目录运行。本主题的独立实验 **v1** 以 Split-10 为主实现，保留 Legacy-7 作历史对照。版本名只标识实验起点。运行数组实验时留空 `TOPIC_VERSION`，五种方法随同一个任务比较。[寄存器接入](../patch/README.md)另用专门入口，补丁仅在构建副本应用。查看[算法](../../../../../doc/topic/common/rvv-math/log/tutorial.md)、[结论](../../../../../doc/topic/common/rvv-math/log/report.md)与[单项测试](test-command.md)。

## 准备与验证

按[工作台配置](../../../../../doc/config/topic-build.md)准备支持 RVV 的交叉 GCC、objdump、sysroot、QEMU、目标 GoogleTest 和工作台 Python 环境。以能运行本批指令检查的 GCC 16.1.1、VLEN 256 为例。GoogleTest 要支持拒绝空筛选。使用惯例配置的 PCL 和依赖路径，计时 ELF 只使用标准运行库。

```bash
export TOPIC=common/rvv-math/log BENCH=log
make help
make list-tests list-benches
make check-config
make verify DRY_RUN=1
make -j1 verify
make -j1 perf-build perf-check perf-asm
```

应列出四个测试源和一个任务。两模式各通过四项。perf-check 分别在 15、16、17、4099 项核对输出。QEMU 不计时。运行编号见每步输出。检查 `build/topic/$TOPIC/perf/log/{compiler-auto-vec,rvv}/obj/log.o.d` 与同目录的 `log.o.command`，应读到本题 experiment 中的实现与冻结表。核对 `log/topic/$TOPIC/<run_id>/perf/log/` 的两份 asm，普通核应调用 logf，历史核有九条向量融合乘加，三个中心约化核各十一条。指令调度不同的工具链需重查最终 ELF。

## 定位普通实现

先看上一步输出的 `log-compiler-auto-vec.asm`。在 `log_auto` 中查找 `flw`、`logf@plt` 和 `fsw`。这一段只能确认每项调用了哪个函数。要跟到[教程](../../../../../doc/topic/common/rvv-math/log/tutorial.md)中按段取常量的部分，还要打开本批实际使用的 libm。

以下示例在 Bash 中执行。让 `CROSS_PREFIX` 与 Make 使用的交叉工具链前缀相同。先将输出的文件摘要与板卡批次 `context.json` 内 `board.runtime_files` 的 libm 记录比对。只有摘要一致时，才能用这份本地文件解释板端指令。

```bash
libm=$("${CROSS_PREFIX}g++" -print-file-name=libm.so.6)
sha256sum "$libm"
dump="${CROSS_PREFIX}objdump"
read -r addr size < <("$dump" -T "$libm" | awk '$NF=="logf" {print $1,$5; exit}')
"$dump" -d --start-address="0x$addr" --stop-address="$((16#$addr + 16#$size))" "$libm"
```

本次库的 `logf` 与 `__logf_finite` 符号共用地址，故按地址范围反汇编。先找到常量表 `__logf_data` 的基址。再看输入位模式减去区间起点得到的差值 d。将 d 右移 15 位后与 240 做按位与，得到相对基址的字节偏移。每行两个 double，共 16 字节，因此这相当于取差值的第 19 至 22 位为行号。查看 `fcvt.d.s`、`fmadd.d` 与 `fcvt.s.d` 确认中间精度。换库后符号或实现可能变化，按实际输出重新核对。

对照 `log-rvv.asm` 的 `log_split`。从 `vsetvli` 和 `vle32.v` 跟到 `vfirst.m` 的分支。正常路径会出现同一个平方量参与的两条交错的 `vfmacc.vv` 链，合并后用两条 `vfmacc.vf` 加回指数项，再用 `vse32.v` 写出。阅读时按寄存器之间的依赖追踪，寄存器编号会随工具链改变。

## 重建拟合

```bash
make fit FIT_PYTHON=python3
```

只在本步需要 mpmath，实测 Python 3.12.3 与 mpmath 1.3.0。可传安装了该包的解释器路径。程序在 80 位十进制精度下插值，核对 [center](../experiment/log_coefficients.hpp) 九项的降幂位模式，再查 8193 个网格点。打开 `log/topic/$TOPIC/<run_id>/fit.json` 比较 generated 和 frozen。差异返回非零，日志见 fit.log。旧表保留历史常量，不由此命令生成。

## 验证寄存器接入

先执行本文开头的环境设置。以下两条命令分别重算九次方案的系数、在隔离副本中应用补丁并运行 PCL 测试源。请分开运行。日常编译使用冻结常量，不依赖拟合工具。

```bash
make fit-register FIT_PYTHON=python3
make -j1 verify-patch TOPIC_VERSION=v1
```

`fit-register` 使用 NumPy 和 SciPy 的 HiGHS 线性规划求解器，实测版本为 Python 3.12.3、NumPy 2.5.5、SciPy 1.17.1。查看 `log/topic/$TOPIC/<run_id>/fit-register.json` 的八个 generated 和 frozen 位模式。这里读取补丁中的常量。普通 `fit` 仍检查独立十次方案。

`verify-patch` 使用所选 PCL 源码的 common 头、测试头和 PCL 1.15 安装中的配置头，以及 Eigen、Boost、GoogleTest。先用 `DRY_RUN=1` 查看命令。已有数学头和测试源时，在 `build/topic/$TOPIC/v1/pcl-overlay/` 只改这两个文件。若从不含共享文件的官方源码开始，按[固定上游重放](../patch/README.md#固定上游重放)准备输入。检查 `v1/rvv/obj/test_rvv_math.o.d` 中的数学头和测试源都来自本次副本。

日常复验直接使用配置指定的 PCL 源码树。需要切换源码时另传 `PCL_SOURCE`。它不会应用补丁。未接入的源码应因找不到 Log 测试而失败。

```bash
make -j1 verify-pcl TOPIC_VERSION=pcl
```

两个入口各执行[三项寄存器检查和原有数学回归](test-command.md#寄存器补丁的原生用例)。下方的板卡命令只测独立数组实验，不能据此声称测到了寄存器接入后的 PCL 调用者。

## 真机

先设置 BOARD_TARGET 和 BOARD_CPU，确认目标独立运行库及启动器可用，SSH 可非交互登录。下面的锁路径供同一工作台的任务共享。跨副本时都把 lock 设为同一个绝对路径。预检和采集各自持锁，外面不要再加同一把锁。

```bash
mkdir -p build
lock="$PWD/build/jupiter-board-sampling.lock"
make check-board BOARD_GLIBC_ROOT=/opt/glibc-2.43.9000 BOARD_GUARD="flock $lock"
make -j1 board-benchmark BOARD_GLIBC_ROOT=/opt/glibc-2.43.9000 BOARD_GUARD="flock $lock"
id=$(make -s print-run-id)
make print-run-dir RUN_ID="$id"
```

仅在板型、CPU 和运行库版本符合时采集。复测重新运行预检和采集，保留两个编号。默认十档，每档十轮，每条预热八次、计时 512 次。另设 BOARD_SIZES、BOARD_ROUNDS、BOARD_ITERATIONS 或 BOARD_WARMUP 会改变计划。每条 JSON 的 points 是数组长度，input_checksum 和 checksum 分别按输入、输出浮点位模式递推，max_abs 是与双精度对照的最大绝对差。主机检查轮序和指纹。核对 board.log 的 probe 与 ready、context.json 的 status、board.runtime 和 board.runtime_files，两份程序的加载器、libc 和 libm 均应指向预期目录且文件摘要一致。

## 离线复核

用上一步的 id 或所需的已完成编号。另存日志时对各命令使用同一 LOG_ROOT，保持 `$LOG_ROOT/$TOPIC/$id/board/` 下的 context.json、sample.jsonl、summary.json 和 report.txt。

```bash
make report RUN_ID="$id"
make report-detail RUN_ID="$id"
make plot RUN_ID="$id" PUBLISH_REPORT=0
```

[报告配置](../perf/config/report.toml)在采集和重印时读取。[绘图配置](../perf/config/plot.toml)在绘图时读取。plot/paper 与 plot/detail 各有 PNG、SVG 和 PDF。离线命令会重算统计与检查输出，缺轮或汇总不符须先查原始证据。仅复算样本时，将 sample.jsonl 单独复制到空目录，再用 `make perf-summary SAMPLE_FILE=副本路径`，对比同目录新生成的 summary.json 与原汇总。该入口不验证板卡来源。确认要更新本主题的正文图和简报时再用 `make plot RUN_ID="$id" PUBLISH_REPORT=1`。

## 读取更名前的批次

当前主题和默认 BENCH 均用 `log` 作末级名称，寄存器实现为 `pcl::log_RVV_f32m2`。f32m2 表示单精度。标准库的单精度符号仍为 `logf`。原批次沿用采集时的目录、任务标识和样本。新采集只接受新名称。

从工作台根运行，先将 `root` 设为包含 `common/rvv-math/logf/` 的日志根，将 `id` 设为原运行编号。以下命令用新主题的入口加载旧协议，按原始身份核验样本，不修改原始统计。重绘会更新该批次下的 plot 目录，需保留旧图时请先复制四份输入到空日志根。

```bash
make TOPIC=common/rvv-math/log BENCH=logf LOG_ROOT="${root:?请指定日志根}" RUN_ID="${id:?请指定原编号}" print-run-dir report report-detail plot PUBLISH_REPORT=0
```

旧 BENCH 仅用于离线复核，不向正式图目录发布。新旧编号不可跨批配对。原始样本与当前实现之间如有差别，应回查原批的源文件摘要和编译记录。
