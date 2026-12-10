# 点字段测试的共享输入

**点数组**

- `makePoints(count)` 生成 `PointXYZI`，第 `i` 号点的 x、y、z 和强度为 `i`、`i + 0.25`、`i + 0.5`、`i + 0.75`。下面是赋值段[^source]。

```cpp
points[i].x = static_cast<float>(i);
points[i].y = static_cast<float>(i) + 0.25f;
points[i].z = static_cast<float>(i) + 0.5f;
points[i].intensity = static_cast<float>(i) + 0.75f;
```

- 例如第 3 号点的 x 为 3、y 为 3.25。测试比较这两个已知值时，可以发现字段互换或读错点。`makeNormalPoints(count)` 生成 `PointXYZINormal` 时也从点号起算，xyz 分别加 0.1、0.2、0.3，强度加 0.4，三个法线分量分别加 1.1、1.2、1.3，曲率加 1.4[^source]。

**向量通道**

- 运行用例通过头文件内联函数共享这些输入。开启 `__RVV10__` 后，`laneValues(base, vl)` 将 `base + lane` 组成的数组加载为输入向量。索引写回测试用相邻通道的不同值核对目标点映射[^source]<sup>,</sup>[^scatter]。
- `readVector(value, vl)` 用基础连续存储指令将活动通道写进长度为 `vl` 的标量数组。调用方再按字段原值或预期值逐项比较[^source]<sup>,</sup>[^tutorial]。

## 参考资料

[^source]: [点数据、通道输入和标量读回的实现](../../../../../../../topic/common/rvv-point-kernel/test/include/point_data.hpp)
[^scatter]: [三字段索引写回的逐通道断言](../src/case/test_indexed_store3.cpp.md)
[^tutorial]: [点数据与断言怎样用于主题测试](../../../../../../topic/common/rvv-point-kernel/tutorial.md)
