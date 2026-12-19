# 访问实验的 Make 入口

`access-build/check/asm` 选择目标程序，`access-trace` 捕获 PCL 实际近邻。`access-plan/prepare/benchmark` 冻结计划、检查 ELF 并采集。板卡任务通过 ACCESS_LOCK 指向共用采样锁。

单批使用 ACCESS_RUN 和 access-report。联合复算使用 ACCESS_RUNS 及对应的准备清单；追加复测时同时给出 ACCESS_REPEAT_PREPARED 和 ACCESS_REPEAT_RUNS。access-archive 按原归档单独复算。绘图设置 PUBLISH_REPORT=0，输出到选定位置。access-tests 在主机验证汇总与协议。

[原文件](../../../../../../../topic/common/rvv-point-kernel/perf/mk/access_workflow.mk) · [命令页](../../../../../../../topic/common/rvv-point-kernel/doc/run-command.md#点字段访问矩阵)
