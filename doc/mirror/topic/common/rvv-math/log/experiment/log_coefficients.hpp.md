# 按降幂读取三个常量组


[查看原文件](../../../../../../../topic/common/rvv-math/log/experiment/log_coefficients.hpp) · [运行与核对](../../../../../../../topic/common/rvv-math/log/doc/run-command.md)

两个驱动编译 log.cpp 时读取此表。十六进制首项乘以 u 的八次方，外面还有 u²。fit 重算 center，legacy 仅固定历史降幂值。改动一位后 fit 应拒绝。

```
-0x1.fcd036p-4f, 0x1.1990bcp-3f,  -0x1.f75896p-4f,
```

`legacy[0..7]` 给出从七次项到常数项的历史系数。`center[0..8]` 从八次项排到常数项，求的是余项 P。代入 u=0，前一张表直接输出最后一项，后一张表在外面还有 u 与 u²，最终核心正好是零。

`hi` 和 `lo` 合在一起近似 ln 2，分别乘以指数 k。位置不能任意调换，单精度的中间舍入顺序会影响结果。拟合脚本只验证 center，历史表与指数常量由实现和回归样本另行核对。

[继续阅读 fit/fit.py](../fit/fit.py.md)
