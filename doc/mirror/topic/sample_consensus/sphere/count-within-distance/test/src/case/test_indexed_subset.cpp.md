# 闭球壳、索引和尾批

`IndexedSubsetAndTail` 为 `PointXYZ` 和 `PointXYZI` 各挑选 33 个偶数下标。输入包括内外等号、两侧的外点，未选择的奇数位置也放置内点。

有序及乱序的结果各为 17。再次追加索引 0 后得到 18。错误的连续读取、遗漏末批或去重均可能改变断言。

另用 7、8、9、15、16、17 项跨过两种批长。点号 4 在内界以内的空心区域，末项 0 恰在内界上，只有它应该命中。重复点号 4 可使漏计末项直接暴露。

[原文件](../../../../../../../../../topic/sample_consensus/sphere/count-within-distance/test/src/case/test_indexed_subset.cpp) · [复跑命令](../../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/test-command.md) · [源码教程](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/tutorial.md)
