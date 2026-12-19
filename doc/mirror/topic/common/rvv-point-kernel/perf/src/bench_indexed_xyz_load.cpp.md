# 索引 xyz 加载性能程序

**输入、输出与比较**

- 三种方法接收同一份预生成的点字节偏移。载入的 x、y、z 按索引次序写到三个连续数组。下面是 `load_xyz_auto()` 的一个循环体[^source]。

```cpp
const auto& point = points[offsets[i] / sizeof(Point)];
x[i] = point.x;
y[i] = point.y;
z[i] = point.z;
```

- 若 `offsets[1]` 指向第 3 号点，三个输出数组的第 1 项都应取自该点。显式 RVV 的 `indexed_load3_fields_f32m2` 与 `indexed_load3_seg_f32m2` 共用相同偏移，结果用这一映射和首尾哨兵检查[^source]<sup>,</sup>[^data]。

- 共用入口在计时前准备数据并预热，执行完整遍历后校验结果。采样和不同方法的计时范围见性能程序总览[^runner]<sup>,</sup>[^guide]。

**正确性检查**

- 在工作台根目录执行以下命令。两种构建在 QEMU（指令集模拟器）中共检查三个方法，覆盖 0、1、16、37 点[^runner]。

```bash
make perf-check TOPIC=common/rvv-point-kernel \
  BENCH=indexed_xyz_load
```

**显式研究模式**

- 编译参数 `XYZ_INDEXED_POINT_TYPE`、`XYZ_INDEXED_POINT_BYTES`、`XYZ_INDEXED_ORDER` 选择七种内置点型中的一种，以及递增或固定种子乱序。加载热点采用实际点型的字段偏移，普通侧以实际记录大小换算点号。
- `check_study()` 逐个检查批长附近、所有主测和预定补测规模、重复点号以及有间隔的 XYZ 自动布局回退。研究程序的 `--indices POINTS` 导出小端 uint32 点号，`--indices-local POINTS` 导出局部换位点号。

## 参考资料

[^source]: [程序入口和三个可定位的测量函数](../../../../../../../topic/common/rvv-point-kernel/perf/src/bench_indexed_xyz_load.cpp)
[^data]: [点数据、索引与字段校验](../include/xyz_data.hpp.md)
[^runner]: [共用的检查与板卡计时入口](../include/xyz_bench.hpp.md)
[^guide]: [四项测量的方法、检查范围与采样入口](../../../../../../topic/common/rvv-point-kernel/tutorial.md#性能程序的三种方法)
