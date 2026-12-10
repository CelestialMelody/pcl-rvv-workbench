# RISC-V 工具链与模拟器搭建记录

## 工具链与工作台配置

1. 已有 RISC-V Linux 交叉编译器和 QEMU（仿真器）时，[填写主题配置并预览](../../../README.md#配置与预览)，确认交叉前缀、仿真器和目标系统根目录[^tools]。
2. 追查旧环境时，依次核对[系统依赖](#系统依赖)、[GNU 工具链](#gnu-工具链)和 [QEMU 构建](#qemu-构建)。需要 Spike（指令集模拟器）及其代理内核时，使用 [Spike 与 pk](#spike-与-pk)。
3. 用[最小 RVV 程序](#最小-rvv-程序)检查编译器接受向量内建函数，并确认模拟器能执行所得二进制。再按当前的[单项验证命令](../../../topic/common/rvv-point-kernel/doc/run-command.md#运行单项测试)检查点字段。

## 研究期搭建流程

- 以下是在 Ubuntu 或 Arch Linux 上搭建本机环境的示例。工具版本和系统包名对应记录中的构建条件。
- 将命令中的 `<toolchain-prefix>`、`<qemu-prefix>`、`<spike-prefix>` 换为本机安装目录再执行。QEMU 的用户模式运行依赖动态链接的程序时，需能读到对应目标系统库[^tools]。

### 系统依赖

- 软件包沿用当时的 riscv-gnu-toolchain 构建准备，列表可能包含额外的开发工具[^gnu-toolchain]。

Ubuntu / Debian 系

```bash
sudo apt update
sudo apt install -y \
    git curl wget python3 python3-pip python3-tomli build-essential ninja-build pkg-config \
    autoconf automake autotools-dev libmpc-dev libmpfr-dev libgmp-dev gawk bison flex \
    texinfo gperf libtool patchutils bc zlib1g-dev libexpat-dev libslirp-dev libncurses-dev \
    libglib2.0-dev libpixman-1-dev device-tree-compiler libboost-regex-dev libboost-system-dev \
    cmake vim tmux usbutils udev zsh gdb-multiarch openocd
```

Arch Linux 系

```bash
sudo pacman -Syu
sudo pacman -S --noconfirm \
    git curl wget python python-pip base-devel ninja pkgconf \
    autoconf automake mpc mpfr gmp gawk bison flex \
    texinfo gperf libtool patchutils bc zlib expat \
    glib2 pixman dtc cmake boost libslirp ncurses \
    python-tomli vim tmux usbutils zsh gdb openocd
```

### GNU 工具链

构建支持 RVV 的交叉编译工具链。安装路径建议使用一个统一前缀，下文以 `<toolchain-prefix>` 表示（例如放在 `/usr/local` 下的独立目录）

> **注意**：编译 GCC 非常耗时（取决于 CPU 核心数，可能需要 30分钟 ~ 2小时），请预留足够的磁盘空间（约 15GB）。

```bash
# 1. 设置目标路径
export RISCV_INSTALL_PATH="<toolchain-prefix>"
sudo mkdir -p $RISCV_INSTALL_PATH
# sudo chown -R $USER:$USER $RISCV_INSTALL_PATH

# 2. 克隆源码
git clone https://github.com/riscv-collab/riscv-gnu-toolchain
cd riscv-gnu-toolchain

# 3. 检出子模块 (Submodules)
# 这一步会下载 gcc, binutils, glibc 等大量源码，请确保网络通畅
# 或者可查看 .gitmodules 文件的内容，明确有哪些子模块，再尝试通过镜像加速，手动下载子模块
git submodule update --init --recursive

# 4. 配置构建选项
# --prefix: 安装路径
# --enable-multilib: 启用多库支持（允许编译 32位/64位 软浮点/硬浮点等不同变体）
./configure --prefix=$RISCV_INSTALL_PATH --enable-multilib

# 5. 编译 (构建 Linux 版本工具链，包含 glibc)
# -j$(nproc) 表示使用所有 CPU 核心并行编译
make -j$(nproc)
make linux -j$(nproc)
```

### QEMU 构建

- 原记录在 Arch Linux 上可用 `qemu-user` 运行交叉编译的程序。需要同时构建系统与用户模式时，可选择下面的源码流程。

```bash
export QEMU_INSTALL_PATH="<qemu-prefix>"

# 1. 下载源码 (参考 Dockerfile 使用的版本)
wget https://download.qemu.org/qemu-11.0.2.tar.xz
tar xvJf qemu-11.0.2.tar.xz
cd qemu-11.0.2

# 2. 配置
# target-list: 仅构建 riscv64 的系统模式和用户模式，节省时间
./configure --target-list=riscv64-softmmu,riscv64-linux-user --prefix=${QEMU_INSTALL_PATH}

# 3. 编译安装
make -j$(nproc)
make install
```

---

### Spike 与 pk

Spike 是 RISC-V 的指令集模拟器 (ISA Simulator)

```bash
# 1. 克隆源码
git clone https://github.com/riscv-software-src/riscv-isa-sim.git
cd riscv-isa-sim
mkdir build && cd build

# 2. 配置与编译
# 这里的 --prefix 可以指向我们统一的 RISCV 目录，也可以安装到 /usr/local
export SPIKE_INSTALL_PATH="<spike-prefix>"
../configure --prefix=$SPIKE_INSTALL_PATH
make -j$(nproc)
make install

# 3. 编译 pk (Proxy Kernel) - Spike 运行程序需要 pk 支持
cd ../..
git clone https://github.com/riscv-software-src/riscv-pk.git
cd riscv-pk
mkdir build && cd build
../configure --prefix=$RISCV_INSTALL_PATH --host=riscv64-unknown-linux-gnu
make -j$(nproc)
make install
```

### 环境变量

编译完成后，需要将二进制文件路径添加到环境变量中。

在您的 `~/.bashrc` 或 `~/.zshrc` 文件末尾添加：

```bash
export RISCV_INSTALL_PATH="<toolchain-prefix>"
export PATH=$RISCV_INSTALL_PATH/bin:$PATH

export QEMU_INSTALL_PATH="<qemu-prefix>"
export PATH=$QEMU_INSTALL_PATH/bin:$PATH

export SPIKE_INSTALL_PATH="<spike-prefix>"
export PATH=$SPIKE_INSTALL_PATH/bin:$PATH
```

- 用 Bash 时执行 `source ~/.bashrc`，用 Zsh 时执行 `source ~/.zshrc`，使对应的配置生效。

### 版本检查

执行以下命令检查版本，确保安装成功：

```bash
# 检查 GCC 版本 (应显示 13.x, 14.x 或 15.x)
riscv64-unknown-linux-gnu-gcc --version

# 检查 QEMU 版本
qemu-riscv64 --version
```

---

## 运行验证

### 编译器版本

```bash
# 检查 GCC 版本及支持的架构
riscv64-unknown-linux-gnu-g++ --version
# 或 (本地安装方案)
riscv64-linux-gnu-g++ --version
```

*输出示例：应当看到 gcc version x.x.x*

### 最小 RVV 程序

创建一个简单的测试文件 `test_rvv.c`：

```c
#include <riscv_vector.h>
#include <stdio.h>

int main() {
    size_t vl = __riscv_vsetvl_e32m2(10);
    printf("RVV Vector Length set to: %zu\n", vl);
    return 0;
}
```

**编译与运行：**

```bash
# 编译 (开启 RVV 扩展)
riscv64-unknown-linux-gnu-gcc -march=rv64gcv -o test_rvv test_rvv.c

# 使用 QEMU 运行
qemu-riscv64 -cpu rv64,v=true ./test_rvv
```

- 输出 `RVV Vector Length set to: ...` 表明该测试程序已编译并执行。显示的长度随模拟器配置变化。

## 参考资料

[^tools]: [当前交叉编译器、QEMU 与 SYSROOT 的取值](../../config/topic-build.md)
[^gnu-toolchain]: [RISC-V GNU Toolchain 上游项目](https://github.com/riscv-collab/riscv-gnu-toolchain)
