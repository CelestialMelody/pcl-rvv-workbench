# 平面裁剪性能程序

`make perf-check` 在 QEMU 调用 `--check`，核对整云和显式子集的完整下标。实板采集器调用 `--measure`，程序输出一条 JSON 样本。[原文件](../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/perf/src/bench_clip.cpp)

## 计时区间

```cpp
const auto elapsed = timer.elapsed_ns(iterations, [&] {
  input.invoke();
  count_sum += input.clipped.size() - prefix_size;
});
```

`invoke()` 恢复输出逻辑长度及前缀，再从公开接口裁剪。整云前缀为空，子集前缀为 `{7, 1, 64}`。循环累计追加数量，点云和索引构造、容量预留与完整下标比较都在区间外。`count_sum` 应等于单次追加数乘调用次数。[运行与核对](../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/run-command.md#核对性能程序)

## 子集索引生成

`subset_index` 在同一 1,048,576 点的云上生成连续区间、步长为 4 的点号、确定性置换或重复前半段置换的列表。两个奇数乘法和异或右移在 20 位域内都是双射，因此置换的前 n 项无重复，重复任务显式重访同一批点号。根据 `level_at` 得到每项的预期去留，并按输入顺序追加预期下标。普通两侧采样沿用 `compiler-auto-vec` 与 `rvv` 标签。三份独立程序的本机比较可定义 `PLANE_CLIP_RVV_METHOD`，让 RVV 样本标签与对应程序一致，普通程序的对照标签可用 `PLANE_CLIP_AUTO_METHOD` 设置。子集样本额外记录 `cloud_points`、`visited`、`prefix_size` 与 `capacity`。[子集任务](../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/run-command.md#子集访问负载)
