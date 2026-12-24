# 从数组入口找到真正执行的求值链


[查看原文件](../../../../../../../topic/common/rvv-math/log/experiment/log.cpp) · [运行与核对](../../../../../../../topic/common/rvv-math/log/doc/run-command.md)

测试和计时均通过 operation 取函数。batch 在加载后按位模式检查整批，遇到负值时逐项交给 scalar，正项仍走同序近似。所有输入均为正正规数时，拆链方法分别计算奇次和偶次部分，最后加回指数贡献并写回。

```
if (__riscv_vfirst_m_b16(bad, l) >= 0) {
```

从 `operation(Method::split)` 进入 `log_split`，找到 `batch<M::split>`。如果输入为 3，向量路径得到指数 2 和约化变量 −0.25，先求 ln(0.75)，再加回两倍 ln 2。若旁边出现零，本批改用 `scalar`。3 仍采用拆链顺序，零由标准库处理。这样用同一输入在整批和尾批上比较，就能检查分流有没有意外改变其他位置。

`old_log` 和 `old_core` 仅供历史诊断。查 1 处的偏差时看 `legacy[7]`，查最大有限值多出的溢出时看 `x_scaled` 的无条件乘法。

[继续阅读 教程](../../../../../../topic/common/rvv-math/log/tutorial.md)
