# 给定角度的计数性能驱动

本入口服务 `count-precomputed-angle` 和 `count-precomputed-angle-ordered`。输入用 `PointXYZ/Normal` 生成，构造时用普通角度公式写入与点下标一致的 `angles` 数组。`normal_plane_count_precomputed_angle()` 只计时坐标、曲率和给定角度的读取，以及点距、加权、阈值比较和计数。[源文件](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/perf/src/bench_precomputed_angle.cpp) · [采样与复算](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/doc/run-command.md#预计算角度的对照)

```cpp
const auto angle = __riscv_vluxei32_v_f32m2(
    angles.data(), pcl::rvv::byte_offsets_u32m2<float>(index, vl), vl);
```

稀疏输入最多有 `2 * max_indices` 条原记录。三个编译期断言分别用点、法线和角度的记录大小检查 U32 范围。RVV 用当前的点索引按 `sizeof(float)` 换算角度偏移。同一个索引也访问点坐标与曲率。`XYZFields<pcl::PointXYZ>` 提供三个注册偏移，`pcl::rvv_load::indexed_load3_f32m2` 按完整计数所用的布局规则读取 XYZ。普通循环用相同的单精度公式，允许编译器优化。`perf-check` 的 17 项输入先全部在阈值外，再依次调低首项角度和尾项角度权重，预期得到 0、1、2 个内点。[公共加载实现](../../../../../common/rvv-point-kernel/patch/v1/rvv_point_load.hpp.patch.md) · [共享输入和样本检查](../include/bench_normal_plane.hpp.md)
