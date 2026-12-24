# 重建九个系数并检查量化误差


[查看原文件](../../../../../../../topic/common/rvv-math/log/fit/fit.py) · [运行与核对](../../../../../../../topic/common/rvv-math/log/doc/run-command.md)

make fit 传入输出路径和运行编号。九个切比雪夫节点用于求八次余项，80 位十进制精度。把结果经 binary64 转成 binary32，与冻结表逐项核对，误差抽查及位模式写入 fit.json。

```
c = mp.chebyfit(residual, [-bound, bound], 9)
```

`bound` 是 1/3。参数 9 表示九个系数，P 的最高次幂是 8。零附近直接代入函数极限 −1/2，避开 0/0。把 P 乘以 u² 再加 u 才能与 log1p 做差。

`fit.json` 的 `generated` 与 `frozen` 应逐项一致。首项应为 `bdfe681b`，末项为 `bf000000`。`ideal_and_frozen_abs` 的两项都用高精度求值，第二项只改变系数精度。若两表相同而仍报错，再检查冻结表网格差是否超过 5×10⁻⁹。

[继续阅读 教程](../../../../../../topic/common/rvv-math/log/tutorial.md)
