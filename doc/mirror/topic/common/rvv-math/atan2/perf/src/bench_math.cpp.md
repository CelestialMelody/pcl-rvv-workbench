# 一条计时记录

[原文件](../../../../../../../../topic/common/rvv-math/atan2/perf/src/bench_math.cpp) · [运行入口](../../../../../../../../topic/common/rvv-math/atan2/doc/run-command.md)

每次调用以两列固定种子奇整数为输入，输出弧度列。measure 在预热前与计时后逐点核对同序标量位模式和双精度误差。JSON 中的 checksum 由计时后输出生成。

```text
  const auto elapsed = timer.elapsed_ns(iterations, invoke);
```

## 三方法对照

候选标识 rvv-register 通过 select_operation 选择 atan2_register，独立数组仍通过 operation 选择。两者共享同序标量参考。把每 16 对的第一个 y 置为正无穷，x 保持原值。目标角仍是有限值。 [执行 atan2-register 或 atan2-mixed](../../../../../../../../topic/common/rvv-math/atan2/doc/run-command.md#对照数组和寄存器)。
