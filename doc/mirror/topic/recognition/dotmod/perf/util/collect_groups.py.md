# collect_groups.py

板端先验空闲和 ELF，运行非计时检查，再按计划绑核执行。标准输出按事件逐行记录 JSON。

从计划选择运行库，核对五个程序的动态依赖。在 `start` 事件写入逐程序的运行库信息。分组探针、正确性检查和计时使用相同的绑核和启动器。

[原文件](../../../../../../../topic/recognition/dotmod/perf/util/collect_groups.py) · [运行说明](../../../../../../../topic/recognition/dotmod/doc/run-command.md)
