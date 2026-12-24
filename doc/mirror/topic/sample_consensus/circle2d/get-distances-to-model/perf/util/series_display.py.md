# series_display.py

[原文件](../../../../../../../../topic/sample_consensus/circle2d/get-distances-to-model/perf/util/series_display.py) · [复跑](../../../../../../../../topic/sample_consensus/circle2d/get-distances-to-model/doc/run-command.md)

`tables` 按每个输入给出每项、每次调用及同轮通用耗时比，并单列逐字段除以分段的逐轮中位数。`draw` 从同一批取 ascending 与 shuffle 两列，每个比例输出一对图。`publish_report` 只对正式规模批写 scale 子目录。窗口、计数器和复测只出独立表格。

事件表从已校验的 counters 读取每项计数，按方法取六轮中位数及极值。展示不再二次读取原始样本。
