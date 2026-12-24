# test_detection_order.cpp

`AppendsDetectionsInWindowAndTemplateOrder` 保留已有记录，核对两个模态、两份模板的追加顺序和清零。`LastColumnAndStrictThreshold` 在四组容量边界只让第二行末格命中，区分尾段漏数和阈值等号错误。

`AccumulatesAcrossBatchesAtOffset` 使用同一个两行夹具，第一行五次、第二行一次命中。图行比模板行多两格。改变每格像素数，同时按比例改变模板像素宽高，核对非零起点、跨批累加和方向位合并。[逐项复验](../../../../../../../../topic/recognition/dotmod/doc/test-command.md#非零起点与不同格宽)

[原文件](../../../../../../../../topic/recognition/dotmod/test/src/case/test_detection_order.cpp) · [运行说明](../../../../../../../../topic/recognition/dotmod/doc/run-command.md)
