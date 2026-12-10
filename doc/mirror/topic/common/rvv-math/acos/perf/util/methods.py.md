# 实板方法顺序和符号信息

- `KERNELS` 对每个活动方法给出 ELF 后缀和 acos 部分的 FMA 数。迭代字典的顺序就是首轮板卡顺位，后续各轮旋转。
- `ARCHIVED_METHODS` 保存首轮 JSONL 的方法次序，供历史回看和复算。当前 ELF 的符号清单只取 `KERNELS`。

[原文件](../../../../../../../../topic/common/rvv-math/acos/perf/util/methods.py) · [源码教程](../../../../../../../topic/common/rvv-math/acos/tutorial.md) · [运行命令](../../../../../../../../topic/common/rvv-math/acos/doc/run-command.md) · [文件索引](../../README.md)
