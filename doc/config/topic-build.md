# 主题构建配置

**配置读取顺序**

- 根 Makefile 依次读取 `config/default.mk`、可选的 `config/local.mk`，再解析路径和主题。默认文件用 `?=` 接收环境值，本机文件可用 `=` 或 `:=` 覆盖它们。命令行赋值优先，适合单次调整[^root-make]<sup>,</sup>[^defaults]<sup>,</sup>[^make-env]。
- 源、安装、输出和显式 `SYSROOT` 的相对路径以工作台根为基准。可执行文件名没有斜杠时通过 `PATH` 查找，有斜杠时按工作台根解析。Make 检查的路径须避开空白及 `# % : $ \\` 等字符[^make-env]<sup>,</sup>[^input-check]。
- 编译器原始选项中的相对路径按命令记录里的工作目录解释。构建时核对依赖安装使用的指令集、Eigen 后端、向量位宽和对齐条件[^record-command]<sup>,</sup>[^pcl-install]。

**源码、工具与编译**

- `TOPIC` 选取已有主题，默认 `common/rvv-point-kernel`。
- `PCL_SOURCE` 填写 PCL 源码根目录的路径，默认 `../pcl-repos/pcl`。要用特定 Git 提交复验，可以先将该提交检出到独立目录，再填入该目录的路径。
- `PCL_INSTALL` 指向包含生成配置的 PCL 安装，默认 `env/pcl/install/rvv`。
- `DEPENDENCY_ROOT` 指定依赖安装总目录，默认 `env/dependency/install`。
- `CROSS_PREFIX` 默认是 `riscv64-unknown-linux-gnu-`。编译器默认取此前缀加 `g++`，可用 `CXX` 指定实际工具。
- `PYTHON` 优先选择工作台的 `.venv/bin/python`，否则查找 `python3`。
- `QEMU` 指定仿真器，默认 `qemu-riscv64`。
- `QEMU_CPU` 默认是 `rv64,v=true,vlen=256,elen=64`。
- `SYSROOT` 指定目标系统根目录，留空时向交叉编译器查询。
- `OBJDUMP` 是 `perf-asm` 使用的反汇编器，默认交叉前缀加 `objdump`。
- `CXXFLAGS` 默认指定 C++17、`-O3`、位置无关代码和 `-fno-strict-aliasing`[^defaults]。
- `ARCH_FLAGS` 指定指令集、ABI（应用二进制接口）及向量位宽[^defaults]。
- `EIGEN_FLAGS` 选择 Eigen 的 RVV（RISC-V 向量扩展）后端与寄存器组倍率[^defaults]。
- 额外的编译和链接参数分别用 `CPPFLAGS`、`LDFLAGS` 指定[^topic-rules]。

**执行与产物**

- `BUILD_ROOT` 默认是 `build/topic`。对象按主题和模式保存。
- `LOG_ROOT` 默认是 `log/topic`。日志写入 `LOG_ROOT/<topic>/<run_id>/`。
- `DRY_RUN` 默认 `0` 代表执行，`1` 展示预览。
- `PUBLISH_REPORT` 默认 `1`，`make plot` 会按所选主题及版本的发布规则更新脱敏简报和论文版图。设为 `0` 时只在运行目录重绘[^defaults]。[发布板卡证据](../output/perf.md#发布板卡证据)
- `TEST_FILTER` 留空时运行所选主题的默认测试集，提供表达式时筛选用例。运行模式由主题的测试入口决定。
- `BENCH` 指定测量任务，省略时使用所选主题的默认任务。可用 `make list-benches` 查可选值。
- `SAMPLE_FILE` 指定 `perf-summary` 要读取的逐行 JSON 样本。
- `RUN_ID` 在一次 Make 执行中固定。实板采集省略它时生成新编号。报告、绘图及定位命令省略它时选择最近一次板卡尝试。

- 当前主题通过 Makefile 声明各模式的宏、头目录和所需库，测试驱动使用共享 GoogleTest 安装。终端配色、等待及详略由终端配置独立读取[^topic-rules]<sup>,</sup>[^console-config]。
- 先[检查和预览构建](../../README.md#配置与预览)，确认所选工具和文件位置，再执行实际目标。

## 板卡采样参数

- 主题的 `perf/config/sampling.mk` 提供默认采样参数。板卡连接和绑定核心从本机配置读取。单次采样可以在命令行覆盖这些设置。
- `BOARD_TARGET` 使用已核验的 SSH（远程登录）别名或 `user@host`。
- `BOARD_CPU` 指定绑定的 Linux 核号。留空时选可用集合中的首个 RVV 核。
- `BOARD_GLIBC_ROOT` 选用[板端运行库](#板端运行库)。留空使用板卡系统库。填写板端绝对目录，不要填主机的 `SYSROOT`。
- `BOARD_SIZES` 指定输入规模，使用空格分隔的互异整数。规模的单位和允许范围由主题定义。
- `BOARD_SIZE_LOG2_MIN` 和 `BOARD_SIZE_LOG2_MAX` 指定二次幂指数的上下界，含两端。支持指数范围的主题在 `BOARD_SIZES` 留空时读取这两个字段。
- `BOARD_ROUNDS` 为每档的配对轮数，取正整数。每轮采集各方法的样本。
- `BOARD_ITERATIONS` 为单条样本在计时区间内执行被测操作的次数，取正整数。
- `BOARD_WARMUP` 为单条样本在计时前执行被测操作的次数，可以设为 0[^board-plan]。
- 给采样命令设置 `DRY_RUN=1` 可预览采样计划、构建与部署命令。各主题的运行命令页提供完整的采样和预览步骤。[主题命令](../../README.md#主题命令)

## 板端运行库

工作台默认使用板卡系统库。已在板上独立安装运行库时，可在 `config/local.mk` 加入下列一行。Make 把值导出给主机采集器，由它随 SSH 请求或分组计划传给板端。此设置不改变编译参数、QEMU 的 `-L`、板端系统服务或已保存的批次[^defaults]<sup>,</sup>[^board-runtime]。

```makefile
BOARD_GLIBC_ROOT = /opt/glibc-2.43.9000
```

板端根目录应提供可执行的 `run` 以及 `lib/` 下的 `ld-linux-riscv64-lp64d.so.1`、`libc.so.6`、`libm.so.6`、`libstdc++.so.6` 和 `libgcc_s.so.1`。使用可信且匹配的运行库。启动器要支持 `run PROGRAM ARGS...` 和 `run --list PROGRAM`，两种调用都应先查自带库，再保留本批 `LD_LIBRARY_PATH` 中的支撑库。只有解压的库文件时，还需要配套启动器。系统模式使用板端的 `getconf` 和 `ldd`。

在工作台根目录核对所选版本和目录。检查失败时会停止，修正目录或明确选用系统库后再采集。

```bash
make check-board TOPIC=common/rvv-math/atan2
```

命令行传空值可单次恢复系统库。比较两种库时分别为采集命令指定相同的输入参数和不同的 `RUN_ID`。下例只做检查，实际采集时对 `board-benchmark` 也要传入空值。

```bash
make check-board TOPIC=common/rvv-math/atan2 BOARD_GLIBC_ROOT=
```

普通采集、点字段实验、球计数和 DOTMOD 分组实验均使用此设置。加载器检查在计时区间外进行，结果见[板端运行库记录](../output/perf.md#板端运行库记录)。离线报告和绘图读取指定运行编号的样本，不连接板卡。

## 参考资料

[^root-make]: [根 Makefile 的配置载入顺序](../../Makefile)
[^defaults]: [工作台公共默认值](../../config/default.mk)
[^make-env]: [工具、路径与运行编号的解析](../../mk/env.mk)
[^input-check]: [输入与输出路径检查](../../util/mk/check_inputs.py)
[^record-command]: [编译工作目录和命令记录](../../util/mk/record_command.py)
[^pcl-install]: [PCL 支撑安装的依赖和编译约定](../env/pcl/rvv.md#依赖与编译约定)
[^topic-rules]: [编译与链接配置的实际使用位置](../../mk/topic.mk)
[^console-config]: [终端显示配置](console.md)
[^board-runtime]: [板端启动器选择与动态库核对](../../util/lib/python/perf/board_worker.py)
[^board-plan]: [板卡流程的轮数、计时和预热参数检查](../../util/lib/python/perf/workflow.py)
