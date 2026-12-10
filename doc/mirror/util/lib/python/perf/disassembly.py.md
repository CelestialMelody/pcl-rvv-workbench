# 最终程序的符号与反汇编导出

- 从工作台根执行 `make perf-asm`，由主题选定最终二进制和热函数。点字段从 Make 直接调用共用命令。命令的位置参数依次为 `objdump` 程序、最终 ELF 和函数符号。
- 共用函数运行交叉 `objdump` 与 `nm`。按函数导出时，检查输出确实含有所选函数的标签。工具失败或缺失符号时返回非零，由命令执行器保存日志。
- FPFH、DOTMOD 与 RVV 数学主题复用检查工具，分别按照各自的链接归属、调用分流或指令要求做进一步核对。

[共用实现](../../../../../../util/lib/python/perf/disassembly.py) · [点字段性能构建](../../../../topic/common/rvv-point-kernel/perf/mk/bench.mk.md)
