# LZ4 构建安装

- LZ4 的入口读取已有 1.10.0 源码，为 RISC-V Linux 构建共享库和静态库。FLANN 使用这套压缩支撑[^entry]。
- 此入口使用工具链和已有源码。共用的路径、工具和日志规则见依赖总览[^dependency-guide]。

## 构建入口与目录

- 配置输入是源码包自带的 `build/cmake/CMakeLists.txt`。脚本指定 `-B` 后，CMake 将缓存、对象和库写入 `build/dependency/lz4/`，在配置时将安装前缀写入包元数据。源码包的 `build/cmake/` 属于源码，清理只处理本页列出的两个输出目录[^entry]。
- 入口启用共享库和静态库，关闭命令行程序。构建固定为 Linux RISC-V 64 位，默认使用 `-O3 -fPIC`。工具链须提供 gcc、ar 和 ranlib[^entry]。

| 目录 | 用途 |
| --- | --- |
| `env/dependency/src/lz4-1.10.0/` | 构建入口读取的原始源码 |
| `build/dependency/lz4/` | 构建工具保存配置、对象和中间产物 |
| `env/dependency/install/lz4/` | 消费程序读取的已安装头、库或包配置 |

- 主要安装产物为 `include/lz4.h`、`lib/liblz4.so*`、`lib/liblz4.a` 和 `lib/pkgconfig/liblz4.pc`。

## 首次构建：使用脚本创建新目录

- 从工作台根在同一个 Bash 会话中运行下面的代码块。将 `cross_prefix` 设为能找到所选工具链的前缀。下面示例通过 `PATH` 查找，工具链装在其他位置时填写实际前缀。

```bash
cross_prefix="riscv64-unknown-linux-gnu-"
```

- 首次入口只接收新的构建和安装路径，空目录和悬空软链接也会被判为已有路径。输出互相分离，并位于原始源码树之外。`DESTDIR` 为空时按指定安装目录写入。默认目标使用 `rv64gcv_zvl256b` 指令集、`lp64d` 二进制调用约定和 4 路并行[^entry]<sup>,</sup>[^dependency-guide]。

**预览命令**

```bash
mkdir -p log/dependency/lz4
set -o pipefail
bash util/env/dependency/build_lz4.sh \
  --source-dir env/dependency/src/lz4-1.10.0 \
  --build-dir build/dependency/lz4 \
  --install-dir env/dependency/install/lz4 \
  --cross-prefix "$cross_prefix" \
  --jobs 4 --dry-run 2>&1 |
  tee -a log/dependency/lz4/preview.log
```

- 入口先检查源码、所需工具、路径关系、`DESTDIR` 和已有输出，预览打印 CMake 配置、构建和安装三条命令。保存预览的是外层的 `tee`，构建和安装目录由正式阶段创建[^entry]<sup>,</sup>[^dependency-guide]。

**构建并安装**

- 核对预览中的源码、工具和输出位置后执行。

```bash
mkdir -p log/dependency/lz4
set -o pipefail
bash util/env/dependency/build_lz4.sh \
  --source-dir env/dependency/src/lz4-1.10.0 \
  --build-dir build/dependency/lz4 \
  --install-dir env/dependency/install/lz4 \
  --cross-prefix "$cross_prefix" \
  --jobs 4 2>&1 |
  tee -a log/dependency/lz4/build.log
```

- `tee -a` 追加状态摘要，`pipefail` 使前端脚本失败时管道也返回失败。完整阶段日志由命令包装器写入 `log/build/lz4/<run_id>/`，结束时查看所提示的目录。失败或中断时沿保留的日志和产物定位[^dependency-guide]。

## 后续构建：直接使用已有 CMake 目录

- 复用现有 CMake 缓存前核对源码、工具链和安装前缀。编译更新构建目录，随后用安装步骤把产物同步到缓存的 `CMAKE_INSTALL_PREFIX`[^dependency-guide]。

**增量编译**

```bash
cmake --build build/dependency/lz4 --parallel 4
```

**同步安装**

```bash
cmake --install build/dependency/lz4
```

- 更换 CMake 选项或安装前缀时，先重新配置再编译、安装。更换工具链、指令集或二进制调用约定，以及缓存来源不明或构建目录搬移时，使用下面的彻底重建流程。

## 清理后重新构建

- 彻底重建时，把 `<workbench>` 换成工作台根目录，只清理本库的构建和安装目录。原始源码、其他依赖和日志留作下一次构建及排查使用[^dependency-guide]。

```bash
rm -rf -- "<workbench>/build/dependency/lz4" \
  "<workbench>/env/dependency/install/lz4"
```

- 清理后按[首次构建](#首次构建使用脚本创建新目录)重新预览、构建和安装。

## 检查安装与运行

- 在工作台根设置安装前缀和工具链。若工具链程序不通过 `PATH` 查找，填实际工具链前缀。

```bash
prefix="$PWD/env/dependency/install/lz4"
cross_prefix="riscv64-unknown-linux-gnu-"
```

**查询包配置**

```bash
env PKG_CONFIG_PATH= PKG_CONFIG_SYSROOT_DIR= \
  PKG_CONFIG_LIBDIR="$prefix/lib/pkgconfig" \
  pkg-config --dont-define-prefix --variable=prefix liblz4
```

**检查 ELF 头和目标属性**

```bash
"${cross_prefix}readelf" -h -A "$prefix/lib/liblz4.so"
```

- 包配置的前缀应等于所选安装目录，ELF（可执行与可链接格式）的架构和属性应符合构建参数。`.pc` 记录配置时的前缀，移动安装树后重新核对。

## 参考资料

[^entry]: [LZ4 构建安装入口的实际参数与命令](../../../util/env/dependency/build_lz4.sh)
[^dependency-guide]: [八项依赖的工具、日志与验收规则](README.md)
