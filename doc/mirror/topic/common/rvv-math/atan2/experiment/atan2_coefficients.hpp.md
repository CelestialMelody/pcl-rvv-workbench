# 冻结常量

[原文件](../../../../../../../topic/common/rvv-math/atan2/experiment/atan2_coefficients.hpp) · [运行入口](../../../../../../../topic/common/rvv-math/atan2/doc/run-command.md)

两个 17 次核共享九项表。由低幂向高幂存放，一次项固定为 1。make fit 重新计算每个 float 的位模式，发现差异即失败。

```text
inline constexpr float interpolated[] = {
```
