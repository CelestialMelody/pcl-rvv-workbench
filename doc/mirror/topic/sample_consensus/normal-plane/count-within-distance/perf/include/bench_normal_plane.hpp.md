# 性能输入、计时和样本检查

`CountInput` 为公开计数及给定角度的性能程序生成同一批点、法线与模型参数。对 `N=17`，连续任务依次访问记录 0 到 16。其余任务的两份云各有 34 项，使用 1 到 33 的奇数索引。隔项递增保留次序，乱序任务用固定种子重排除末项外的索引。正常输入预期计 9 项，末项 NaN 任务预期计 8 项。[共享输入和计时源码](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/perf/include/bench_normal_plane.hpp) · [运行命令](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/doc/run-command.md#验证性能程序)

```cpp
std::size_t counted = 0;
const auto elapsed = timer.elapsed_ns(iterations, [&] { counted += input.invoke(); });
if (elapsed <= 0 || counted != input.expected * iterations || input.invoke() != input.expected)
  throw std::runtime_error("invalid elapsed time or timed inlier count");
```

`measure` 在计时前生成输入、检查普通参照并预热。每轮只计入调用和返回值累加。以 17 个正常索引和 32 次为例，`inliers` 应为 9，`count_sum` 应为 288。输出供板卡工作流再次核对。[板卡工作流说明](../util/workflow.py.md)

有限点法线在 `CountInput` 的构造过程中单位化。`perf-check` 核对入选法线的长度平方，并用 `nan-tail` 单独测量末项非有限时的处理。
