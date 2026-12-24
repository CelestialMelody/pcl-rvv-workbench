# 检测性能程序的构建

性能目标把构建目录落在对应版本及分组的 perf 下，用计时驱动替换 GoogleTest 测试源，沿用检测对象来源。perf-check 核对有序输出，perf-asm 核对实际调用与向量配置。

[原文件](../../../../../../../topic/recognition/dotmod/perf/mk/bench.mk) · [运行说明](../../../../../../../topic/recognition/dotmod/doc/run-command.md)
