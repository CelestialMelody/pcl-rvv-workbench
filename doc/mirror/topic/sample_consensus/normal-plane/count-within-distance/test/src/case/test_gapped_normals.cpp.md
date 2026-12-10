# 有间隔的法线字段

计数用例按倒序访问多个向量段，最后一段不足整段。注册字段对应单位方向 `(0,0,1)`，每个点都满足阈值。若连续取三个 float，间隔中的 1 会被当作 `normal_y`，读出与平面方向正交的 `(0,1,0)`，使计数降为零。

[用例源码](../../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/test/src/case/test_gapped_normals.cpp) · [单项测试命令](../../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/doc/test-command.md#实际点型索引和尾段)
