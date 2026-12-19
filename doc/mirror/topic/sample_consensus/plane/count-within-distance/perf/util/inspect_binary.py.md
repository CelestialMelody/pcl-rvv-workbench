# 计数热点反汇编核对

V1 还必须生成从单精度到双精度的扩宽指令。

`perf-asm` 传入交叉 nm、objdump、模式、ELF 和版本号。脚本从最终程序定位公开包装和普通平面计数符号，根据候选选择核对跨步分段、索引分段或逐字段加载、浮点乘加、比较和掩码计数。距离函数在调用处内联时核对实际生成的计数循环。

[源文件](../../../../../../../../topic/sample_consensus/plane/count-within-distance/perf/util/inspect_binary.py) · [运行命令](../../../../../../../../topic/sample_consensus/plane/count-within-distance/doc/run-command.md) · [实现教程](../../../../../../../topic/sample_consensus/plane/count-within-distance/tutorial.md)
