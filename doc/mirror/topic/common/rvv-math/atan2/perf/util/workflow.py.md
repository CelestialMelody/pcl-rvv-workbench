# 核对采样和来源

[原文件](../../../../../../../../topic/common/rvv-math/atan2/perf/util/workflow.py) · [运行入口](../../../../../../../../topic/common/rvv-math/atan2/doc/run-command.md)

根 Make 的板卡目标调用主函数。公共 BoardWorkflow 核对采样顺序和轮数，这里另查同规模输入一致、每方法输出稳定和角度误差，再计算相对单链的诊断比值。

```text
        if inputs.setdefault(size, inp) != inp:
```

## 三方法对照

构建记录从 rvv-bench_math.d 核实数学头的实际路径，再把头文件及摘要保留在批次内。采集与重印均检查两条向量路径在该批的输出是否相同。 [执行 atan2-register 或 atan2-mixed](../../../../../../../../topic/common/rvv-math/atan2/doc/run-command.md#对照数组和寄存器)。
