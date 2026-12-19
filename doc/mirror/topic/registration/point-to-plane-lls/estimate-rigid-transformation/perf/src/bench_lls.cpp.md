# 最小二乘公开调用性能驱动

默认任务为三种整云点型组合生成已配对的椭球数据。索引任务用两片较大的云和预先准备的对应记录或索引列，调用选定公开重载写出一个矩阵。计时外先生成点云和已知平移，再校验矩阵并预热[^source]。

```cpp
const auto elapsed = timer.elapsed_ns(iterations, [&] { input.invoke(); });
const double error = std::max(first_error, input.check_result());
```

计时覆盖一整次公开调用内的配对转换、临时分配、读点、建行、双精度累加、求解和回退。板端每次输出一条 JSON 记录（结构化文本），记录总纳秒数和计时前后矩阵误差的最大值。QEMU 使用 --check。[复跑入口](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/run-command.md#检查性能程序)

## 索引输入

`Input` 按 `LLS_BENCHMARK` 选择对应表、源侧索引或双侧索引。`set_indices` 从两个不同的起始位置生成各自的顺序，局部打乱限制在 32 条记录内。随机顺序打乱整列。每 32 对复用一次源点号，对应表及双侧索引每 16 对复用一次目标点号。源侧索引的目标侧记录随点对位置向前读取。

椭球目标法线为单位向量，已知量为 `shift`。`near-degenerate` 负载把绕 x 旋转及 z 平移的约束列做成近似相关，检查完整重算的耗时。加 `-random` 还会在保持几何的同时独立打乱索引列。计时前生成输入并检查首次求解结果。样本的 `points` 仍是点对条数，`source_points`、`target_points` 是两云原始点数，`source_repeats`、`target_repeats` 是重复访问的点号数，`valid_pairs` 是该负载的全部有效点对数。

[配对负载与复跑](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/run-command.md#索引配对重载)

## 参考资料

[^source]: [原文件](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/perf/src/bench_lls.cpp)
