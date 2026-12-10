# 最终角度循环的指令验收

- 从根执行 `make perf-asm TOPIC=common/rvv-math/acos BENCH=acos` 或 `BENCH=acute`。脚本通过共用函数定位并导出所测热函数，将反汇编写向标准输出，Make 保存到本次日志。
- 普通侧检查 `acos@plt` 和锐角前的两次标量 FMA。显式侧检查 e32m2 分段加载、向量开方、写回和预期 FMA 条数。缺失符号或指令会返回非零。

[原文件](../../../../../../../../topic/common/rvv-math/acos/perf/util/inspect_binary.py) · [源码教程](../../../../../../../topic/common/rvv-math/acos/tutorial.md) · [运行命令](../../../../../../../../topic/common/rvv-math/acos/doc/run-command.md) · [文件索引](../../README.md)
