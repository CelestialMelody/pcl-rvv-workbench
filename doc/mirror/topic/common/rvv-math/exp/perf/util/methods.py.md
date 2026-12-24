# 方法名、符号与融合次数

[原文件](../../../../../../../../topic/common/rvv-math/exp/perf/util/methods.py) · [运行步骤](../../../../../../../../topic/common/rvv-math/exp/doc/run-command.md)

工作流按表序确定方法和配对基线。inspect_binary.py 将后缀接在 exp_ 后面，逐函数检查正向融合乘加次数。最后加一的五次不含两步融合乘减。

```python
KERNELS = {
    'compiler-auto-vec': ('auto', 0),
    'rvv-clamp': ('clamp', 7),
    'rvv-guarded': ('guarded', 7),
    'rvv-horner': ('horner', 6),
    'rvv-split': ('split', 6),
    'rvv-tail': ('tail', 5),
}
```

## 三方法对照

methods_for 为两种对照返回普通、Add 1 last 和 rvv-register。reference_for 选择 Add 1 last，不改变通用基线。 [执行 exp-register 或 exp-mixed](../../../../../../../../topic/common/rvv-math/exp/doc/run-command.md#对照数组和寄存器)。
