# 目标硬件计时器

## 检查目标环境

- 目标性能程序在准备数据和预热前构造 `workbench::perf::HardwareTimer`。构造函数拒绝设置了 `PCL_WORKBENCH_QEMU` 的环境，要求 `/proc/cpuinfo` 提供可辨认的 RISC-V ISA（指令集架构），并检查 CPU 或设备树是否标为 QEMU（指令集模拟器）。检查失败会抛出运行错误[^timer]<sup>,</sup>[^shared-build]。
- 在[目标板卡运行测量](../../../../../../topic/common/rvv-point-kernel/doc/run-command.md#新建实板采集)前核对设备型号和目标环境。主题用例在 QEMU 上执行正确性检查时走 `--check`[^board-test-policy]<sup>,</sup>[^timer]。

## 测量重复操作

- `HardwareTimer::elapsed_ns()` 用 `std::chrono::steady_clock`（单调时钟）夹住重复执行的操作。以下是成员函数内的计时区间[^timer]。

```cpp
    const auto start = std::chrono::steady_clock::now();
    for (std::size_t i = 0; i < iterations; ++i)
      operation();
    const auto end = std::chrono::steady_clock::now();
    return std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
```

- 例如调用 `elapsed_ns(128, operation)`，返回 128 次操作的总纳秒数。调用方负责预热、结果校验、样本写出及每点耗时换算。跨步加载程序在计时前准备数据，计时后才计算校验值[^stride-test]<sup>,</sup>[^sample-output]。

## 参考资料

[^timer]: [硬件检查与 C++ 单调时钟计时](../../../../../../util/lib/cpp/perf/timer.hpp)
[^shared-build]: [验证规则对 QEMU 环境的设置](../../../../mk/topic.mk.md#验证程序)
[^board-test-policy]: [性能测量与接入准则](../../../../../../.agents/skills/pcl-workbench-validation/SKILL.md#性能测量与测试接入)
[^stride-test]: [跨步 xyz 加载的测试、样本与计时范围](../../../../../topic/common/rvv-point-kernel/tutorial.md#从样本到图)
[^sample-output]: [逐行样本的计时字段与统计单位](../../../../../output/perf.md)
