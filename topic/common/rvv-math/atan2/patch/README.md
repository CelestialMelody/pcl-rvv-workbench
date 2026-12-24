# Split-17 寄存器接口验证补丁

[验证命令](../doc/run-command.md#验证寄存器接口补丁) · [源码讲解](../../../../../doc/topic/common/rvv-math/atan2/tutorial.md#寄存器接口的输入与输出)

[实现补丁](v1/rvv_math.hpp.patch)只向 `common/include/pcl/common/impl/rvv_math.hpp` 的 `pcl` 命名空间添加一个函数。此头文件已经列入 `common/CMakeLists.txt`，可以沿用现有安装路径和 `__RVV10__` 编译条件。工作台只在隔离构建目录中应用补丁，保留原有函数，不修改 PCL 源码、安装或调用方。

`pcl::atan2_RVV_f32m2(y, x, vl)` 由 `__RVV10__` 控制。输入为两个 f32m2 向量，vl 由调用方按 e32m2 设置，输出的有效位置为近似弧度角。有限值沿用 Split-17 的九个单精度系数，带符号零决定分支。无穷按轴或对角线处理，NaN 只保证结果类别。不承诺与 libm 逐位相同、异常标志或 errno 一致。

`make fit` 核对[实验系数](../experiment/atan2_coefficients.hpp)和补丁中常量的位模式。`make verify-patch` 在 RVV 模式逐项比较这两个实现。标准 `verify`、`perf-check` 和板卡测量仍编译[数组实验](../experiment/atan2.cpp)。[直接验证 PCL 源码](../doc/run-command.md#直接验证-pcl-源码)使用已接入的函数和 PCL 原生测试，不生成头文件副本。

[补丁文件说明](../../../../../doc/mirror/topic/common/rvv-math/atan2/patch/v1/rvv_math.hpp.patch.md)

[原生测试增量](v1/test_rvv_math.cpp.patch)提供三项 `RVVMath.Atan2*` 测试。[测试补丁说明](../../../../../doc/mirror/topic/common/rvv-math/atan2/patch/v1/test_rvv_math.cpp.patch.md)

## 重放起点

固定使用 [PointCloudLibrary/pcl 上游提交 c4cd7d4b8](https://github.com/PointCloudLibrary/pcl/commit/c4cd7d4b8223559a8a33199184ed091ff8d4e3ed)。此提交尚无 `rvv_math.hpp` 和 `test_rvv_math.cpp`。从上游开始，工作台在构建副本中分两步恢复本题的测试环境。

1. [前置补丁](../baseline/upstream.patch)创建两个文件并登记到 common 和 test_common。它保留反余弦、锐角、exp、log 的实现和用例，作为本题 V1 所需的上下文。
2. `patch/v1/` 只添加 atan2的实现和用例。acos 和 atan2 分别从空的上游副本开始，各自完成后生成相同的数学头和原生测试源。不要在同一源码副本里叠加两个主题的前置补丁。

本版前置补丁对应四个入口共存的数学头。重放后 `RVVMath.*` 共 12 项，默认筛选仍为本题三项。若本地只有接入 exp 和 log 之前的数学文件，请按下节使用固定上游副本。

已有共享文件时，构建工具跳过前置补丁，按局部上下文判断是否要先撤下已接入的实现。遇到冲突请按下文重新导出固定版本。日常检查已接入的源码仍用 `TOPIC_VERSION=pcl`，该模式不会生成缺失文件。

## 从上游复跑

在工作台根目录的同一个 Bash 终端执行。需要 GNU patch、交叉工具链、QEMU、PCL 配置头和 RVV 测试依赖。下列命令只从 Git 读取上游对象，不切换任何分支。若本地没有该对象，请先从 [PCL 官方仓库](https://github.com/PointCloudLibrary/pcl) 取得包含该提交的源码历史。

```bash
pcl_src=$(realpath "${PCL_SOURCE:-../pcl-repos/pcl}")
```

```bash
base=$(mktemp -d)
```

```bash
git -C "$pcl_src" archive c4cd7d4b8223559a8a33199184ed091ff8d4e3ed | tar -x -C "$base"
```

```bash
make verify-pcl TOPIC=common/rvv-math/atan2 TOPIC_VERSION=v1 PCL_SOURCE="$base"
```

预期执行本题三项原生测试。日志中的 `prepare-pcl-overlay.log` 记录补丁顺序。查看 `build/topic/common/rvv-math/atan2/v1/pcl-overlay/` 中的数学头、测试源和两份 CMake 清单。Make 直接编译测试源，不会在原始源码目录内创建文件或重建安装。

## 复现最初的文件创建

如需检查 CMake 登记或在独立源码目录中构建完整的 `test_common`，在刚导出的空白上游副本中依次应用下列补丁。第一步建立本题的输入，第二步加入本题实现。这是重建当前数学文件所需的最小源码范围，不包含其他模块的优化。只运行上述 Make 命令时可跳过本节。

```bash
git -C "$base" init -q
```

```bash
git -C "$base" apply --check --whitespace=error-all "$PWD"/topic/common/rvv-math/atan2/baseline/upstream.patch
```

```bash
git -C "$base" apply --whitespace=error-all "$PWD"/topic/common/rvv-math/atan2/baseline/upstream.patch
```

```bash
git -C "$base" apply --check --whitespace=error-all "$PWD"/topic/common/rvv-math/atan2/patch/v1/*.patch
```

```bash
git -C "$base" apply --whitespace=error-all "$PWD"/topic/common/rvv-math/atan2/patch/v1/*.patch
```

```bash
make verify-pcl TOPIC=common/rvv-math/atan2 TOPIC_VERSION=pcl PCL_SOURCE="$base"
```

预期仍通过三项。这里使用 `pcl` 直验刚生成的文件，不再撤下补丁。注册目标的构建与安装另见 [PCL 编译说明](../../../../../doc/env/pcl/compilation.md)。[前置补丁说明](../../../../../doc/mirror/topic/common/rvv-math/atan2/baseline/upstream.patch.md)

## 测量寄存器接口

常规算法主批保留原数组实现。要比较寄存器版和数组版，使用[同轮对照](../doc/run-command.md#对照数组和寄存器)。直接包含所选 PCL 源码树中的 `common/include/pcl/common/impl/rvv_math.hpp`，要求已有 atan2 助手。 [单项检查](../doc/test-command.md#分开观察返回值和浮点标志)单独观察浮点标志。
