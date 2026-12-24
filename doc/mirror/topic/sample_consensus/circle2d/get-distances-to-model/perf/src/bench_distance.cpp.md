# bench_distance.cpp

[原文件](../../../../../../../../topic/sample_consensus/circle2d/get-distances-to-model/perf/src/bench_distance.cpp) · [运行入口](../../../../../../../../topic/sample_consensus/circle2d/get-distances-to-model/doc/run-command.md)

`Operation::call` 调用 getDistancesToModel。`distances==input.distances` 在首轮调用后和计时结束后检查结果。模型和输出容量重复使用。`circle::execute` 接收测量参数，把一次采样写为一行 JSON。`perf-check` 在 QEMU 分别验证通用与候选。
