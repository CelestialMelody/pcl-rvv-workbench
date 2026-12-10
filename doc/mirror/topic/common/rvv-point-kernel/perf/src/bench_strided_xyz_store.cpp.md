# 跨步 xyz 写回性能程序

**输入、输出与比较**

- 三个连续浮点数组分别提供 x、y、z。输入数组的第 `i` 项写入 `PointXYZI` 数组的第 `i` 号点。显式 RVV 在 `write_xyz()` 先做三次相同的连续向量加载[^source]。

```cpp
const auto vx = __riscv_vle32_v_f32m2(x + i, vl);
const auto vy = __riscv_vle32_v_f32m2(y + i, vl);
const auto vz = __riscv_vle32_v_f32m2(z + i, vl);
```

- 取得向量后，两个方法分别用逐字段和三字段段存储写回，以点大小为跨步。校验逐点核对 xyz、强度、齐次坐标和目标数组的首尾哨兵[^source]<sup>,</sup>[^data]。

- 共用入口在计时前准备数据并预热，执行完整遍历后校验结果。采样和不同方法的计时范围见性能程序总览[^runner]<sup>,</sup>[^guide]。

**正确性检查**

- 在工作台根目录执行以下命令。两种构建在 QEMU（指令集模拟器）中共检查三个方法，覆盖 0、1、16、37 点[^runner]。

```bash
make perf-check TOPIC=common/rvv-point-kernel \
  BENCH=strided_xyz_store
```

## 参考资料

[^source]: [程序入口和三个可定位的测量函数](../../../../../../../topic/common/rvv-point-kernel/perf/src/bench_strided_xyz_store.cpp)
[^data]: [点数据、索引与字段校验](../include/xyz_data.hpp.md)
[^runner]: [共用的检查与板卡计时入口](../include/xyz_bench.hpp.md)
[^guide]: [四项测量的方法、检查范围与采样入口](../../../../../../topic/common/rvv-point-kernel/tutorial.md#性能程序的三种方法)
