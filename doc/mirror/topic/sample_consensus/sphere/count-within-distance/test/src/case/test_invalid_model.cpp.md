# 应用半径限制

`InvalidModel` 先确认半径 1 的模型命中一个点，再用 `setRadiusLimits(2.0, 3.0)` 改变模型验证条件。

同一输入应返回 0。若向量分流绕过模型检查，仍会返回 1。

[原文件](../../../../../../../../../topic/sample_consensus/sphere/count-within-distance/test/src/case/test_invalid_model.cpp) · [复跑命令](../../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/test-command.md) · [源码教程](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/tutorial.md)
