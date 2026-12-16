# 已注册的非标准布局点型

- `RegisteredNonStandardPointFallsBack` 显式实例化派生点型的球模型。
- 该点型从 `PointXYZ` 继承坐标并增加字段，仍可使用普通坐标访问。
- 误用向量取数助手会触发标准布局的编译期断言。
- 单位球零阈值下，两点中只有第一个计入。
- 普通基线和具备入口检查的补丁都运行该用例。

[原文件](../../../../../../../../../../topic/sample_consensus/sphere/count-within-distance/test/src/case/guard/test_nonstandard_point.cpp) · [复跑命令](../../../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/test-command.md) · [源码教程](../../../../../../../../../topic/sample_consensus/sphere/count-within-distance/tutorial.md)
