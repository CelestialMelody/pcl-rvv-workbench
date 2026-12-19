# 反汇编判定

V1 检查向量系数乘加，V2、V3 和直接编译版检查标量系数乘加。三版都核对两组索引分段加载及双列压缩。

`perf-asm` 用交叉工具读取最终 ELF，打印计时包装和选点成员。普通选点与逐项普通公式均可追踪到 `acos`。当前向量路径检查两个分段索引加载，分别读 XYZ 与法线，并核对曲率的单字段索引加载、点距融合乘加、向量残差与标量阈值比较、压缩及写出。若出现逐点归一化所用的向量倒数除法，检查失败。

[原文件](../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/perf/util/inspect_binary.py) · [运行命令](../../../../../../../../topic/sample_consensus/normal-plane/select-within-distance/doc/run-command.md) · [共用反汇编接口](../../../../../../../../util/lib/python/perf/disassembly.py)
