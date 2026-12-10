# GoogleTest 构建安装

- GoogleTest 入口使用已有 1.18.0 源码安装共享框架，供工作台的主题正确性检查使用[^entry]。
- 此入口使用工具链和已有源码。共用的路径、工具和日志规则见依赖总览[^dependency-guide]。

## 配置与产物

- 构建共享版 `gtest`、`gtest_main`、`gmock` 和 `gmock_main`。启用 pthread，关闭框架自身的测试、示例和 Abseil，使用 C++17[^entry]。
- 主题测试驱动从安装读取框架头和库，`gtest_main` 提供程序入口。当前 PCL 支撑安装关闭全局测试，工作台主题独立运行[^theme-make]。

| 目录 | 用途 |
| --- | --- |
| `env/dependency/src/googletest/` | 构建入口读取的原始源码 |
| `build/dependency/gtest/` | 构建工具保存配置、对象和中间产物 |
| `env/dependency/install/gtest/` | 消费程序读取的已安装头、库或包配置 |

- 主要安装产物为 `include/gtest/`、`include/gmock/`、`lib/libgtest*.so*`、`lib/libgmock*.so*` 和 `lib/cmake/GTest/GTestConfig.cmake`。

## 首次构建

- 从工作台根在同一个 Bash 会话中运行下面的代码块。将 `cross_prefix` 设为能找到所选工具链的前缀。下面示例通过 `PATH` 查找，工具链装在其他位置时填写实际前缀。

```bash
cross_prefix="riscv64-unknown-linux-gnu-"
```

- 首次入口只接收新的构建和安装路径，空目录和悬空软链接也会被判为已有路径。输出互相分离，并位于原始源码树之外。`DESTDIR` 为空时按指定安装目录写入。默认目标使用 `rv64gcv_zvl256b` 指令集、`lp64d` 二进制调用约定和 4 路并行[^entry]<sup>,</sup>[^dependency-guide]。

**预览命令**

```bash
mkdir -p log/dependency/gtest
set -o pipefail
bash util/env/dependency/build_gtest.sh \
  --source-dir env/dependency/src/googletest \
  --build-dir build/dependency/gtest \
  --install-dir env/dependency/install/gtest \
  --cross-prefix "$cross_prefix" \
  --jobs 4 --dry-run 2>&1 |
  tee -a log/dependency/gtest/preview.log
```

- 入口检查源码、工具、`DESTDIR`、输出位置及需要的前置安装，查询编译器的目标系统根目录（sysroot），再打印计划命令。保存预览的是外层的 `tee`，构建和安装目录由正式阶段创建[^entry]<sup>,</sup>[^dependency-guide]。

**构建并安装**

- 核对预览中的源码、工具和输出位置后执行。

```bash
mkdir -p log/dependency/gtest
set -o pipefail
bash util/env/dependency/build_gtest.sh \
  --source-dir env/dependency/src/googletest \
  --build-dir build/dependency/gtest \
  --install-dir env/dependency/install/gtest \
  --cross-prefix "$cross_prefix" \
  --jobs 4 2>&1 |
  tee -a log/dependency/gtest/build.log
```

- `tee -a` 追加状态摘要，`pipefail` 使前端脚本失败时管道也返回失败。完整阶段日志由命令包装器写入 `log/build/GoogleTest/<run_id>/`，结束时查看所提示的目录。失败或中断时沿保留的日志和产物定位[^dependency-guide]。

## 后续更新

- 复用现有 CMake 缓存前核对源码、工具链和安装前缀。编译更新构建目录，随后用安装步骤把产物同步到缓存的 `CMAKE_INSTALL_PREFIX`[^dependency-guide]。

**增量编译**

```bash
cmake --build build/dependency/gtest --parallel 4
```

**同步安装**

```bash
cmake --install build/dependency/gtest
```

## 清理后重新构建

- 彻底重建时，把 `<workbench>` 换成工作台根目录，只清理本库的构建和安装目录。原始源码、其他依赖和日志留作下一次构建及排查使用[^dependency-guide]。

```bash
rm -rf -- "<workbench>/build/dependency/gtest" \
  "<workbench>/env/dependency/install/gtest"
```

- 清理后按[首次构建](#首次构建)重新预览、构建和安装。

## 检查安装与运行

- 在工作台根设置安装前缀和工具链。若工具链程序不通过 `PATH` 查找，填实际工具链前缀。

```bash
prefix="$PWD/env/dependency/install/gtest"
cross_prefix="riscv64-unknown-linux-gnu-"
```

**查询包配置**

```bash
env PKG_CONFIG_PATH= PKG_CONFIG_SYSROOT_DIR= \
  PKG_CONFIG_LIBDIR="$prefix/lib/pkgconfig" \
  pkg-config --dont-define-prefix --variable=libdir gtest
```

**检查 ELF 头和目标属性**

```bash
"${cross_prefix}readelf" -h -A "$prefix/lib/libgtest.so"
```

**检查动态依赖**

```bash
"${cross_prefix}readelf" -d "$prefix/lib/libgtest.so"
```

- 这套 `gtest.pc` 用 `libdir` 指明库目录，应对应本次安装的 `lib/`。链接 `gtest_main` 运行确实注册的用例并确认成功。使用 gmock 时另核对预期调用次数和返回值。

## 参考资料

[^entry]: [GoogleTest 构建安装入口的实际参数与命令](../../../util/env/dependency/build_gtest.sh)
[^dependency-guide]: [八项依赖的工具、日志与验收规则](README.md)
[^theme-make]: [主题 Makefile 的 GoogleTest 链接及运行入口](../../../topic/common/rvv-point-kernel/Makefile)
