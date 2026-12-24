# 报告和分组图

[原文件](../../../../../../../../topic/common/rvv-math/exp/perf/util/presentation.py) · [运行步骤](../../../../../../../../topic/common/rvv-math/exp/doc/run-command.md)

报告列出整列纳秒数和同轮比值。图按实际点数把单位耗时换成每次调用耗时，逐轮上下界同步换算。最后加一在数表加粗。两种版式使用同一份汇总，正文只收论文 SVG。

```python
            def scale(points):
                return points / divisor
```

## 更名后复核

日常入口使用 `TOPIC=common/rvv-math/exp`，标准库单精度符号仍为 `expf`。只有[读取更名前的批次](../../../../../../../../topic/common/rvv-math/exp/doc/run-command.md#读取更名前的批次)时指定旧 BENCH。工作流保留原始 topic 和 benchmark 校验，展示沿用现行配置，不允许用旧标识采集或发布。

## 三方法对照

比较图从同批观测取三种每项或每次时间，倍率图只保留两个同轮比值。最后一行加粗以方便定位寄存器实现。 [执行 exp-register 或 exp-mixed](../../../../../../../../topic/common/rvv-math/exp/doc/run-command.md#对照数组和寄存器)。
