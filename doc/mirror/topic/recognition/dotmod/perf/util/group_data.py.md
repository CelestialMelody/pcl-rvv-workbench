# DOTMOD 分组归档读取

[原文件](../../../../../../../topic/recognition/dotmod/perf/util/group_data.py)在 [归档重放](../../../../../../../topic/recognition/dotmod/doc/run-command.md#从归档重绘五程序结果)时核对方法身份、批次、CSV 列与内容摘要。每行保留图像和窗口尺寸、方法、轮号、预热与调用数、计时范围、结果及总纳秒。原始事件与归档均交给 group_report.aggregate()，按同轮通用程序耗时计算比值。
