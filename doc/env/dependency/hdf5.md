# HDF5 构建安装

- HDF5 入口使用 2.1.0 源码安装 C、C++ 和高层文件接口的共享库，供使用 HDF5 文件的程序链接[^entry]。
- 先[安装 zlib](zlib.md)，再用 `--zlib-dir` 传入其目标架构安装前缀。共用的路径、工具和日志规则见依赖总览[^dependency-guide]。

## 配置与产物

- 脚本显式选择本次 zlib，启用 deflate 压缩并关闭 SZIP。静态库、命令行工具、utils、Fortran、Java、MPI、测试、示例、文档、插件和外部下载由选项关闭[^entry]。
- 配置生成物留在独立构建目录，关闭源码树的头文件生成选项。未提供交叉运行仿真器时，部分转换探测使用上游默认值。安装后用目标环境核对读写功能[^entry]。
- 脚本为生成的库设置构建和安装 RPATH（运行时库查找路径），指向指定 zlib 的库目录。搬移安装后核对实际加载位置[^entry]。

| 目录 | 用途 |
| --- | --- |
| `env/dependency/src/hdf5-2.1.0/` | 构建入口读取的原始源码 |
| `build/dependency/hdf5/` | 构建工具保存配置、对象和中间产物 |
| `env/dependency/install/hdf5/` | 消费程序读取的已安装头、库或包配置 |

- 主要安装产物为 `include/hdf5.h`、`include/H5Cpp.h`、`lib/libhdf5*.so*` 和 `lib/cmake/hdf5/hdf5-config.cmake`。

## 首次构建

- 从工作台根在同一个 Bash 会话中运行下面的代码块。将 `cross_prefix` 设为能找到所选工具链的前缀。下面示例通过 `PATH` 查找，工具链装在其他位置时填写实际前缀。

```bash
cross_prefix="riscv64-unknown-linux-gnu-"
```

- 首次入口只接收新的构建和安装路径，空目录和悬空软链接也会被判为已有路径。输出互相分离，并位于原始源码树之外。`DESTDIR` 为空时按指定安装目录写入。默认目标使用 `rv64gcv_zvl256b` 指令集、`lp64d` 二进制调用约定和 4 路并行[^entry]<sup>,</sup>[^dependency-guide]。

**预览命令**

```bash
mkdir -p log/dependency/hdf5
set -o pipefail
bash util/env/dependency/build_hdf5.sh \
  --source-dir env/dependency/src/hdf5-2.1.0 \
  --build-dir build/dependency/hdf5 \
  --install-dir env/dependency/install/hdf5 \
  --cross-prefix "$cross_prefix" \
  --zlib-dir env/dependency/install/zlib \
  --jobs 4 --dry-run 2>&1 |
  tee -a log/dependency/hdf5/preview.log
```

- 入口检查源码、工具、`DESTDIR`、输出位置及需要的前置安装，查询编译器的目标系统根目录（sysroot），再打印计划命令。保存预览的是外层的 `tee`，构建和安装目录由正式阶段创建[^entry]<sup>,</sup>[^dependency-guide]。

**构建并安装**

- 核对预览中的源码、工具和输出位置后执行。

```bash
mkdir -p log/dependency/hdf5
set -o pipefail
bash util/env/dependency/build_hdf5.sh \
  --source-dir env/dependency/src/hdf5-2.1.0 \
  --build-dir build/dependency/hdf5 \
  --install-dir env/dependency/install/hdf5 \
  --cross-prefix "$cross_prefix" \
  --zlib-dir env/dependency/install/zlib \
  --jobs 4 2>&1 |
  tee -a log/dependency/hdf5/build.log
```

- `tee -a` 追加状态摘要，`pipefail` 使前端脚本失败时管道也返回失败。完整阶段日志由命令包装器写入 `log/build/HDF5/<run_id>/`，结束时查看所提示的目录。失败或中断时沿保留的日志和产物定位[^dependency-guide]。

## 后续更新

- 复用现有 CMake 缓存前核对源码、工具链和安装前缀。编译更新构建目录，随后用安装步骤把产物同步到缓存的 `CMAKE_INSTALL_PREFIX`[^dependency-guide]。

**增量编译**

```bash
cmake --build build/dependency/hdf5 --parallel 4
```

**同步安装**

```bash
cmake --install build/dependency/hdf5
```

## 清理后重新构建

- 彻底重建时，把 `<workbench>` 换成工作台根目录，只清理本库的构建和安装目录。原始源码、其他依赖和日志留作下一次构建及排查使用[^dependency-guide]。

```bash
rm -rf -- "<workbench>/build/dependency/hdf5" \
  "<workbench>/env/dependency/install/hdf5"
```

- 清理后按[首次构建](#首次构建)重新预览、构建和安装。

## 检查安装与运行

- 在工作台根设置安装前缀和工具链。若工具链程序不通过 `PATH` 查找，填实际工具链前缀。

```bash
prefix="$PWD/env/dependency/install/hdf5"
cross_prefix="riscv64-unknown-linux-gnu-"
```

**查询包配置**

```bash
env PKG_CONFIG_PATH= PKG_CONFIG_SYSROOT_DIR= \
  PKG_CONFIG_LIBDIR="$prefix/lib/pkgconfig:$PWD/env/dependency/install/zlib/lib/pkgconfig" \
  pkg-config --dont-define-prefix --variable=prefix hdf5
```

**检查 ELF 头和目标属性**

```bash
"${cross_prefix}readelf" -h -A "$prefix/lib/libhdf5.so"
```

**检查动态依赖**

```bash
"${cross_prefix}readelf" -d "$prefix/lib/libhdf5.so"
```

- 包前缀、目标架构和动态依赖应对应本次安装。用固定整型数据集检查分块、deflate 过滤器和关闭后读回，逐项比对结果。C++ 与高层接口各按使用范围检查。

## 参考资料

[^entry]: [HDF5 构建安装入口的实际参数与命令](../../../util/env/dependency/build_hdf5.sh)
[^dependency-guide]: [八项依赖的工具、日志与验收规则](README.md)
