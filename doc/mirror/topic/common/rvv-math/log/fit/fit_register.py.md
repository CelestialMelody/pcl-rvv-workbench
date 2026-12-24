# 重建寄存器多项式的八个单精度常量

[原文件](../../../../../../../topic/common/rvv-math/log/fit/fit_register.py) · [运行入口](../../../../../../../topic/common/rvv-math/log/doc/run-command.md#验证寄存器接入) · [补丁顺序](../../../../../../../topic/common/rvv-math/log/patch/README.md)

`make fit-register` 传入输出文件与运行编号。程序用 16,384 个非零点拟合 log1p 核心，零点和一阶项已固定。下式先减去展开式已知项，再按最终对数绝对值加权，放大系数修正量后求解。

```python
target = (y - u - basis @ start) / abs(y) * 2**26
```

将求得的修正量缩回、加回已知系数，再按降幂读取补丁中的八个广播常数。两组 binary32 位模式应从 3e0fa134 到 beffffeb 且逐项相同。另用错开的 500,000 个点检查冻结后的核心相对误差。该检查使用双精度求值，向量指令和指数还原还要用实际程序验证。
