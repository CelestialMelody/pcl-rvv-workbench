# libpng 构建安装

- libpng 入口从 1.6.54 源码构建共享库，显式链接指定 zlib，供 PCL io 的 PNG 接口使用[^entry]。
- 先[安装 zlib](zlib.md)，再用 `--zlib-dir` 传入其目标架构安装前缀。共用的路径、工具和日志规则见依赖总览[^dependency-guide]。

## 配置与产物

- 入口关闭静态库、测试、工具和 PNG 自身的显式 RVV 优化。编译器按共同目标指令集生成代码。生成新配置头需要宿主 awk[^entry]。
- 脚本先用 tar 制作 `build/dependency/libpng/source/` 工作副本，过滤源码旁的旧 `pnglibconf.h`、`config.h`、Makefile 及编译产物。新头由宿主 awk 和交叉预处理生成，CMake 在构建目录写入配置[^entry]。

| 目录 | 用途 |
| --- | --- |
| `env/dependency/src/libpng-1.6.54/` | 构建入口读取的原始源码 |
| `build/dependency/libpng/` | 构建工具保存配置、对象和中间产物 |
| `env/dependency/install/libpng/` | 消费程序读取的已安装头、库或包配置 |

- 主要安装产物为 `include/png.h`、`include/pnglibconf.h`、`lib/libpng16.so*`、`lib/pkgconfig/libpng16.pc` 和 `lib/cmake/PNG/PNGConfig.cmake`。

## 首次构建

- 从工作台根在同一个 Bash 会话中运行下面的代码块。将 `cross_prefix` 设为能找到所选工具链的前缀。下面示例通过 `PATH` 查找，工具链装在其他位置时填写实际前缀。

```bash
cross_prefix="riscv64-unknown-linux-gnu-"
```

- 首次入口只接收新的构建和安装路径，空目录和悬空软链接也会被判为已有路径。输出互相分离，并位于原始源码树之外。`DESTDIR` 为空时按指定安装目录写入。默认目标使用 `rv64gcv_zvl256b` 指令集、`lp64d` 二进制调用约定和 4 路并行[^entry]<sup>,</sup>[^dependency-guide]。

**预览命令**

```bash
mkdir -p log/dependency/libpng
set -o pipefail
bash util/env/dependency/build_libpng.sh \
  --source-dir env/dependency/src/libpng-1.6.54 \
  --build-dir build/dependency/libpng \
  --install-dir env/dependency/install/libpng \
  --cross-prefix "$cross_prefix" \
  --zlib-dir env/dependency/install/zlib \
  --jobs 4 --dry-run 2>&1 |
  tee -a log/dependency/libpng/preview.log
```

- 入口检查源码、工具、`DESTDIR`、输出位置及需要的前置安装，查询编译器的目标系统根目录（sysroot），再打印计划命令。保存预览的是外层的 `tee`，构建和安装目录由正式阶段创建[^entry]<sup>,</sup>[^dependency-guide]。

**构建并安装**

- 核对预览中的源码、工具和输出位置后执行。

```bash
mkdir -p log/dependency/libpng
set -o pipefail
bash util/env/dependency/build_libpng.sh \
  --source-dir env/dependency/src/libpng-1.6.54 \
  --build-dir build/dependency/libpng \
  --install-dir env/dependency/install/libpng \
  --cross-prefix "$cross_prefix" \
  --zlib-dir env/dependency/install/zlib \
  --jobs 4 2>&1 |
  tee -a log/dependency/libpng/build.log
```

- `tee -a` 追加状态摘要，`pipefail` 使前端脚本失败时管道也返回失败。完整阶段日志由命令包装器写入 `log/build/libpng/<run_id>/`，结束时查看所提示的目录。失败或中断时沿保留的日志和产物定位[^dependency-guide]。

## 后续更新

- 复用现有 CMake 缓存前核对源码、工具链和安装前缀。编译更新构建目录，随后用安装步骤把产物同步到缓存的 `CMAKE_INSTALL_PREFIX`[^dependency-guide]。

**增量编译**

```bash
cmake --build build/dependency/libpng --parallel 4
```

**同步安装**

```bash
cmake --install build/dependency/libpng
```

- 缓存仍读取已有的 `source/` 副本。原始源码或准备选项变化后，重新准备副本再配置。依据实际接口变更更新受影响的下游[^entry]。

## 清理后重新构建

- 彻底重建时，把 `<workbench>` 换成工作台根目录，只清理本库的构建和安装目录。原始源码、其他依赖和日志留作下一次构建及排查使用。本库的源码副本随构建目录移除，首次入口会重新复制[^dependency-guide]。

```bash
rm -rf -- "<workbench>/build/dependency/libpng" \
  "<workbench>/env/dependency/install/libpng"
```

- 清理后按[首次构建](#首次构建)重新预览、构建和安装。

## 检查安装与运行

- 在工作台根设置安装前缀和工具链。若工具链程序不通过 `PATH` 查找，填实际工具链前缀。

```bash
prefix="$PWD/env/dependency/install/libpng"
cross_prefix="riscv64-unknown-linux-gnu-"
```

**查询包配置**

```bash
env PKG_CONFIG_PATH= PKG_CONFIG_SYSROOT_DIR= \
  PKG_CONFIG_LIBDIR="$prefix/lib/pkgconfig:$PWD/env/dependency/install/zlib/lib/pkgconfig" \
  pkg-config --dont-define-prefix --variable=prefix libpng16
```

**检查 ELF 头和目标属性**

```bash
"${cross_prefix}readelf" -h -A "$prefix/lib/libpng16.so"
```

**检查动态依赖**

```bash
"${cross_prefix}readelf" -d "$prefix/lib/libpng16.so"
```

- 包前缀应指向本次安装，库应为 RISC-V，动态依赖可用于核对链接的 zlib 名称。功能检查用固定 2×2 RGBA 像素编码、解码，核对尺寸、完整像素和实际加载的 zlib。

## 参考资料

[^entry]: [libpng 构建安装入口的实际参数与命令](../../../util/env/dependency/build_libpng.sh)
[^dependency-guide]: [八项依赖的工具、日志与验收规则](README.md)
