# Makefile

[原文件](../../../../../../topic/sample_consensus/circle2d/select-within-distance/Makefile) · [运行入口](../../../../../../topic/sample_consensus/circle2d/select-within-distance/doc/run-command.md)

根 Makefile 根据 TOPIC 选择 selectWithinDistance。`TOPIC_VERSION_FILES` 同时列 Circle2D 声明头与实现头。默认 pcl 源码直验，保留的补丁重放使用 mk/topic-version.mk。`PCL_NO_PRECOMPILE` 让测试与性能程序各自实例化模板，覆盖路径仅出现在显式模式。LARGE 选择独立大偏移驱动，NATIVE 使用原生 main。`perf-check` 通过 PROGRAM_NAME 选择本目录的测量源。

保留的版本应用组合声明与实现。宏关闭时引用原始头。宏开启时先搜索覆盖目录。历史系列仅重放数据。
