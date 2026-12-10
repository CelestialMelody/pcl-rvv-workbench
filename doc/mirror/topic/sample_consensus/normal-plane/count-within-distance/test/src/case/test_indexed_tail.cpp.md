# 点型、索引和向量尾段

用从后往前的奇数索引读取两种实际点型。先构造与平面反平行的单位法线，再让选中的两条法线与平面正交，末项曲率设为 1。末项及重复索引都贡献内点，默认 33 项得 3。[测试源码](../../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/test/src/case/test_indexed_tail.cpp) · [单项运行命令](../../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/doc/test-command.md#实际点型索引和尾段)

X 和 Y 之间有间隔时的读取由点字段主题的 `IndexedThreeFieldLoadUsesFieldTags` 直接验证。[索引加载用例](../../../../../../common/rvv-point-kernel/test/src/case/test_indexed_load3.cpp.md)
