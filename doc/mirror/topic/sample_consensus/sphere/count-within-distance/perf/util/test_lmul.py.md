# 分组选择与样本归属

从工作台根执行该 Python 文件。test_selection 检查历史版本的 help 和冲突报错，例如 pcl 与显式 m1 必须失败。test_archive 读取原始批次。test_pairing 用总纳秒均为 1 的合成记录替换一条方法名、运行编号或次序，要求复算拒绝错配。

归档用例还会读取两张三程序冻结表，验证分组数与读法的总配对轮数。

[原文件](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/perf/util/test_lmul.py) · [复跑命令](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/run-command.md#v5-分组对照) · [结果](../../../../../../../topic/sample_consensus/sphere/count-within-distance/report.md#固定分段读取的分组对照)
