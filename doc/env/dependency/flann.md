# FLANN 构建安装

- FLANN 入口从 1.9.2 源码构建 C 与 C++ 共享库，供 PCL 搜索及邻域接口使用[^entry]。
- 先[安装 LZ4](lz4.md)，再用 `--lz4-dir` 传入其目标架构安装前缀。共用的路径、工具和日志规则见依赖总览[^dependency-guide]。

## 配置与产物

- 保留 C 绑定，使 `flann.pc` 声明的库对应安装产物。关闭静态默认目标、Python、Matlab、CUDA、MPI、OpenMP、测试、示例、文档和可选 HDF5 探测。GoogleTest 下载随上游测试关闭[^entry]。
- CMake 会向 FLANN 源码位置生成配置头。脚本用 tar 制作 `build/dependency/flann/source/`，排除旧构建和生成头。后续 CMake 增量更新读取这份副本，原始源码和已有的 CMake 最低版本调整作为复制输入[^entry]。
- 入口用 `patch` 在副本中应用半径接口与包配置补丁。补丁基于 `f9caaf609d8b8cb2b7104a85cf59eb92c275a25d`，适配其他版本时核对对应虚函数签名和补丁上下文。半径参数改为基类使用的 float，使用 `override` 并保留其他重载，可修正 double 自动调参索引经基类查询可能返回零邻居的问题[^flann-patch]。
- 补丁在 `flann.pc` 使用空格分隔链接参数并公开 `liblz4` 依赖。脚本固定这套 LZ4 的库路径并限制包搜索目录，FLANN 导出可能记录其绝对路径。修改原始源码或补丁时重制副本，并更新受影响的消费者[^flann-patch]<sup>,</sup>[^entry]。

| 目录 | 用途 |
| --- | --- |
| `env/dependency/src/flann/` | 构建入口读取的原始源码 |
| `build/dependency/flann/` | 构建工具保存配置、对象和中间产物 |
| `env/dependency/install/flann/` | 消费程序读取的已安装头、库或包配置 |

- 主要安装产物为 `include/flann/`、`lib/libflann.so*`、`lib/libflann_cpp.so*`、`lib/cmake/flann/flann-config.cmake` 和 `lib/pkgconfig/flann.pc`。

## 首次构建

- 从工作台根在同一个 Bash 会话中运行下面的代码块。将 `cross_prefix` 设为能找到所选工具链的前缀。下面示例通过 `PATH` 查找，工具链装在其他位置时填写实际前缀。

```bash
cross_prefix="riscv64-unknown-linux-gnu-"
```

- 首次入口只接收新的构建和安装路径，空目录和悬空软链接也会被判为已有路径。输出互相分离，并位于原始源码树之外。`DESTDIR` 为空时按指定安装目录写入。默认目标使用 `rv64gcv_zvl256b` 指令集、`lp64d` 二进制调用约定和 4 路并行[^entry]<sup>,</sup>[^dependency-guide]。

**预览命令**

```bash
mkdir -p log/dependency/flann
set -o pipefail
bash util/env/dependency/build_flann.sh \
  --source-dir env/dependency/src/flann \
  --build-dir build/dependency/flann \
  --install-dir env/dependency/install/flann \
  --cross-prefix "$cross_prefix" \
  --lz4-dir env/dependency/install/lz4 \
  --jobs 4 --dry-run 2>&1 |
  tee -a log/dependency/flann/preview.log
```

- 入口检查源码、工具、`DESTDIR`、输出位置及需要的前置安装，查询编译器的目标系统根目录（sysroot），再打印计划命令。保存预览的是外层的 `tee`，构建和安装目录由正式阶段创建[^entry]<sup>,</sup>[^dependency-guide]。

**构建并安装**

- 核对预览中的源码、工具和输出位置后执行。

```bash
mkdir -p log/dependency/flann
set -o pipefail
bash util/env/dependency/build_flann.sh \
  --source-dir env/dependency/src/flann \
  --build-dir build/dependency/flann \
  --install-dir env/dependency/install/flann \
  --cross-prefix "$cross_prefix" \
  --lz4-dir env/dependency/install/lz4 \
  --jobs 4 2>&1 |
  tee -a log/dependency/flann/build.log
```

- `tee -a` 追加状态摘要，`pipefail` 使前端脚本失败时管道也返回失败。完整阶段日志由命令包装器写入 `log/build/FLANN/<run_id>/`，结束时查看所提示的目录。失败或中断时沿保留的日志和产物定位[^dependency-guide]。

## 后续更新

- 复用现有 CMake 缓存前核对源码、工具链和安装前缀。编译更新构建目录，随后用安装步骤把产物同步到缓存的 `CMAKE_INSTALL_PREFIX`[^dependency-guide]。

**增量编译**

```bash
cmake --build build/dependency/flann --parallel 4
```

**同步安装**

```bash
cmake --install build/dependency/flann
```

- 缓存仍读取已有的 `source/` 副本。原始源码或准备选项变化后，重新准备副本再配置。依据实际接口变更更新受影响的下游[^entry]。

- 更新半径接口补丁后，首次入口重新编译库内实例，并安装新头与包配置。历史告警可能还在追加日志中，验收读本次输出与实际安装[^flann-patch]。

## 清理后重新构建

- 彻底重建时，把 `<workbench>` 换成工作台根目录，只清理本库的构建和安装目录。原始源码、其他依赖和日志留作下一次构建及排查使用。本库的源码副本随构建目录移除，首次入口会重新复制[^dependency-guide]。

```bash
rm -rf -- "<workbench>/build/dependency/flann" \
  "<workbench>/env/dependency/install/flann"
```

- 清理后按[首次构建](#首次构建)重新预览、构建和安装。

## 检查安装与运行

- 在工作台根设置安装前缀和工具链。若工具链程序不通过 `PATH` 查找，填实际工具链前缀。

```bash
prefix="$PWD/env/dependency/install/flann"
cross_prefix="riscv64-unknown-linux-gnu-"
```

**查询包配置**

```bash
env PKG_CONFIG_PATH= PKG_CONFIG_SYSROOT_DIR= \
  PKG_CONFIG_LIBDIR="$prefix/lib/pkgconfig:$PWD/env/dependency/install/lz4/lib/pkgconfig" \
  pkg-config --dont-define-prefix --variable=prefix flann
```

**检查 ELF 头和目标属性**

```bash
"${cross_prefix}readelf" -h -A "$prefix/lib/libflann_cpp.so"
```

**检查动态依赖**

```bash
"${cross_prefix}readelf" -d "$prefix/lib/libflann_cpp.so"
```

- 包前缀和 LZ4 依赖应对应所选安装。用无等距歧义的固定数据做精确最近邻查询，核对下标与平方距离。C 与 C++ 接口分别按使用范围检查，并核对运行时实际加载的目标库。

## 参考资料

[^entry]: [FLANN 构建安装入口的实际参数与命令](../../../util/env/dependency/build_flann.sh)
[^dependency-guide]: [八项依赖的工具、日志与验收规则](README.md)
[^flann-patch]: [FLANN 半径接口与 pkg-config 补丁](../../../util/env/dependency/patch/flann-radius-search-and-pkgconfig.patch)
