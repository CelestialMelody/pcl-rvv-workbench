# 单批核验和测量

`access-prepare` 检查实际 ELF、PCL 依赖路径、QEMU 输出、机器指令和点号。候选使用独立 PCL 副本。`access-repeat-prepare` 仅允许复用父清单已核验的实际输入和方法，并记录父文件摘要。

`access-benchmark` 在指定的共享锁内检查板卡与部署文件，按轮验证原始 JSON 和实际点号摘要。`access-report` 按运行中记录的 part 从准备清单重新选组，并核对各组完整性、实际部署、每轮顺序与样本数。单独的矩阵复测可以在此复算。联合完整性核对见[汇总入口](access_results.py.md)。

采样前同时核对预检和部署时的 `runtime`。根目录、版本、探测所用文件等发生变化时，停止本次采样。

[原文件](../../../../../../../topic/common/rvv-point-kernel/perf/util/access_experiment.py) · [命令页](../../../../../../../topic/common/rvv-point-kernel/doc/run-command.md#点字段访问矩阵)
