# 角度数组的性能程序

- `MATH_BENCH_ACUTE` 控制使用一列 acos 输入或六列向量坐标。相同规模和固定种子产生相同输入指纹，各方法选择在计时外。
- `Fixture` 在计时前构建参考并验证输出。 `measure` 调用共享硬件计时器，计时后再次检查位型、误差和结果指纹。
- `--check` 用于 QEMU 校验，`--vlen` 供板卡部署后探测，`--measure METHOD N ITERATIONS ROUND WARMUP` 为板端采样协议。日常从主题 Make 入口运行。

[原文件](../../../../../../../../topic/common/rvv-math/acos/perf/src/bench_math.cpp) · [源码教程](../../../../../../../topic/common/rvv-math/acos/tutorial.md) · [运行命令](../../../../../../../../topic/common/rvv-math/acos/doc/run-command.md) · [文件索引](../../README.md)
