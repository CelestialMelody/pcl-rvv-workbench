# 首轮归档复算

`make access-archive` 读取原点号文件、实板批次和两份补测计划。主测由点型、顺序、规模与采样条件定位，旧记录中没有批次标签时按九档主曲线和六档大规模的实际条件识别。补测按计划中的 batch 和采样条件逐项匹配，球模型按六组公开调用核对。

完整运行逐个核对原始样本、点号摘要和已保存的汇总；一份已消费的计划再次出现会报错。失败或中断的尝试单列实际样本数。核对通过后写出三份 prior 表和原件哈希清单。

[原文件](../../../../../../../topic/common/rvv-point-kernel/perf/util/access_archive.py) · [命令页](../../../../../../../topic/common/rvv-point-kernel/doc/run-command.md#点字段访问矩阵)
