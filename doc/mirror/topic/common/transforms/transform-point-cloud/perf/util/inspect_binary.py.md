# 核对最终二进制的变换指令

`perf-asm` 用交叉 `nm` 查找公开变换实例，同时反汇编 `transform_cloud_call`。RVV 侧检查变长批次设置、三字段分段加载和融合乘加。仅写 XYZ 时检查 `vssseg3e32.v`，单独补写齐次分量时还检查 `vsse32.v`。合并写回四个分量时检查 `vssseg4e32.v`。先合并旋转项再加平移的实现均检查计算旋转项的 `vfmul.vf` 与单独加平移的 `vfadd.vf`。普通模式允许编译器自动向量化，并列出它实际生成的向量指令。

[原文件](../../../../../../../../topic/common/transforms/transform-point-cloud/perf/util/inspect_binary.py) · [性能检查](../../../../../../../../topic/common/transforms/transform-point-cloud/doc/run-command.md)
