# 有效点过滤与配对测试

按参与运算的九个字段各污染一个不同下标，覆盖 64 点附近和云尾。第 0 对同时含两个不合格字段。法线为零的有限行仍计入有效点[^source]。

```cpp
source[0].x = nan;
source[7].y = -inf;
source[34].z = nan;
target[63].x = inf;
target[64].y = nan;
target[65].z = -inf;
```

131 对中须留下 122 对。普通和向量模式都调用公开接口，将矩阵与已知解比较。向量模式另断言实际累加器的计数。[复跑入口](../../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/test-command.md#有效点对)

## 参考资料

[^source]: [原文件](../../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/test/src/case/test_pair_filter.cpp)
