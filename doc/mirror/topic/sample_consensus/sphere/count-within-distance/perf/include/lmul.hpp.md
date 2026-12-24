# 每次调用的计数核验

研究驱动的 study::run 先核对公开调用，取模型实际点号的小端 FNV-1a 摘要。计时区间只做公开调用及 `results[i++] = input.call()` 的保存。区间外用双精度径向参考逐次核验，输出方法、顺序、计数、总纳秒。--study-check 传入零次计时，只检查结果和身份。

[原文件](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/perf/include/lmul.hpp) · [复跑命令](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/run-command.md#v5-分组对照) · [结果](../../../../../../../topic/sample_consensus/sphere/count-within-distance/report.md#固定分段读取的分组对照)
