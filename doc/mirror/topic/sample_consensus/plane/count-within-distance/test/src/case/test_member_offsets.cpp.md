# 注册字段与成员不重合

`PlanePointWithAlias` 的字段 x 注册到 `registered_x`，普通计数直接读取成员 x，二者地址不同。注册别名取 100；真实 x 每三点取 0.125，阈值 0.25。97 项计 33，4 项索引包含重复时计 3。

[源文件](../../../../../../../../../topic/sample_consensus/plane/count-within-distance/test/src/case/test_member_offsets.cpp) · [单项测试](../../../../../../../../../topic/sample_consensus/plane/count-within-distance/doc/test-command.md) · [实现教程](../../../../../../../../topic/sample_consensus/plane/count-within-distance/tutorial.md)
