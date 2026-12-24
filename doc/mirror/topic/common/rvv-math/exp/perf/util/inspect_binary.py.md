# 检查链接后的数学循环

[原文件](../../../../../../../../topic/common/rvv-math/exp/perf/util/inspect_binary.py) · [运行步骤](../../../../../../../../topic/common/rvv-math/exp/doc/run-command.md)

perf-asm 按构建模式取符号。普通循环必须调用 expf，五个向量入口都要有 e32m2、读写、整数转换与融合约化。最后加一另查独立加法。编译器改写指令形式时需人工复核后调整匹配。

```python
        required = ['vsetvli', 'vle32.v', 'vse32.v', 'vsll.vi', 'vfcvt.x.f.v', 'vfmul.vv']
        required += ['e32,m2', 'vfmerge.vfm']
        if method != 'rvv-clamp':
            required.append('vcpop.m')
        if method == 'rvv-tail':
            required.append('vfadd.vf')
```

## 三方法对照

除加载、写回和乘加数量外，寄存器循环查 vfirst、vmsof 和标量 expf 调用。原数组路径通过 vcpop 判定是否修复。 [执行 exp-register 或 exp-mixed](../../../../../../../../topic/common/rvv-math/exp/doc/run-command.md#对照数组和寄存器)。
