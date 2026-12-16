# 从六条约束核对整云求解

该文件将沿三个法线方向的对称位置编为六条约束。每组把系数矩阵增加 $2I_6$，把右端最后一项增加 $1/2$。重复 11 组并插入一个含 NaN（非数）的点对，就能在覆盖跨块与短尾的同时保留可手算的解[^source]。

```cpp
EXPECT_EQ(equation.ata, coefficients);
EXPECT_EQ(equation.atb, rhs);
```

实际向量累加器须接受 66 对，并精确得到 $22I_6$ 及末项 $5.5$。再调用公开整云重载，核对输出沿 $z$ 轴平移 $1/4$。[单项复跑](../../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/test-command.md#六条独立约束) · [手算与源码](../../../../../../../../../doc/topic/registration/point-to-plane-lls/estimate-rigid-transformation/tutorial.md#六条约束如何得到矩阵)

## 参考资料

[^source]: [六条约束测试源文件](../../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/test/src/case/test_six_constraints.cpp)
