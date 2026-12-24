# large.cpp

[原文件](../../../../../../../../../topic/sample_consensus/circle2d/get-distances-to-model/test/src/case/large.cpp) · [运行入口](../../../../../../../../../topic/sample_consensus/circle2d/get-distances-to-model/doc/test-command.md)

`LARGE=1` 选择这份独立驱动。末点号 1048576 与 4096 字节记录相乘为 2³²。取 [末点,0,末点] 时，末点到圆周距离 0，点零距离 3。错误的 32 位回绕会混淆两点。空构造避免逐点初始化大块存储。每模式运行一项。
