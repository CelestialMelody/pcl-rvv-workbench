# 输入指纹和数组计时

[原文件](../../../../../../../../topic/common/rvv-math/exp/perf/src/bench_math.cpp) · [运行步骤](../../../../../../../../topic/common/rvv-math/exp/doc/run-command.md)

make perf-check 与实板使用同一驱动。固定整数流转换为 float，以位模式滚动计算输入和结果指纹。预热前与计时后各查一遍同序结果及双精度误差。每条 JSON 的 total_ns 只累计 iterations 次数组调用。

```cpp
  const auto invoke = [&] { fixture.invoke(run); };
  invoke();
  fixture.check(candidate);
  for (std::size_t i = 0; i < warmup; ++i)
    invoke();
  const auto elapsed = timer.elapsed_ns(iterations, invoke);
  const auto [error, checksum] = fixture.check(candidate);
```

## 三方法对照

候选标识 rvv-register 通过 select_operation 选择 exp_register，独立数组仍通过 operation 选择。两者共享同序标量参考。把每 16 项的第一项置为 88.5。输入越过 88，结果仍为有限单精度数。 [执行 exp-register 或 exp-mixed](../../../../../../../../topic/common/rvv-math/exp/doc/run-command.md#对照数组和寄存器)。
