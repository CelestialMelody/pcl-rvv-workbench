# 检查最终机器码

[原文件](../../../../../../../../topic/common/rvv-math/atan2/perf/util/inspect_binary.py) · [运行入口](../../../../../../../../topic/common/rvv-math/atan2/doc/run-command.md)

perf-asm 在链接后逐符号反汇编。普通函数要调用 atan2f，向量函数还要有方法表所列的融合次数。

```text
        required = ['vsetvli', 'vle32.v', 'vse32.v', 'vfdiv.vv']
```

## 三方法对照

除加载、写回和乘加数量外，数组拆链必须保留 vfirst，寄存器循环不能转回 atan2f 或以 vfirst 检测整批。 [执行 atan2-register 或 atan2-mixed](../../../../../../../../topic/common/rvv-math/atan2/doc/run-command.md#对照数组和寄存器)。
