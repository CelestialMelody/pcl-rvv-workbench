# 方法身份

[原文件](../../../../../../../../topic/common/rvv-math/atan2/perf/util/methods.py) · [运行入口](../../../../../../../../topic/common/rvv-math/atan2/doc/run-command.md)

workflow.py 依次轮换字典中的五个方法。inspect_binary.py 用符号后缀定位拆链核并要求八次融合。

```text
    'rvv-split': ('split', 8),
```

## 三方法对照

methods_for 为两种对照返回普通、Split-17 和 rvv-register。reference_for 选择 Split-17，不改变通用基线。 [执行 atan2-register 或 atan2-mixed](../../../../../../../../topic/common/rvv-math/atan2/doc/run-command.md#对照数组和寄存器)。
