# 性能程序的检查、计时与样本入口

**入口分工**

- 各测量程序将 ID、数据类型和方法表传给 `xyz_bench::run()`。在 QEMU（指令集模拟器）中用 `--check` 对 0、1、16、37 点运行每个方法并校验字段和边界[^source]<sup>,</sup>[^data]。
- 在目标硬件上，`--measure METHOD POINTS ITERATIONS [ROUND [WARMUP]]` 以指定方法生成一条样本。两项可选参数缺省均为 1，预热可取 0。启用显式 RVV 的程序还接受 `--vlen`，将硬件寄存器 `vlenb` 的字节值乘 8 后输出位数[^source]。

**计时范围**

- `measure()` 先建立输入和输出，完成指定遍数的预热。预热启用时先检查预热结果，再重置输出。下面摘录正式计时与结果检查[^source]。

```cpp
data.reset_output();
const auto elapsed = timer.elapsed_ns(iterations, [&] { data.run(method.kernel); });
if (!data.correct(method.name))
  return false;
```

- `iterations` 次完整遍历在同一个计时窗口内。校验通过且耗时为正时，程序输出一行含 `total_ns` 的 JSON。校验或运行错误返回 1，参数不合法返回 2。样本的字段和统计口径见结果说明[^source]<sup>,</sup>[^output]。

**研究输入的样本**

- 显式索引研究构建调用自己的规模与边界检查，并继续使用同一 `measure()`。当数据类型声明 `record_index_context` 时，计时结束并验证 XYZ 后追加点型、记录大小、对齐、XYZ 偏移、顺序、种子和原始点号摘要。

## 参考资料

[^source]: [共用程序入口、计时和样本输出](../../../../../../../topic/common/rvv-point-kernel/perf/include/xyz_bench.hpp)
[^data]: [点数据和独立校验](xyz_data.hpp.md)
[^output]: [原始样本字段和配对汇总](../../../../../../output/perf.md)
