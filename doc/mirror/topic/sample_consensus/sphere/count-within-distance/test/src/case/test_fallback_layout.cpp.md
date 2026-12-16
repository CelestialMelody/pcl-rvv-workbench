# 未注册三坐标的点型回退

`PointWithUnregisteredCoordinates` 有 `getVector4fMap()`，注册列表中只包含 `intensity`。`FallbackLayout` 用该点型进入公开计数。

阈值从 1.5 调到 `1.5 - 0x1.4p-25` 后结果从 1 变为 0，验证配置了 RVV 时仍使用普通界限。

[原文件](../../../../../../../../../topic/sample_consensus/sphere/count-within-distance/test/src/case/test_fallback_layout.cpp) · [复跑命令](../../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/test-command.md) · [源码教程](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/tutorial.md)
