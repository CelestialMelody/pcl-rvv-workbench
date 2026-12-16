# 公开变换性能程序

由 `perf-build`、`perf-check` 和 `board-benchmark` 使用。程序从固定种子生成 `PointXYZ`，以 `TRANSFORM_BENCHMARK` 选复制字段、仅写坐标或原地调用。

对于原地任务，`Input::invoke` 先执行 `destination = source`，再以 `destination` 作为输入与输出。两步均在计时内。容量建立、预热和逐点双精度核对在计时区间外。`--measure` 每条成功样本输出一行 JSON。

[原文件](../../../../../../../../topic/common/transforms/transform-point-cloud/perf/src/bench_transform.cpp) · [测量命令](../../../../../../../../topic/common/transforms/transform-point-cloud/doc/run-command.md)
