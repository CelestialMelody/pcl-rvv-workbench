# 实板归属、校验与同轮汇总

- 由板卡 Make 入口调用。以两侧的 `.command`、`.d` 记录编译参数、实际头依赖，以及所用工作台源码和系数头的 SHA-256。终端报告显示系数头指纹前 12 位。
- `check_outputs` 检查同规模输入指纹相等，同方法输出与误差跨轮稳定。按方法分别以普通侧和研究六系数作同轮比值的分子，原始 JSONL 是复算输入。
- 当前批次冻结六个方法在上下文中。对更早的数据用它的原方法顺序和命名重新汇总。两种方法清单的样本各自成批。

[原文件](../../../../../../../../topic/common/rvv-math/acos/perf/util/workflow.py) · [源码教程](../../../../../../../topic/common/rvv-math/acos/tutorial.md) · [运行命令](../../../../../../../../topic/common/rvv-math/acos/doc/run-command.md) · [文件索引](../../README.md)
