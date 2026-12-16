# 公开入口分流测试

这个文件覆盖尺寸不等、64 点下限以及字段布局或输出类型无法走向量路径的输入。尺寸不等的矩阵以全部为 -7 的哨值开场[^source]。

```cpp
for (std::size_t count : {63u, 64u, 65u}) {
  SCOPED_TRACE(count);
  const auto [source, target] = lls_test::make_pairs(count);
```

三个规模都检验矩阵，候选模式同时查累加器是否接收该规模。带 double 坐标的自定义点和 double 输出用 129 点核对普通迭代器。[复跑入口](../../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/test-command.md#公开入口分流)

## 参考资料

[^source]: [原文件](../../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/test/src/case/test_dispatch.cpp)
