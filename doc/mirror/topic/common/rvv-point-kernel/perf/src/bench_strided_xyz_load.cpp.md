# 跨步 xyz 加载性能程序

**输入、输出与比较**

- 从连续的 `PointXYZI` 读取 x、y、z，按原点顺序写入三个预分配数组。`load_xyz_auto` 使用普通 C++，显式 RVV 两侧分别调用逐字段或段加载[^source]。
- 下面是 `extract_xyz()` 中两种显式加载共同使用的写出。相同的 `vl` 确定每个数组本块写入的数量[^source]。

```cpp
__riscv_vse32_v_f32m2(x + i, vx, vl);
__riscv_vse32_v_f32m2(y + i, vy, vl);
__riscv_vse32_v_f32m2(z + i, vz, vl);
i += vl;
```

- 校验从原点的三个字段独立取值，并保护每个输出数组的首尾哨兵[^data]。

- 共用入口在计时前准备数据并预热，执行完整遍历后校验结果。采样和不同方法的计时范围见性能程序总览[^runner]<sup>,</sup>[^guide]。

**正确性检查**

- 在工作台根目录执行以下命令。两种构建在 QEMU（指令集模拟器）中共检查三个方法，覆盖 0、1、16、37 点[^runner]。

```bash
make perf-check TOPIC=common/rvv-point-kernel \
  BENCH=strided_xyz_load
```

## 参考资料

[^source]: [程序入口和三个可定位的测量函数](../../../../../../../topic/common/rvv-point-kernel/perf/src/bench_strided_xyz_load.cpp)
[^data]: [点数据、索引与字段校验](../include/xyz_data.hpp.md)
[^runner]: [共用的检查与板卡计时入口](../include/xyz_bench.hpp.md)
[^guide]: [四项测量的方法、检查范围与采样入口](../../../../../../topic/common/rvv-point-kernel/tutorial.md#性能程序的三种方法)
