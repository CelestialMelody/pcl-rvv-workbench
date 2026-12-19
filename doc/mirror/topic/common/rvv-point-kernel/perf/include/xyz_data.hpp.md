# 性能程序的输入、索引与校验

**相同的输入**

- `LoadData` 生成 `PointXYZI` 和三个浮点输出数组。`StoreData` 生成三个浮点输入数组和目标点。默认类型的记录范围和相邻成员由编译期断言检查。指定点型的索引加载按实际记录大小调用 `make_byte_offsets`。默认两种数据类型在索引模式下使用 `make_offsets(count)` 产生点的字节偏移[^source]。
- 至少两点时，该函数在 48271 起向上找与点数互素的步长。以下是生成公式[^source]。

```cpp
std::size_t step = 48271;
while (std::gcd(step, count) != 1)
  ++step;
for (std::size_t i = 0; i < count; ++i)
  offsets[i] = static_cast<std::uint32_t>(((i * step) % count) * sizeof(Point));
```

- 例如四点时，步长对 4 的余数为 3，点号依次为 0、3、2、1。乘点大小得到字节偏移。每个目标恰好出现一次，索引写回的期望值可以直接从输入位置推到唯一目标[^source]<sup>,</sup>[^bench]。

**独立校验**

- 加载对三个输出数组逐项与源点成员比较，并核对首尾哨兵。存储按源数组和目标点号比较 xyz，同时检查所有输出位置的强度和齐次坐标，以及首尾点的 xyz 哨兵[^source]。
- `--check` 与实板样本的结果复核调用同一组校验。分配数组和生成索引在正式计时前完成[^runner]。

**显式点型研究构建**

- 索引加载可使用 `LoadData<true, PointT, Order>`。各内置点型按成员构造同样的 XYZ，并独立设置强度、颜色与法线字段。
- 递增和乱序点号由 [索引生成头](xyz_index_input.hpp.md) 生成。数据类型同时保留点号和各点型的字节偏移，按点号校验结果及偏移，并允许显式传入重复点号。两个输出保护值和每个坐标都要核对。

## 参考资料

[^source]: [点数据、互素偏移构造和结果核对](../../../../../../../topic/common/rvv-point-kernel/perf/include/xyz_data.hpp)
[^bench]: [四项性能测量的索引与输入输出](../../../../../../topic/common/rvv-point-kernel/tutorial.md#性能程序的三种方法)
[^runner]: [校验、预热与实际计时的执行范围](xyz_bench.hpp.md)
