# 单精度自然对数的寄存器接口

[运行与复核](../doc/run-command.md#验证寄存器接入) · [逐通道算例](../../../../../doc/topic/common/rvv-math/log/tutorial.md#寄存器助手怎样处理同一批中的例外)

`patch/v1` 是这项接口的已接入版本的重放补丁。它在 PCL 的 `__RVV10__` 分支提供 `pcl::log_RVV_f32m2(x, vl)`。独立数组实验的主方法仍叫 Split-10，执行 `make verify` 或 `make board-benchmark` 不会选中这份补丁。

## 对已有数学头的增量

先在隔离源码副本确认已有 `atan2_RVV_f32m2`、`acos_RVV_f32m2` 和锐角助手，且数学头与原生测试源已在 CMake 中登记。

1. [实现增量](v1/rvv_math.hpp.patch)在 `common/include/pcl/common/impl/rvv_math.hpp` 的 pcl 命名空间开头、detail 之前增加一个内联函数。它不依赖工作台头或运行时系数文件。
2. [测试增量](v1/test_rvv_math.cpp.patch)在 `test/common/test_rvv_math.cpp` 增加三项 `RVVMath.Log*` 用例。复用现有数学测试的包含路径与构建登记。无需改调用方。

调用者按 e32m2 设置有效长度 vl，并负责加载和存储。采用最近偶数舍入。九次方案保留精确零点，次正规操作仅在相应位置执行。零返回负无穷并置除零，负数返回安静 NaN 并置无效操作，正无穷保留，信号 NaN 安静化。未规定 NaN 载荷、errno、所有输入的不精确标志或其他舍入模式。不作为保证正确舍入的 libm 替代品。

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

## 固定上游重放

从 [PointCloudLibrary/pcl 的固定提交](https://github.com/PointCloudLibrary/pcl/commit/c4cd7d4b8223559a8a33199184ed091ff8d4e3ed) 开始，两份共享文件均不存在。此时工作台先在构建目录应用[前置增量](../baseline/upstream.patch)，创建含原有数学助手和六项用例的两个文件，并恢复所需的两处 CMake 登记。随后应用上述实现和测试增量。该前置增量只服务于这次寄存器历史重放，不能与 acos 或 atan2 的前置增量串接。

在工作台根目录执行以下 Bash 命令，要求本地源码仓已含指定上游对象。

```bash
src=$(realpath "${PCL_SOURCE:-../pcl-repos/pcl}")
upstream=c4cd7d4b8223559a8a33199184ed091ff8d4e3ed
tree=$(mktemp -d)
git -C "$src" archive "$upstream" common test/common test/include | tar -C "$tree" -xf -
make -j1 verify-patch TOPIC=common/rvv-math/log TOPIC_VERSION=v1 PCL_SOURCE="$tree"
```

此步骤使用选定安装的生成配置头和依赖，直接交叉编译测试源，不执行整库安装。已有两文件时跳过前置增量。与候选完全匹配的已接入版本可以在构建副本里先反向再正向重放。若只具备一部分上下文或遇到冲突，应先查 `prepare-pcl-overlay.log`。直接验证已接入的独立源码副本用 `make verify-pcl`。

[前置文件说明](../../../../../doc/mirror/topic/common/rvv-math/log/baseline/upstream.patch.md) · [实现说明](../../../../../doc/mirror/topic/common/rvv-math/log/patch/v1/rvv_math.hpp.patch.md) · [原生测试说明](../../../../../doc/mirror/topic/common/rvv-math/log/patch/v1/test_rvv_math.cpp.patch.md)
