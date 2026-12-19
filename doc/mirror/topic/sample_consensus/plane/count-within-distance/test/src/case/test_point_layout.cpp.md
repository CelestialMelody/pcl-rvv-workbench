# 点字段偏移与布局回退

`check_layout` 令 x=1、y=-2，平面前两项精确相消，z=0 时应命中。对于间隔字段、未注册和紧凑布局分别跑恒等索引、乱序及重复索引。五个内置点型沿用同一手算计数。

[源文件](../../../../../../../../../topic/sample_consensus/plane/count-within-distance/test/src/case/test_point_layout.cpp) · [单项测试](../../../../../../../../../topic/sample_consensus/plane/count-within-distance/doc/test-command.md) · [实现教程](../../../../../../../../topic/sample_consensus/plane/count-within-distance/tutorial.md)
