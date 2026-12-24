# 方法名、函数指针与数值检查的分工


[查看原文件](../../../../../../../topic/common/rvv-math/log/experiment/log.hpp) · [运行与核对](../../../../../../../topic/common/rvv-math/log/doc/run-command.md)

运行驱动按表选择方法。Split-10 的 8e-6 是正正规计时列的绝对误差保护，逐项另核对同序标量。接口要求 n 个连续 float，输入输出不重叠。

```
{Method::split, "rvv-split", 8e-6}};
```

以 `rvv-split` 为例，程序用它从样本协议找到 `Method::split`，然后由 `operation` 取得函数指针。`bits` 和 `value` 用 memcpy 在 float 与无符号整数之间原样传位。例如 `value(0x3f800000)` 表示 1.0，若换成数值强制转换就会得到约十亿。

表中的绝对差限制只挡住明显异常。接近 1 时，旧方法的错号也可以落在这个绝对差内。因此还要运行过零、特殊标志与单调性用例。

[继续阅读 test/src/case/test_order.cpp](../test/src/case/test_order.cpp.md)
