# 同轮部署与采集

lmul-smoke 或 lmul-board 使用该模块打包三个程序、支撑库和输入清单，持有 SPHERE_LOCK 的独占锁完成 SSH 会话。板端用 taskset 固定核心，按每组的六个排列执行；逐条检查后写事件。三条冒烟记录不生成正式样本文件。完整批次通过复算后才保存 sample.jsonl。

部署包含 util/pairs.py 与 data/inputs.json。主机在启动前读取报告文案，完整采集通过后才生成三程序报告。冒烟记录不进入复算。

主机把 `BOARD_GLIBC_ROOT` 随 SSH 命令显式传递。三个程序的位宽查询和采样共用板端启动器，仍可加载本次部署的 PCL 支撑库。首条事件和同目录 `context.json` 保存运行库证据。

[原文件](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/perf/util/lmul_board.py) · [复跑命令](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/run-command.md#v5-分组对照) · [结果](../../../../../../../topic/sample_consensus/sphere/count-within-distance/report.md#固定分段读取的分组对照)
