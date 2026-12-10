# zlib 构建安装

- zlib 的入口从已有 1.3.2 源码构建 RISC-V Linux 的两种库，供 Boost Iostreams、HDF5 和 libpng 使用[^entry]。
- 此入口使用工具链和已有源码。共用的路径、工具和日志规则见依赖总览[^dependency-guide]。

## 构建入口与产物

- 入口使用源码根的 CMake 规则，在构建目录生成 `zconf.h`、库和包配置。选用其他版本时核对同名选项和生成文件的位置[^entry]。
- `ZLIB_BUILD_SHARED=ON`、`ZLIB_BUILD_STATIC=ON` 生成共享库和静态库。`ZLIB_BUILD_TESTING=OFF` 关闭上游测试，`ZLIB_INSTALL=ON` 启用安装，`ZLIB_PREFIX=OFF` 保留标准函数名。contrib 组件沿用默认关闭设置[^entry]。

| 目录 | 用途 |
| --- | --- |
| `env/dependency/src/zlib-1.3.2/` | 构建入口读取的原始源码 |
| `build/dependency/zlib/` | 构建工具保存配置、对象和中间产物 |
| `env/dependency/install/zlib/` | 消费程序读取的已安装头、库或包配置 |

- 主要安装产物为 `include/zlib.h`、`include/zconf.h`、`lib/libz.so*`、`lib/libz.a`、`lib/pkgconfig/zlib.pc` 和 `lib/cmake/zlib/` 的 CMake 包配置。

## 首次构建

- 从工作台根在同一个 Bash 会话中运行下面的代码块。将 `cross_prefix` 设为能找到所选工具链的前缀。下面示例通过 `PATH` 查找，工具链装在其他位置时填写实际前缀。

```bash
cross_prefix="riscv64-unknown-linux-gnu-"
```

- 首次入口只接收新的构建和安装路径，空目录和悬空软链接也会被判为已有路径。输出互相分离，并位于原始源码树之外。`DESTDIR` 为空时按指定安装目录写入。默认目标使用 `rv64gcv_zvl256b` 指令集、`lp64d` 二进制调用约定和 4 路并行[^entry]<sup>,</sup>[^dependency-guide]。

**预览命令**

```bash
mkdir -p log/dependency/zlib
set -o pipefail
bash util/env/dependency/build_zlib.sh \
  --source-dir env/dependency/src/zlib-1.3.2 \
  --build-dir build/dependency/zlib \
  --install-dir env/dependency/install/zlib \
  --cross-prefix "$cross_prefix" \
  --jobs 4 --dry-run 2>&1 |
  tee -a log/dependency/zlib/preview.log
```

- 入口先检查源码、所需工具、路径关系、`DESTDIR` 和已有输出，预览打印 CMake 配置、构建和安装三条命令。保存预览的是外层的 `tee`，构建和安装目录由正式阶段创建[^entry]<sup>,</sup>[^dependency-guide]。

**构建并安装**

- 核对预览中的源码、工具和输出位置后执行。

```bash
mkdir -p log/dependency/zlib
set -o pipefail
bash util/env/dependency/build_zlib.sh \
  --source-dir env/dependency/src/zlib-1.3.2 \
  --build-dir build/dependency/zlib \
  --install-dir env/dependency/install/zlib \
  --cross-prefix "$cross_prefix" \
  --jobs 4 2>&1 |
  tee -a log/dependency/zlib/build.log
```

- `tee -a` 追加状态摘要，`pipefail` 使前端脚本失败时管道也返回失败。完整阶段日志由命令包装器写入 `log/build/zlib/<run_id>/`，结束时查看所提示的目录。失败或中断时沿保留的日志和产物定位[^dependency-guide]。

## 后续更新

- 复用现有 CMake 缓存前核对源码、工具链和安装前缀。编译更新构建目录，随后用安装步骤把产物同步到缓存的 `CMAKE_INSTALL_PREFIX`[^dependency-guide]。

**增量编译**

```bash
cmake --build build/dependency/zlib --parallel 4
```

**同步安装**

```bash
cmake --install build/dependency/zlib
```

## 清理后重新构建

- 彻底重建时，把 `<workbench>` 换成工作台根目录，只清理本库的构建和安装目录。原始源码、其他依赖和日志留作下一次构建及排查使用[^dependency-guide]。

```bash
rm -rf -- "<workbench>/build/dependency/zlib" \
  "<workbench>/env/dependency/install/zlib"
```

- 清理后按[首次构建](#首次构建)重新预览、构建和安装。

## 检查安装与运行

- 在工作台根设置安装前缀和工具链。若工具链程序不通过 `PATH` 查找，填实际工具链前缀。

```bash
prefix="$PWD/env/dependency/install/zlib"
cross_prefix="riscv64-unknown-linux-gnu-"
```

**查询包配置**

```bash
env PKG_CONFIG_PATH= PKG_CONFIG_SYSROOT_DIR= \
  PKG_CONFIG_LIBDIR="$prefix/lib/pkgconfig" \
  pkg-config --dont-define-prefix --variable=prefix zlib
```

**检查 ELF 头和目标属性**

```bash
"${cross_prefix}readelf" -h -A "$prefix/lib/libz.so"
```

- 检查包前缀、目标架构和生成的共享及静态库。功能验收分别链接两种库，对同一个固定输入做压缩、解压往返。共享库调用还应核对实际运行时加载的库路径。

## 参考资料

[^entry]: [zlib 构建安装入口的实际参数与命令](../../../util/env/dependency/build_zlib.sh)
[^dependency-guide]: [八项依赖的工具、日志与验收规则](README.md)
