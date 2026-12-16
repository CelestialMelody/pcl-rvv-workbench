# 已知刚体矩阵测试

在三个代表点型组合中调用同一个公开整云重载。每个组合使用 2,053 对已知小转角和平移的点[^source]。

```cpp
estimate.estimateRigidTransformation(source, target, matrix);
ASSERT_TRUE(matrix.allFinite());
const float error = (matrix - lls_test::expected_matrix()).cwiseAbs().maxCoeff();
```

预期矩阵由构造点对时的转角及位移得到。测试判定最大项误差及矩阵末行。[复跑入口](../../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/test-command.md#刚体变换矩阵)

## 参考资料

[^source]: [原文件](../../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/test/src/case/test_public_matrix.cpp)
