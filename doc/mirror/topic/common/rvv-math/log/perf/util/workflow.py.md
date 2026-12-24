# 为什么同轮输入相同还要重新生成指纹


[查看原文件](../../../../../../../../topic/common/rvv-math/log/perf/util/workflow.py) · [运行与核对](../../../../../../../../topic/common/rvv-math/log/doc/run-command.md)

板端采集和离线重印均由 BoardWorkflow 核对轮次与方法。主题按相同整数递推重建实际输入指纹，逐轮比输出并核对两条 Horner 路径。perf-summary 仅复算样本，不核验来源上下文。

```
if inputs != dict(input_codes({int(n) for n in inputs})):
```

若两份程序同时改错生成器，它们仍可能相互一致。主机独立按整数位重建每个规模的指纹，进一步检查输入是否符合计划。输出允许不同方法给出不同末位，但每个方法在同一规模的各轮必须稳定。Masked-10 和 Horner-10 用相同多项式顺序，二者还要彼此一致。

[继续阅读 perf/src/bench_math.cpp](../src/bench_math.cpp.md)

## 更名后复核

日常入口使用 `TOPIC=common/rvv-math/log`，标准库单精度符号仍为 `logf`。只有[读取更名前的批次](../../../../../../../../topic/common/rvv-math/log/doc/run-command.md#读取更名前的批次)时指定旧 BENCH。工作流保留原始 topic 和 benchmark 校验，展示沿用现行配置，不允许用旧标识采集或发布。
