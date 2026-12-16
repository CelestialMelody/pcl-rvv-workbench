# XYZ 前面或中间有其他字段

- `make verify` 运行 `SphereCount.RegisteredCoordinateOffsets`，两种点型中 x 都从偏移 4 开始。
- 相邻时三个偏移是 4、8、12，有间隔时是 4、12、20，单位为字节。
- 标记和间隔填 100，任何一个被当成坐标都会把球面上的点误判为外点。
- 索引 `[3, 0, 2, 1, 3]` 中只有点 0 在球心，其余四项都应计入。
- 两个点型都返回 4 时，再从反汇编确认实际取点指令。

[原文件](../../../../../../../../../topic/sample_consensus/sphere/count-within-distance/test/src/case/test_registered_offsets.cpp) · [单项命令](../../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/test-command.md#索引和回退) · [源码教程](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/tutorial.md)
