# 验证指数数组与相邻值

[原文件](../../../../../../../../../topic/common/rvv-math/exp/test/src/case/test_exp.cpp) · [运行步骤](../../../../../../../../../topic/common/rvv-math/exp/doc/test-command.md)

从 −0x1.ffff74p−3 的前一个数起逐步向正无穷走。Adjacent 核对历史首对逆序及最后加一的非递减性。Reduction 保护 −127 重构，TailAndFallback 查越界与两端哨兵，Holdout 核对随机输入，FrozenValues 按独立舍入值和位表检查。

```cpp
  const float b = -0x1.ffff74p-3f;
  float a = std::nextafter(b, -INFINITY);
  for (int i = 0; i < 32768; ++i) {
    x.push_back(a);
    a = std::nextafter(a, INFINITY);
  }
```

`verify-patch` 定义 `WORKBENCH_CHECK_EXP_PATCH`。每个用例先算独立数组，再用相同的输入调用补丁头，对非 NaN 输出逐位比较。部分向量后面的哨兵应仍为 −1。普通 `verify` 不包含生成头。

## 三方法对照

补丁构建另有 FloatingEnvironment 单项。它在独立的浮点环境中依次执行三种调用，清除前一次的标志并立即读回本次标志。输出值仍有断言，标志供诊断。 [执行 exp-register 或 exp-mixed](../../../../../../../../../topic/common/rvv-math/exp/doc/run-command.md#对照数组和寄存器)。
