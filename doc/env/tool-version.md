# 工作台工具与运行库版本

2026 年 12 月 23 日核对。当前工作副本的 QEMU 和 Jupiter 板端基准均选用自编的 **glibc 2.43.9000**。Jupiter 的系统工具和 SSH 服务仍使用 **2.39**。配置只影响新启动的测量程序，历史报告沿用各自的采集环境。

## 如何确认下一批使用的版本

在工作台根目录检查本机配置。当前 Jupiter 配置应显示 `glibc 2.43.9000` 和板端目录 `/opt/glibc-2.43.9000`。

```bash
make check-board
```

若要对照系统库，单次传入空值。预检时应显示 `glibc 2.39` 和 `system`。预检不会更改下一条命令的配置，采集时也要传 `BOARD_GLIBC_ROOT=`。

```bash
make check-board BOARD_GLIBC_ROOT=
```

| 场景 | 如何选库 | 在哪里核对 |
| --- | --- | --- |
| QEMU 功能检查 | `SYSROOT` 留空时使用交叉编译器的目标系统根目录 | 查看命令预览中 `-L` 后的目录 |
| 本机工作台在 Jupiter 上采集 | `config/local.mk` 设置 `BOARD_GLIBC_ROOT = /opt/glibc-2.43.9000` | 先查 `make check-board`，再查本批 `context.json` |
| 新工作副本或显式传空值 | 公共默认配置留空，使用板卡系统库 | 预检显示 `system` |
| 板端手动启动 | 直接运行使用系统默认加载器。按程序切换时用独立目录的 `run` | 见下文的版本查询和 `--list` 示例 |

独立库已安装在持久目录，重启后无需从内存盘恢复。普通采集、点字段实验、球计数和 DOTMOD 的寄存器分组实验均按[板端运行库配置](../config/topic-build.md#板端运行库)选择。指定目录失效时应先修复安装或明确选择系统库。

复查报告时看[本批运行库字段](../output/perf.md#板端运行库记录)。`board.runtime.glibc_version` 表示所选环境的版本，`board.runtime_files` 按可执行程序列出加载器、libc、libm、libstdc++ 和 libgcc_s 中实际解析到的文件路径和 SHA-256。历史批次缺少记录时标为未核实。不同运行库的时间分开汇总，标准数学函数和向量拟合结果也要分别核对。

## 运行环境

| 运行位置 | 版本 | 用途 |
| --- | --- | --- |
| 开发主机 | Ubuntu 24.04.5 LTS，x86_64，Linux 6.8.0-147-generic，glibc 2.39-0ubuntu8.9 | 交叉编译、复算、绘图 |
| QEMU 用户态模拟器 | qemu-riscv64 11.0.2，CPU 参数 `rv64,v=true,vlen=256,elen=64` | 功能和分流检查 |
| 交叉工具链的目标运行库 | glibc 2.43.9000 开发快照，libstdc++.so.6.0.35，libgcc_s.so.1 | QEMU 默认目标环境与本机板端基准 |
| Milk-V Jupiter M1 | SpacemiT X60，riscv64，Bianbu 2.1.1，Linux 6.6.63-2.1.0.2 | 实板功能复验与性能测量 |
| Jupiter 系统运行库 | glibc 2.39-0ubuntu8.7，libstdc++.so.6.0.33，libgcc-s1 14.2.0-4ubuntu2~24.04.1 | 原环境对照、系统服务和普通登录 |
| 其他独立对照 | Debian 2.41-12+deb13u6、自编 GNU glibc 2.44 | 分别保留，各自复算 |

QEMU 的 `-L` 只影响相应的仿真命令[^run]。板端普通启动仍由程序中记录的动态加载器解析依赖。

本轮 2.43.9000 的 glibc 按 `-O2 -march=rv64gcv -mabi=lp64d` 构建。历史自编 2.44 采用 `rv64gc`。跨这两套构建观察到的性能变化需要同时考虑编译选项。数学库中的 `atan2f@GLIBC_2.27` 表示符号接口版本，不能据此判断已安装的 glibc 版本。

## 构建与检查工具

| 工具 | 本次版本 | 用途 |
| --- | --- | --- |
| RISC-V GCC、G++ | 16.1.1 20260706，目标 `riscv64-unknown-linux-gnu` | 交叉编译 |
| 交叉 GNU Binutils | 2.46.1.20260706 | as、ar、ld、objdump、readelf |
| 交叉 GDB | 16.3.90.20250906-git | 调试 |
| 主机 GCC、G++ | 13.3.0 | 主机工具、高精度复算程序 |
| GNU Make、CMake、Ninja | 4.3、4.4.0-rc3、1.11.1 | 主题与依赖构建 |
| Git、GNU patch、pkg-config | 2.43.0、2.7.6、1.8.1 | 版本核查、补丁重放、定位依赖 |
| Bash、GNU Awk、GNU tar | 5.2.21、5.2.1、1.35 | 构建脚本、归档 |
| 主机 OpenSSH、flock、strace | 9.6p1、2.39.3、6.8 | 传输、板卡互斥、检查文件加载 |
| 板端 GCC、Python、taskset | 13.3.0、3.12.3、2.39.3 | 本机工具、远程执行、绑定核心 |
| 主机 MPFR、GMP | 4.2.1、6.3.0 | MF01 的独立高精度参考 |

主题默认使用 C++17、`-O3`、`-march=rv64gcv_zvl256b -mabi=lp64d -mrvv-vector-bits=zvl`。两种性能构建都允许编译器自动向量化，只有显式 RVV 侧定义 `__RVV10__`。各主题追加的选项以实际编译命令为准[^flags]。本次 Jupiter 选 CPU 4，调频策略为 performance，上限 1.6 GHz。每批另查实际向量位宽、温度、频率和线程数。

## PCL 与目标依赖

PCL 源码和支撑安装的 CMake 版本均为 1.15.1.99，安装头中的显示版本为 1.15.1-dev。版本号相同仍需核对实际使用的源码头、安装头及共享库，见[编译与加载来源](pcl/compilation.md)。下表按[八项依赖的构建顺序](dependency/README.md)列出交叉安装版本。

| 依赖 | 版本 | 依赖 | 版本 |
| --- | --- | --- | --- |
| LZ4 | 1.10.0 | HDF5 | 2.1.0 |
| zlib | 1.3.2 | libpng | 1.6.54 |
| Eigen | 5.0.1，安装头标记为 dev | FLANN | 1.9.2 |
| Boost | 1.88.0 | GoogleTest | 1.18.0 |

## 主机 Python 环境

工作台虚拟环境使用 Python 3.12.3、pip 24.0。终端库 vecorge-console 0.3.0 和绘图库 vecorge-plot 0.2.0 的安装提交与[依赖清单](../../requirements.txt)一致。图表相关库包括 Matplotlib 3.11.2、NumPy 2.5.5、Pillow 13.0.0 和 fonttools 4.68.0。这里记录核对时的安装结果，其他环境按[工作台安装步骤](../topic/console/tutorial.md#工作台安装)准备。

## 换环境后复查

从工作台根目录预览实际使用的编译器和 QEMU 命令。检查 `-L` 后的目录以及额外的共享库搜索路径。

```bash
make -s verify TOPIC=common/rvv-math/atan2 DRY_RUN=1
```

下例适用于本次多架构工具链的 LP64D 布局。将预览使用的交叉工具和 QEMU 所在目录加入 PATH。显式指定过 `SYSROOT` 时，在同一终端将下例中的 `root` 设为预览显示的目录。

```bash
cxx=riscv64-unknown-linux-gnu-g++
"$cxx" --version
qemu-riscv64 --version
root=$("$cxx" -print-sysroot)
qemu-riscv64 -L "$root" "$root/lib64/lp64d/libc.so.6"
```

在同一终端核对加载器、C 和数学库、C++ 运行库及 GCC 支撑库。对实际程序还要核对加载清单。只有版本号相同，无法确认两个环境用了相同文件。

```bash
sha256sum "$root/lib/ld-linux-riscv64-lp64d.so.1" \
  "$root"/lib64/lp64d/{libc.so.6,libm.so.6,libstdc++.so.6,libgcc_s.so.1}
```

在 Jupiter 终端查看系统默认值。系统默认的 glibc 2.39 与按程序选用的 2.43.9000 可同时保留。

```sh
uname -mr
getconf GNU_LIBC_VERSION
dpkg-query -W libc6 libstdc++6 libgcc-s1
```

对已在独立目录安装配套启动脚本的板卡，以下示例检查指定程序使用的 glibc 版本和库路径。按实际安装位置设置 `runtime`。此脚本适用于动态链接的 RISC-V Linux 程序。运行自己的程序时，用其路径和参数替换 `/usr/bin/getconf GNU_LIBC_VERSION`。直接启动程序即可恢复原来的加载方式。工作台根据 [BOARD_GLIBC_ROOT](../config/topic-build.md#板端运行库) 选择板端启动器。用 `make check-board` 核对本次生效的版本。

```sh
runtime=/opt/glibc-2.43.9000
"$runtime/run" /usr/bin/getconf GNU_LIBC_VERSION
"$runtime/run" --list /usr/bin/getconf
```

回到主机，用运行主题时选择的 Python 解释器检查已装包。以下命令适用于工作台本地虚拟环境。

```bash
.venv/bin/python -m pip list --disable-pip-version-check
.venv/bin/python -m pip check
```

更换工具链时分别记录总仓库和实际 glibc 子目录的源码版本。本次工具链记录的 glibc 子模块为 `f762ccf8`，实际源码目录为 `0f61d77a`。已核对 rv64gcv-lp64d 构建产物、QEMU 运行目录和板端独立目录中的加载器、libc 和 libm，三个文件的哈希分别一致。复建时应核对 glibc 源码目录、编译参数及最终二进制文件。更新本页时保留旧批的独立记录，按[测量结果格式](../output/perf.md)回查对应样本。

## 参考资料

[^run]: [主题程序的 QEMU 启动规则](../../mk/topic.mk)
[^flags]: [默认编译参数和目标架构](../../config/default.mk)
