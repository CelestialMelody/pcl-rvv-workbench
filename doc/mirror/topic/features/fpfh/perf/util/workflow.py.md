# FPFH 采样的加权实现来源

`board-benchmark` 保存两种模式的 `bench_weighted_spfh.o` 编译命令、头依赖与加权函数反汇编。脚本核对两侧读到的 `impl/fpfh.hpp`，再在 `context.json` 记录版本及两个实现头的校验值。采样时逐箱误差必须在容差内，才纳入配对结果。[脚本源码](../../../../../../../topic/features/fpfh/perf/util/workflow.py) · [板卡命令](../../../../../../../topic/features/fpfh/doc/run-command.md#板卡测量与报告)

[离线校验](../../../../../util/lib/python/perf/workflow.py.md#核对批次版本)读取 `context.json` 的 `build.topic_version`，与请求的 `TOPIC_VERSION` 核对。
