# 平面裁剪性能程序

`make perf-check` 在 QEMU 调用 `--check`，核对两种保留率的完整下标。实板采集器调用 `--measure`，程序输出一条 JSON 样本。[原文件](../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/perf/src/bench_clip.cpp)

## 计时区间

```cpp
const auto elapsed = timer.elapsed_ns(iterations, [&] {
  input.invoke();
  count_sum += input.clipped.size();
});
```

`invoke()` 清空输出逻辑长度并从公开接口裁剪。循环累计输出数量，点云构造、容量预留和下标比较都在区间外。`count_sum` 应等于单次保留数乘调用次数。[运行与核对](../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/run-command.md#核对性能程序)
