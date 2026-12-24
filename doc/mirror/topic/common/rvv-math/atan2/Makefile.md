# 双模式构建

[原文件](../../../../../../topic/common/rvv-math/atan2/Makefile) · [运行入口](../../../../../../topic/common/rvv-math/atan2/doc/run-command.md)

根 Make 选择主题后，verify 和 perf-build 共用同一源文件。项目宏只在 rvv 打开。TEST_FILTER 选择单项时默认只执行 rvv。

```text
MATH_SOURCE := $(TOPIC_DIR)/experiment/atan2.cpp
```

单独运行 `verify-patch` 时，Make 通过 `mk/topic-version.mk` 选择 v1，使用独立的构建与日志目录。仅 RVV 测试编译时定义 `WORKBENCH_CHECK_ATAN2_PATCH`，把生成头所在目录放在查找路径首位。

[直接验证 PCL 源码](../../../../../../topic/common/rvv-math/atan2/doc/run-command.md#直接验证-pcl-源码)使用 `verify-pcl`。该目标只启用 rvv，直接编译 PCL 的 `test/common/test_rvv_math.cpp`，默认筛选 `RVVMath.Atan2*`。编译依赖应指向所选 PCL 源码中的数学头。构建与日志单独放在 pcl 子目录。

[重放实现和原生测试](../../../../../../topic/common/rvv-math/atan2/doc/run-command.md#重放实现和原生测试)时，`verify-pcl TOPIC_VERSION=v1` 选择 `pcl-overlay/` 下的头文件与测试源。原生驱动名为 `test_pcl_atan2`，与同一版本的数组驱动 `test_rvv_math` 分开。`verify-patch` 仅选择数学头补丁。

从[上游起点](baseline/upstream.patch.md)运行 `verify-pcl TOPIC_VERSION=v1` 时，两个共享文件都缺失，Make 先加入前置补丁并把两份 CMake 清单列入构建副本。已有两个文件时只处理本题增量。`TOPIC_VERSION=pcl` 始终直接读取所选源码。

## 三方法对照

根入口按 BENCH 选择任务，每种任务使用独立的程序、构建目录和最近批次指针。 [执行 atan2-register 或 atan2-mixed](../../../../../../topic/common/rvv-math/atan2/doc/run-command.md#对照数组和寄存器)。
