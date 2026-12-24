# 相对误差的线性规划

[原文件](../../../../../../../topic/common/rvv-math/exp/fit/fit.py) · [运行步骤](../../../../../../../topic/common/rvv-math/exp/doc/run-command.md)

make fit 以输出文件和运行编号调用。r 的三至六次幂分别是一列，剩余目标放大一亿倍。两组不等式约束正负偏差。读回冻结表逐位比较，任何不同均在生成新报告前失败。

```python
    basis = np.column_stack([r**i for i in range(3, 7)])
    target = 1e8 * (np.expm1(r) - r - r*r*0.5)
    scale = np.exp(r)
    problem = np.vstack((np.c_[basis, -scale], np.c_[-basis, -scale]))
    result = linprog([0., 0., 0., 0., 1.], A_ub=problem, b_ub=np.r_[target, -target],
                     bounds=[(None, None)]*4 + [(0, None)], method="highs-ds",
                     options={"primal_feasibility_tolerance": 1e-9,
                              "dual_feasibility_tolerance": 1e-9})
```

`check_patch` 另从实现补丁新增行中读取 `q` 数组。它对应拟合多项式的二至六次项，所以比较范围从 `coeff[2]` 开始。三项约化常数对照实验头。任一位不同，`make fit` 须失败。成功时 `patch_q` 会随 `fit.json` 记录。
