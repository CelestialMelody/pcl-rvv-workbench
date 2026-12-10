# Boost 构建安装

- Boost 入口使用 1.88.0 发行源码。宿主 g++ 编译本机运行的 b2，再由 b2 调用 RISC-V 交叉 g++ 生成目标库[^entry]。
- 先[安装 zlib](zlib.md)，再用 `--zlib-dir` 传入其目标架构安装前缀。共用的路径、工具和日志规则见依赖总览[^dependency-guide]。

## 配置与产物

- `--host-cxx` 指定能为宿主 Linux 生成程序的编译器，默认从 `PATH` 找 `g++`。入口另外检查 tar。Boost Jam（构建配置语言）对路径的限制见依赖总览[^entry]<sup>,</sup>[^dependency-guide]。
- 入口只复制构建引擎源码，在构建目录生成 b2 及 `user-config.jam`。随后 b2 读取原始头和库源码，使用外置 b2 构建目录和本次 Jam 配置，清空 `site-config` 与 `project-config`[^entry]。
- 安装全量头和 `system`、`iostreams`、`filesystem`、`serialization` 四组共享组件，传递依赖由 b2 处理。Iostreams 使用指定 zlib，BZip2、LZMA、Zstd 和 ICU 关闭[^entry]。

| 目录 | 用途 |
| --- | --- |
| `env/dependency/src/boost_1_88_0/` | 构建入口读取的原始源码 |
| `build/dependency/boost/` | 构建工具保存配置、对象和中间产物 |
| `env/dependency/install/boost/` | 消费程序读取的已安装头、库或包配置 |

- 主要安装产物为 `include/boost/`、四项组件及传递依赖的 `libboost_*.so*`，以及 `lib/cmake/Boost-1.88.0/BoostConfig.cmake` 与组件配置。

## 首次构建

- 从工作台根在同一个 Bash 会话中运行下面的代码块。将 `cross_prefix` 设为能找到所选工具链的前缀。下面示例通过 `PATH` 查找，工具链装在其他位置时填写实际前缀。

```bash
cross_prefix="riscv64-unknown-linux-gnu-"
```

- 首次入口只接收新的构建和安装路径，空目录和悬空软链接也会被判为已有路径。输出互相分离，并位于原始源码树之外。`DESTDIR` 为空时按指定安装目录写入。默认目标使用 `rv64gcv_zvl256b` 指令集、`lp64d` 二进制调用约定和 4 路并行[^entry]<sup>,</sup>[^dependency-guide]。

**预览命令**

```bash
mkdir -p log/dependency/boost
set -o pipefail
bash util/env/dependency/build_boost.sh \
  --source-dir env/dependency/src/boost_1_88_0 \
  --build-dir build/dependency/boost \
  --install-dir env/dependency/install/boost \
  --cross-prefix "$cross_prefix" \
  --zlib-dir env/dependency/install/zlib \
  --host-cxx g++ \
  --jobs 4 --dry-run 2>&1 |
  tee -a log/dependency/boost/preview.log
```

- 入口检查源码、工具、`DESTDIR`、输出位置及需要的前置安装，查询编译器的目标系统根目录（sysroot），再打印计划命令。保存预览的是外层的 `tee`，构建和安装目录由正式阶段创建[^entry]<sup>,</sup>[^dependency-guide]。

**构建并安装**

- 核对预览中的源码、工具和输出位置后执行。

```bash
mkdir -p log/dependency/boost
set -o pipefail
bash util/env/dependency/build_boost.sh \
  --source-dir env/dependency/src/boost_1_88_0 \
  --build-dir build/dependency/boost \
  --install-dir env/dependency/install/boost \
  --cross-prefix "$cross_prefix" \
  --zlib-dir env/dependency/install/zlib \
  --host-cxx g++ \
  --jobs 4 2>&1 |
  tee -a log/dependency/boost/build.log
```

- `tee -a` 追加状态摘要，`pipefail` 使前端脚本失败时管道也返回失败。完整阶段日志由命令包装器写入 `log/build/boost/<run_id>/`，结束时查看所提示的目录。失败或中断时沿保留的日志和产物定位[^dependency-guide]。

## 后续更新

- 当宿主 b2、`user-config.jam` 和构建目录均已准备好，复用预览日志最后的 b2 install 命令。源码目录、构建目录、Jam 配置、安装前缀和组件保持与初次构建一致。b2 在 install 目标中完成增量编译和安装[^entry]。

## 清理后重新构建

- 彻底重建时，把 `<workbench>` 换成工作台根目录，只清理本库的构建和安装目录。原始源码、其他依赖和日志留作下一次构建及排查使用。本库的宿主 b2、Jam 配置和缓存也随构建目录移除，首次入口会重建[^dependency-guide]。

```bash
rm -rf -- "<workbench>/build/dependency/boost" \
  "<workbench>/env/dependency/install/boost"
```

- 清理后按[首次构建](#首次构建)重新预览、构建和安装。

## 检查安装与运行

- 在工作台根设置安装前缀和工具链。若工具链程序不通过 `PATH` 查找，填实际工具链前缀。

```bash
prefix="$PWD/env/dependency/install/boost"
cross_prefix="riscv64-unknown-linux-gnu-"
```

**核对头文件和 CMake 包**

```bash
ls -l "$prefix/include/boost/version.hpp" \
  "$prefix/lib/cmake/Boost-1.88.0/BoostConfig.cmake"
```

**检查 ELF 头和目标属性**

```bash
"${cross_prefix}readelf" -h -A "$prefix/lib/libboost_iostreams.so"
```

**检查动态依赖**

```bash
"${cross_prefix}readelf" -d "$prefix/lib/libboost_iostreams.so"
```

- 库的 ELF 架构和 ABI 应符合交叉配置，`NEEDED` 只记录依赖名称，运行时核对所载入的实际库。功能检查覆盖 Filesystem 临时文件查询、Iostreams gzip 压缩解压与 Serialization 归档往返。

## 参考资料

[^entry]: [Boost 构建安装入口的实际参数与命令](../../../util/env/dependency/build_boost.sh)
[^dependency-guide]: [八项依赖的工具、日志与验收规则](README.md)
