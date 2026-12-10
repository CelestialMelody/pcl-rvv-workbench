# 向量段边界与写入范围测试

- `VectorTail.LoadStore` 按实际 e32m2 段长生成全段和不足一段的输入，覆盖 0、1、段长前后与多段尾部。
- 比较活跃元素的结果，同时确认前置和未写区域的哨兵保持原值。具名筛选用 `TEST_FILTER=VectorTail.LoadStore`。

[原文件](../../../../../../../../../topic/common/rvv-math/acos/test/src/case/test_tail.cpp) · [源码教程](../../../../../../../../topic/common/rvv-math/acos/tutorial.md) · [运行命令](../../../../../../../../../topic/common/rvv-math/acos/doc/run-command.md) · [文件索引](../../../README.md)
