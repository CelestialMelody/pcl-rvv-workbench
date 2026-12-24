# 定位计时区间和输入指纹


[查看原文件](../../../../../../../../topic/common/rvv-math/log/perf/src/bench_math.cpp) · [运行与核对](../../../../../../../../topic/common/rvv-math/log/doc/run-command.md)

perf-check 和板端采集共享 Fixture。整数序列交替构造宽指数和 1 附近的输入。每次调用读完整列并写回，排除生成、预热与前后核对。返回总纳秒、输入输出指纹和最大绝对误差。

```
const auto elapsed = timer.elapsed_ns(iterations, invoke);
```

`Fixture` 每次用相同初始状态递推 32 位整数。偶数位置生成正正规位模式，奇数位置覆盖 1 附近。17 项数组的前 16 项与 16 项数组完全相同。这样可以比较多处理一个位置的影响。

`invoke` 每次对整列调用选中的函数。`check` 逐项比较双精度参考与同序标量，归约得到输出指纹。其中的参考求值和指纹计算都不在定时器内。文件中的 `--measure` 路径只用于真机。

[继续阅读 perf/util/workflow.py](../util/workflow.py.md)
