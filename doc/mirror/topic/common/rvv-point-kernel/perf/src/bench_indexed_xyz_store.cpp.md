# 索引 xyz 写回性能程序

**输入、输出与比较**

- 三个连续数组与唯一的点字节偏移表共同作为输入。输入的第 `i` 项写到 `offsets[i]` 指向的点。下面是 `store_xyz_auto()` 的循环体[^source]。

```cpp
auto& point = points[offsets[i] / sizeof(Point)];
point.x = x[i];
point.y = y[i];
point.z = z[i];
```

- 显式 RVV 从相同的输入数组和偏移表加载向量，再通过 `scatter_store3_fields_f32m2` 或 `scatter_store3_seg_f32m2` 写入。校验按偏移定位各个目标，检查 xyz、非目标字段和首尾边界[^source]<sup>,</sup>[^data]。

- 共用入口在计时前准备数据并预热，执行完整遍历后校验结果。采样和不同方法的计时范围见性能程序总览[^runner]<sup>,</sup>[^guide]。

**正确性检查**

- 在工作台根目录执行以下命令。两种构建在 QEMU（指令集模拟器）中共检查三个方法，覆盖 0、1、16、37 点[^runner]。

```bash
make perf-check TOPIC=common/rvv-point-kernel \
  BENCH=indexed_xyz_store
```

## 参考资料

[^source]: [程序入口和三个可定位的测量函数](../../../../../../../topic/common/rvv-point-kernel/perf/src/bench_indexed_xyz_store.cpp)
[^data]: [点数据、索引与字段校验](../include/xyz_data.hpp.md)
[^runner]: [共用的检查与板卡计时入口](../include/xyz_bench.hpp.md)
[^guide]: [四项测量的方法、检查范围与采样入口](../../../../../../topic/common/rvv-point-kernel/tutorial.md#性能程序的三种方法)
