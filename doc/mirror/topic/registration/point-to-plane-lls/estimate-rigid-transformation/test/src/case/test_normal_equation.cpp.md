# 正规方程累加测试

用每对点的双精度行向量求外积。64、65、131 和 8,195 对各排除两个含非有限值的点对，分别覆盖整块、短尾和多块[^source]。

```cpp
const auto rhs = n.dot(q - p);
reference.ata += row * row.transpose();
reference.atb += row * rhs;
```

将独立参考和向量侧的 21 个矩阵系数及 6 个右端值逐项比较。以每项绝对贡献总量与 1 的较大者作分母，近零系数也可用同一误差上限检验。[复跑入口](../../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/test-command.md#正规方程累加)

## 参考资料

[^source]: [原文件](../../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/test/src/case/test_normal_equation.cpp)
