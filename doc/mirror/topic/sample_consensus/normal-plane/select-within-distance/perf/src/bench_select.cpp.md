# 选点输入、计时与核对

`Input` 生成倾斜平面附近的点和单位法线。`select` 的奇数索引使用更大的离面高度，`select-dense` 把这些点移回近平面带。`getDistancesToModel()` 给出普通公式的参考残差，程序用输入构造单独确定索引预期。计时前建立缓冲区并验证完整结果，计时后再次逐项核对。

```cpp
const auto elapsed = timer.elapsed_ns(iterations, [&] {
  input.invoke();
  selected += input.inliers.size();
});
```

输出每条样本的整段纳秒、实际内点数和历次内点数之和。

[原文件](../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/perf/src/bench_select.cpp) · [运行命令](../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/doc/run-command.md) · [样本格式](../../../../../../../output/perf.md) · [实测结论](../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/report.md)
