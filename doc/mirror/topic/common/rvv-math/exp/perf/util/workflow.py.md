# 采集和离线重算

[原文件](../../../../../../../../topic/common/rvv-math/exp/perf/util/workflow.py) · [运行步骤](../../../../../../../../topic/common/rvv-math/exp/doc/run-command.md)

根目标传入任务名与动作。build_evidence 查头依赖并记录源文件指纹。公共 BoardWorkflow 按冻结计划复验顺序与轮次，主题要求每个长度的输入一致、每种输出跨轮稳定，且域内两个七次结果相同。

```python
        if inputs.setdefault(size, inp) != inp:
            raise ValueError(f'different input checksum at {size}/{method}')
        result = dict(checksum=out, max_relative=error)
        if outputs.setdefault(size, {}).setdefault(method, result) != result:
            raise ValueError(f'output changed across rounds at {size}/{method}')
```

## 更名后复核

日常入口使用 `TOPIC=common/rvv-math/exp`，标准库单精度符号仍为 `expf`。只有[读取更名前的批次](../../../../../../../../topic/common/rvv-math/exp/doc/run-command.md#读取更名前的批次)时指定旧 BENCH。工作流保留原始 topic 和 benchmark 校验，展示沿用现行配置，不允许用旧标识采集或发布。

## 三方法对照

构建记录从 rvv-bench_math.d 核实数学头的实际路径，再把头文件及摘要保留在批次内。采集与重印均检查两条向量路径在该批的输出是否相同。 [执行 exp-register 或 exp-mixed](../../../../../../../../topic/common/rvv-math/exp/doc/run-command.md#对照数组和寄存器)。

寄存器对照直接使用 PCL_SOURCE 下的公共数学头。构建证据必须指向该文件，旧批次仍保留采集时的隔离头记录。
