# 已注册的未对齐字段

- `RegisteredUnalignedPointFallsBack` 将三个单精度字段放在一字节标签之后。
- x 偏移为 1，普通坐标读取按值复制打包字段。
- 单位球在两个点中应计入一个。
- 普通基线和具备入口检查的补丁都应能编译并运行这种点型。

[原文件](../../../../../../../../../../topic/sample_consensus/sphere/count-within-distance/test/src/case/guard/test_unaligned_point.cpp) · [复跑命令](../../../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/test-command.md) · [源码教程](../../../../../../../../../topic/sample_consensus/sphere/count-within-distance/tutorial.md)
