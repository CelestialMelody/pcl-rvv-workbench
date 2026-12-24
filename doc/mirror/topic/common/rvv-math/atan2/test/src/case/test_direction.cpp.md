# 方向回归

[原文件](../../../../../../../../../topic/common/rvv-math/atan2/test/src/case/test_direction.cpp) · [运行入口](../../../../../../../../../topic/common/rvv-math/atan2/doc/test-command.md)

Branch 把 (1,1) 与同比缩小的 (1e−30,1e−30) 放在相邻位置。安全方法应逐位相等，历史方法的第二项小于 1e−9。Range 交换分界两侧的数，Tails 用哨兵检查写回，Grid 对照双精度。筛选每组预期通过一项。

```text
    EXPECT_EQ(bits(r[0]), bits(r[1]));
```

`verify-patch` 的 RVV 模式在同一批输入上额外调用 `check_patch_batch`。例如 (2,−1) 应与数组 Split-17 同为约 2.034444 rad，非 NaN 结果要求逐位相同。输出末尾另放值为 98 的哨兵。

## 三方法对照

补丁构建另有 FloatingEnvironment 单项。它在独立的浮点环境中依次执行三种调用，清除前一次的标志并立即读回本次标志。输出值仍有断言，标志供诊断。 [执行 atan2-register 或 atan2-mixed](../../../../../../../../../topic/common/rvv-math/atan2/doc/run-command.md#对照数组和寄存器)。
