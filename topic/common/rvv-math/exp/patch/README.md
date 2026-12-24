# 单精度指数寄存器接口

只审阅现有 PCL 数学头上的改动时，按以下顺序看两份补丁。

1. [寄存器实现](v1/rvv_math.hpp.patch)向 `common/include/pcl/common/impl/rvv_math.hpp` 增加 `pcl::exp_RVV_f32m2(x, vl)`。保留已有 acos、锐角和 atan2 函数。
2. [三个原生测试](v1/test_rvv_math.cpp.patch)向 `test/common/test_rvv_math.cpp` 追加 `RVVMath.Exp*`。原 `test_common` 目标已包含该文件，原 common 安装规则已包含该头。

两份补丁构成 `v1`，即本主题已接入的六次寄存器实现。历史七次截断只在数组实验中作为 `rvv-clamp` 保留，域外语义不满足候选要求。它们只在 `__RVV10__` 下增加行为。普通 PCL 调用方未切换。[验证命令](../doc/run-command.md#验证寄存器接口)只操作隔离构建目录。

## 接口与选择

`x`、返回值均为 `vfloat32m2_t`，`vl` 为调用方按 e32m2 选出的有效长度。要求最近舍入、平局取偶。域内采用六次相对误差拟合与最后加一的顺序。它在相邻值扫描中未见逆序，代价是比六次分组多一些末位偏差。[数组对照和数值限制](../../../../../doc/topic/common/rvv-math/exp/report.md)

绝对值超过 88、无穷及 NaN 通道先用零参与计算，再从原向量取出，逐项调用 `std::exp(float)` 覆盖返回值。仅检查 NaN 类别。分支提示使用 GCC 和 Clang 支持的 `__builtin_expect`。不承诺正确舍入、全域单调、浮点标志、errno 或 NaN 载荷。异常项密集时须评估标量回退成本。详见[源码带读](../../../../../doc/topic/common/rvv-math/exp/tutorial.md#5-逐条读寄存器函数)。

## 两个函数如何一起重放

当前 PCL 的数学头和测试源已经包含 exp 与 log。日常验证直接从工作台根运行以下命令，无需在源码仓再次应用补丁。

```bash
make verify-pcl TOPIC=common/rvv-math/exp TEST_FILTER='RVVMath.*'
make verify-pcl TOPIC=common/rvv-math/log
```

第一条应见 12 项。第二条分两组，先运行 3 项 Log，再运行其余 9 项。原有 `test_common` 已登记共享测试源，公共头也已列入安装清单。

若从下文固定上游重建四个入口，只应用**一份**前置补丁，得到含反余弦、锐角与 atan2 的共同起点。然后各应用一次 exp 和 log 的 v1 增量。下面在 Bash 中从工作台根运行，要求本地已有上游对象。

```bash
src=$(realpath "${PCL_SOURCE:-../pcl-repos/pcl}")
base=$(mktemp -d)
math="$PWD/topic/common/rvv-math"
git -C "$src" archive c4cd7d4b8223559a8a33199184ed091ff8d4e3ed common test/common test/include 2d | tar -C "$base" -xf -
git -C "$base" init -q
git -C "$base" apply --whitespace=error-all "$math/exp/baseline/upstream.patch"
for name in exp log; do
  git -C "$base" apply --check --whitespace=error-all "$math/$name/patch/v1/"*.patch
  git -C "$base" apply --whitespace=error-all "$math/$name/patch/v1/"*.patch
done
make verify-pcl TOPIC=common/rvv-math/exp PCL_SOURCE="$base" TEST_FILTER='RVVMath.*'
```

两组函数增量可以交换顺序。log 在 pcl 命名空间开头插入，exp 在 atan2 与 acos 之间插入，保留原锐角助手的文件末尾上下文。两个测试组也选择了不同位置。撤下一项只需在副本中反向应用对应的两份 v1 文件，不能反向删除整个共享文件。下文的单主题历史重放只还原本题与角度函数，不能把两份前置补丁叠加。

## 从上游重放

固定起点为 [PointCloudLibrary/pcl 的 c4cd7d4b8](https://github.com/PointCloudLibrary/pcl/commit/c4cd7d4b8223559a8a33199184ed091ff8d4e3ed)。从工作台根运行，`PCL_SOURCE` 指向含该对象的本地 PCL 仓库。导出到空目录，不切换分支。

```bash
base=$(mktemp -d)
```

```bash
git -C "$PCL_SOURCE" archive c4cd7d4b8223559a8a33199184ed091ff8d4e3ed | tar -x -C "$base"
```

```bash
make verify-pcl TOPIC=common/rvv-math/exp TOPIC_VERSION=v1 PCL_SOURCE="$base" TEST_FILTER='RVVMath.*'
```

预期九项通过。两个数学文件都缺失时，先由[历史前置增量](../baseline/upstream.patch)恢复数学头、测试和两处 CMake 登记，再应用本题的两份局部补丁。该增量仅供固定上游重放，不能用于当前已含数学头的评审起点，也不能串接其他主题的前置补丁。

[前置增量说明](../../../../../doc/mirror/topic/common/rvv-math/exp/baseline/upstream.patch.md) · [实现说明](../../../../../doc/mirror/topic/common/rvv-math/exp/patch/v1/rvv_math.hpp.patch.md) · [测试说明](../../../../../doc/mirror/topic/common/rvv-math/exp/patch/v1/test_rvv_math.cpp.patch.md)

两个文件已存在时，工具按局部上下文正向应用。遇到本题完整候选时先在副本中撤销再重放。旧输入和候选都不匹配即拒绝。由 `prepare-pcl-overlay.log` 查看顺序。只需直接检查已经含本题的源码时选 `verify-pcl TOPIC_VERSION=pcl`。

## 测量寄存器接口

常规算法主批保留原数组实现。要比较寄存器版和数组版，使用[同轮对照](../doc/run-command.md#对照数组和寄存器)。直接包含所选 PCL 源码树中的 `common/include/pcl/common/impl/rvv_math.hpp`，要求已有 exp 助手。 [单项检查](../doc/test-command.md#分开观察返回值和浮点标志)单独观察浮点标志。
