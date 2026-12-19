# 按准备清单联合复算

`make access-summary` 读取显式选定的矩阵、平面、球模型和复测准备清单。每个组以准备文件 SHA-256 和组名定位，方法、轮数与遍历次数由计划提供。程序先检查所有主测和复测，再写统计表、带来源的样本清单和图。

一次 795 条矩阵复测和一次 108 条平面复测合计 903 条。重复传入矩阵运行会命中运行编号检查；改名后重复传入同组也会拒绝。缺组、父清单不匹配、实际程序或点号变化都使完整汇总失败。单批核对使用 `access-report`，历史首轮由[归档入口](access_archive.py.md)独立核对。

[原文件](../../../../../../../topic/common/rvv-point-kernel/perf/util/access_results.py) · [命令页](../../../../../../../topic/common/rvv-point-kernel/doc/run-command.md#点字段访问矩阵)
