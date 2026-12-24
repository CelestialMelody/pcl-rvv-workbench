# 怎样发现计时程序走错路径


[查看原文件](../../../../../../../../topic/common/rvv-math/log/perf/util/inspect_binary.py) · [运行与核对](../../../../../../../../topic/common/rvv-math/log/doc/run-command.md)

perf-asm 用 objdump 逐函数读取链接结果。普通路径须调用 logf，向量循环须有加载、写回、设置向量长度与指定融合数。工具链改变代码生成时先查汇编。

```
if fused != expected:
```

拆链求 P 有四次偶次更新、三次奇次更新和一次合并。加回 u 一次，再加指数项两次，所以检查值为 11。脚本统计 `vfmacc` 和 `vfmadd` 两种编码。数量一致仍不能证明顺序正确，须检查交错依赖和同序标量对照。

[继续阅读 perf/util/methods.py](methods.py.md)
