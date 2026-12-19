# 普通平面计数主题构建

根 Makefile 按 `TOPIC` 加载本文件。`TOPIC_VERSION` 可选 `v0`、`v1`、`v2`、`v3` 和 `pcl`，`BENCH` 选择索引分布或临界混合负载。V0 在构建副本恢复接入前的普通头，V1–V3 使用当前源码的普通侧与相对 V0 应用补丁的 RVV 侧。`pcl` 两侧均从当前实际源码实例化模板。`verify` 链接 gtest 及 PCL common，`perf-*` 转至 `perf/mk/bench.mk`，各版本和任务拥有独立产物。

[源文件](../../../../../../topic/sample_consensus/plane/count-within-distance/Makefile) · [运行命令](../../../../../../topic/sample_consensus/plane/count-within-distance/doc/run-command.md) · [单项测试](../../../../../../topic/sample_consensus/plane/count-within-distance/doc/test-command.md)
