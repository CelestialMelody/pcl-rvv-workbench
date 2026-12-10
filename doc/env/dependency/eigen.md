# Eigen 头文件安装

- Eigen 入口使用已有 5.0.1 开发源码，安装矩阵、向量及模板计算所需的头文件和包配置[^entry]。
- 此入口使用工具链和已有源码。共用的路径、工具和日志规则见依赖总览[^dependency-guide]。

## 配置与产物

- 脚本用源码根执行独立 CMake 配置，安装头、Eigen3 的 CMake 包与 pkg-config 配置。测试、BLAS/LAPACK、文档和演示由构建选项关闭[^entry]。
- 消费端在编译时选用 RVV（RISC-V 向量扩展）后端与向量长度。PCL 入口使用 `EIGEN_RISCV64_USE_RVV10`、`EIGEN_RISCV64_DEFAULT_LMUL=2` 及 `-mrvv-vector-bits=zvl`。单独构建测试时核对同样的接口和对齐条件[^pcl-flags]。

| 目录 | 用途 |
| --- | --- |
| `env/dependency/src/eigen/` | 构建入口读取的原始源码 |
| `build/dependency/eigen/` | 构建工具保存配置、对象和中间产物 |
| `env/dependency/install/eigen/` | 消费程序读取的已安装头、库或包配置 |

- 主要安装产物为 `include/eigen3/Eigen/Core`、`share/eigen3/cmake/Eigen3Config.cmake` 和 `share/pkgconfig/eigen3.pc`。

## 首次构建

- 从工作台根在同一个 Bash 会话中运行下面的代码块。将 `cross_prefix` 设为能找到所选工具链的前缀。下面示例通过 `PATH` 查找，工具链装在其他位置时填写实际前缀。

```bash
cross_prefix="riscv64-unknown-linux-gnu-"
```

- 首次入口只接收新的构建和安装路径，空目录和悬空软链接也会被判为已有路径。输出互相分离，并位于原始源码树之外。`DESTDIR` 为空时按指定安装目录写入。默认目标使用 `rv64gcv_zvl256b` 指令集、`lp64d` 二进制调用约定和 4 路并行[^entry]<sup>,</sup>[^dependency-guide]。

**预览命令**

```bash
mkdir -p log/dependency/eigen
set -o pipefail
bash util/env/dependency/build_eigen.sh \
  --source-dir env/dependency/src/eigen \
  --build-dir build/dependency/eigen \
  --install-dir env/dependency/install/eigen \
  --cross-prefix "$cross_prefix" \
  --jobs 4 --dry-run 2>&1 |
  tee -a log/dependency/eigen/preview.log
```

- 入口检查源码、工具、`DESTDIR`、输出位置及需要的前置安装，查询编译器的目标系统根目录（sysroot），再打印计划命令。保存预览的是外层的 `tee`，构建和安装目录由正式阶段创建[^entry]<sup>,</sup>[^dependency-guide]。

**构建并安装**

- 核对预览中的源码、工具和输出位置后执行。

```bash
mkdir -p log/dependency/eigen
set -o pipefail
bash util/env/dependency/build_eigen.sh \
  --source-dir env/dependency/src/eigen \
  --build-dir build/dependency/eigen \
  --install-dir env/dependency/install/eigen \
  --cross-prefix "$cross_prefix" \
  --jobs 4 2>&1 |
  tee -a log/dependency/eigen/build.log
```

- `tee -a` 追加状态摘要，`pipefail` 使前端脚本失败时管道也返回失败。完整阶段日志由命令包装器写入 `log/build/eigen/<run_id>/`，结束时查看所提示的目录。失败或中断时沿保留的日志和产物定位[^dependency-guide]。

## 后续更新

- 复用现有 CMake 缓存前核对源码、工具链和安装前缀。编译更新构建目录，随后用安装步骤把产物同步到缓存的 `CMAKE_INSTALL_PREFIX`[^dependency-guide]。

**增量编译**

```bash
cmake --build build/dependency/eigen --parallel 4
```

**同步安装**

```bash
cmake --install build/dependency/eigen
```

## 清理后重新构建

- 彻底重建时，把 `<workbench>` 换成工作台根目录，只清理本库的构建和安装目录。原始源码、其他依赖和日志留作下一次构建及排查使用[^dependency-guide]。

```bash
rm -rf -- "<workbench>/build/dependency/eigen" \
  "<workbench>/env/dependency/install/eigen"
```

- 清理后按[首次构建](#首次构建)重新预览、构建和安装。

## 检查安装与运行

- 在工作台根设置安装前缀和工具链。若工具链程序不通过 `PATH` 查找，填实际工具链前缀。

```bash
prefix="$PWD/env/dependency/install/eigen"
cross_prefix="riscv64-unknown-linux-gnu-"
```

**查询包配置**

```bash
env PKG_CONFIG_PATH= PKG_CONFIG_SYSROOT_DIR= \
  PKG_CONFIG_LIBDIR="$prefix/share/pkgconfig" \
  pkg-config --dont-define-prefix --variable=pcfiledir eigen3
```

**核对头文件和 CMake 包**

```bash
ls -l "$prefix/include/eigen3/Eigen/Core" \
  "$prefix/share/eigen3/cmake/Eigen3Config.cmake"
```

- 包文件位置应指向本次安装的 `share/pkgconfig`。功能验收用安装头编译固定小矩阵乘法并对照已知结果。验证 RVV 后端时，记录消费者实际使用的宏、指令集和固定向量长度。

## 参考资料

[^entry]: [Eigen 头文件安装入口的实际参数与命令](../../../util/env/dependency/build_eigen.sh)
[^dependency-guide]: [八项依赖的工具、日志与验收规则](README.md)
[^pcl-flags]: [PCL 构建时使用的 Eigen 后端参数](../pcl/rvv.md#依赖与编译约定)
