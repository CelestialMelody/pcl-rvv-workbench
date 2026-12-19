# 索引批次与模型有效性

`IndicesAndTail` 先按顺序取 1 到 97 个索引，再将内部位置替换为重复内点或按 17 步轮换点号。手算 index%4==0 的命中数；受保护助手从非零位置与 Standard 后缀对齐。`MixedIdentityChunks` 检验中间含乱序和重复的批次仍累计全部索引。`BoundaryMixedAcrossBatches` 用第 35、63 项的临界残差验证严格阈值。`RegularIndexStrides` 检查非零起点、正负及零步长、内部变序。`EmptyAndInvalidModel` 检查显式空列表和被模型拒绝的系数。

[源文件](../../../../../../../../../topic/sample_consensus/plane/count-within-distance/test/src/case/test_indices.cpp) · [单项测试](../../../../../../../../../topic/sample_consensus/plane/count-within-distance/doc/test-command.md) · [实现教程](../../../../../../../../topic/sample_consensus/plane/count-within-distance/tutorial.md)
