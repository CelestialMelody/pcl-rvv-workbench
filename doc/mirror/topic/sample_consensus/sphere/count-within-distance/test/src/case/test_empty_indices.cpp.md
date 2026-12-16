# 显式空索引的返回值

`EmptyIndices` 先用单位球在非空点云中找到一个内点。随后执行 `model.setIndices(pcl::Indices{})`，用同一球模型再计数。

结果从 1 变到 0，可发现忽略索引状态而遍历整云的实现。

[原文件](../../../../../../../../../topic/sample_consensus/sphere/count-within-distance/test/src/case/test_empty_indices.cpp) · [复跑命令](../../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/test-command.md) · [源码教程](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/tutorial.md)
