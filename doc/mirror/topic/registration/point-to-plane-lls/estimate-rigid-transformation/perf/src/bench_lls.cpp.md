# 整云最小二乘性能驱动

为三种点型组合生成已配对的椭球数据，公开整云调用写出一个矩阵。计时外先生成点云和已知平移，再校验矩阵并预热[^source]。

```cpp
const auto elapsed = timer.elapsed_ns(iterations, [&] { input.invoke(); });
const double error = std::max(first_error, input.check_result());
```

计时覆盖一整次公开调用及求解。板端每次输出一条 JSON 记录（结构化文本），记录总纳秒数和计时前后矩阵误差的最大值。QEMU 使用 --check。[复跑入口](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/run-command.md#检查性能程序)

## 参考资料

[^source]: [原文件](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/perf/src/bench_lls.cpp)
