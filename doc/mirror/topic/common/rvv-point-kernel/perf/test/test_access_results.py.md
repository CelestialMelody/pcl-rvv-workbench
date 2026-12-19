# 汇总完整性回归

运行 `make access-tests`。测试在主机临时目录按实际计划构造带合成耗时的样本，分别复算默认与带 indexed 的完整矩阵，检查输出分类和行数。

复测正例将两份已核验的 9 轮三方法小组联合为 54 条。重复同一目录或换编号重复同组均应失败。还覆盖漏传清单、漏传一批、缺轮、错误父清单、程序来源、方法集合及中断状态。断言检查失败后已写好的汇总仍与之前相同。

[原文件](../../../../../../../topic/common/rvv-point-kernel/perf/test/test_access_results.py) · [命令页](../../../../../../../topic/common/rvv-point-kernel/doc/run-command.md#点字段访问矩阵)
