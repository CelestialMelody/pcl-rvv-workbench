# 32 位字节偏移上界

一 MiB 记录的保守上界为 4095 点，最后一个实际点号为 4096 时会产生 2³² 字节偏移。用稀疏分配的 4097 点云，把点 0 设成外点、末点设成内点，并重复末点三次。计数应始终为 3。

[源文件](../../../../../../../../../topic/sample_consensus/plane/count-within-distance/test/src/case/test_offset_limit.cpp) · [单项测试](../../../../../../../../../topic/sample_consensus/plane/count-within-distance/doc/test-command.md) · [实现教程](../../../../../../../../topic/sample_consensus/plane/count-within-distance/tutorial.md)
