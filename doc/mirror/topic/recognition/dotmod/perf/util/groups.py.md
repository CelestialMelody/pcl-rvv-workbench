# groups.py

lmul-board 在主机按预设输入和轮次冻结计划及 ELF 哈希。单次文件锁覆盖 SSH 部署及临时目录清理，失败保留日志。

从主机环境读取 `BOARD_GLIBC_ROOT`，写入计划的 `glibc_root`。收到采集事件后，从首条事件提取板卡信息到同目录 `context.json`。历史归档按原计划回看。

[原文件](../../../../../../../topic/recognition/dotmod/perf/util/groups.py) · [运行说明](../../../../../../../topic/recognition/dotmod/doc/run-command.md)
