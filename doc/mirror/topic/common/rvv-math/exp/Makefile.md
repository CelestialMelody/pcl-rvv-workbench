# 选择单精度数组构建

[原文件](../../../../../../topic/common/rvv-math/exp/Makefile) · [运行步骤](../../../../../../topic/common/rvv-math/exp/doc/run-command.md)

根 Make 按主题读入。独立数组目标拒绝非空 `TOPIC_VERSION`。两模式共用 ISA 和浮点选项，只切换项目宏。默认 verify 启动普通和 RVV 各五项。fit 另用 FIT_PYTHON，不会在构建时触发。

```make
MATH_FLAGS := -fno-fast-math -ffp-contract=off
override MODE_FLAGS_compiler-auto-vec := -U__RVV10__ $(MATH_FLAGS)
override MODE_FLAGS_rvv := -D__RVV10__ $(MATH_FLAGS)
```

## 按验证目的选择输入

```make
PCL_CHECK := $(filter verify-patch verify-pcl verify-gaussian,$(MAKECMDGOALS))
```

三个验证入口各自单独运行，均只启用 RVV。`verify-patch` 在数组测试内增加逐位比较，`verify-pcl` 编译原生测试文件，`verify-gaussian` 编译独立的权重算例。`v1` 使用隔离副本。`verify-pcl` 和 `verify-gaussian` 默认直编 PCL 源码，显式指定 `TOPIC_VERSION=v1` 时重放。原生测试默认筛选 `RVVMath.Exp*`，防止现有反余弦和 atan2 用例掩盖缺失的指数测试。两份数学文件都缺失时按[固定上游重放](../../../../../../topic/common/rvv-math/exp/patch/README.md#从上游重放)生成。

## 更名后复核

日常入口使用 `TOPIC=common/rvv-math/exp`，标准库单精度符号仍为 `expf`。只有[读取更名前的批次](../../../../../../topic/common/rvv-math/exp/doc/run-command.md#读取更名前的批次)时指定旧 BENCH。工作流保留原始 topic 和 benchmark 校验，展示沿用现行配置，不允许用旧标识采集或发布。

## 三方法对照

根入口按 BENCH 选择任务，每种任务使用独立的程序、构建目录和最近批次指针。 [执行 exp-register 或 exp-mixed](../../../../../../topic/common/rvv-math/exp/doc/run-command.md#对照数组和寄存器)。
