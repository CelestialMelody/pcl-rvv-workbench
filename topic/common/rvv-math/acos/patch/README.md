# 反余弦与锐角的函数补丁

日常检查用 [verify-pcl](../doc/run-command.md#验证-pcl-数学头) 直接编译所选 PCL。只有显式选择 `TOPIC_VERSION=v1` 才会在构建副本重放下面两份增量。它们不创建共享文件，也不改变安装或测试清单。

## 数学头与原生用例

- [数学头补丁](v1/rvv_math.hpp.patch)添加反余弦多项式、反余弦入口以及两种锐角重载，保留同一文件内的 atan2、exp 和 log。
- [测试补丁](v1/test_rvv_math.cpp.patch)添加对应的三项原生用例。默认筛选 `RVVMath.Acos*:RVVMath.AcuteAngle*`，不会把 atan2 的用例计入本题。
- 工作台的 [数组实现](../experiment/acos.cpp)与[冻结系数](../experiment/acos_coefficients.hpp)仍用于独立的拟合、精度和计时实验。

## 重放起点

固定使用 [PointCloudLibrary/pcl 上游提交 c4cd7d4b8](https://github.com/PointCloudLibrary/pcl/commit/c4cd7d4b8223559a8a33199184ed091ff8d4e3ed)。此提交尚无 `rvv_math.hpp` 和 `test_rvv_math.cpp`。从上游开始，工作台在构建副本中分两步恢复本题的测试环境。

1. [前置补丁](../baseline/upstream.patch)创建两个文件并登记到 common 和 test_common。它保留 atan2、exp、log 的实现和用例，作为本题 V1 所需的上下文。
2. `patch/v1/` 只添加反余弦、锐角的实现和用例。acos 和 atan2 分别从空的上游副本开始，各自完成后生成相同的数学头和原生测试源。不要在同一源码副本里叠加两个主题的前置补丁。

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
make verify-pcl TOPIC=common/rvv-math/acos TOPIC_VERSION=v1 PCL_SOURCE="$base"
```

预期执行本题三项原生测试。日志中的 `prepare-pcl-overlay.log` 记录补丁顺序。查看 `build/topic/common/rvv-math/acos/v1/pcl-overlay/` 中的数学头、测试源和两份 CMake 清单。Make 直接编译测试源，不会在原始源码目录内创建文件或重建安装。

## 复现最初的文件创建

如需检查 CMake 登记或在独立源码目录中构建完整的 `test_common`，在刚导出的空白上游副本中依次应用下列补丁。第一步建立本题的输入，第二步加入本题实现。这是重建当前数学文件所需的最小源码范围，不包含其他模块的优化。只运行上述 Make 命令时可跳过本节。

```bash
git -C "$base" init -q
```

```bash
git -C "$base" apply --check --whitespace=error-all "$PWD"/topic/common/rvv-math/acos/baseline/upstream.patch
```

```bash
git -C "$base" apply --whitespace=error-all "$PWD"/topic/common/rvv-math/acos/baseline/upstream.patch
```

```bash
git -C "$base" apply --check --whitespace=error-all "$PWD"/topic/common/rvv-math/acos/patch/v1/*.patch
```

```bash
git -C "$base" apply --whitespace=error-all "$PWD"/topic/common/rvv-math/acos/patch/v1/*.patch
```

```bash
make verify-pcl TOPIC=common/rvv-math/acos TOPIC_VERSION=pcl PCL_SOURCE="$base"
```

预期仍通过三项。这里使用 `pcl` 直验刚生成的文件，不再撤下补丁。注册目标的构建与安装另见 [PCL 编译说明](../../../../../doc/env/pcl/compilation.md)。[前置补丁说明](../../../../../doc/mirror/topic/common/rvv-math/acos/baseline/upstream.patch.md)
