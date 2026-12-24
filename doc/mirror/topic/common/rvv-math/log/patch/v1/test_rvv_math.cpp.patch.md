# 怎样发现特殊位置污染正常结果

[原文件](../../../../../../../../topic/common/rvv-math/log/patch/v1/test_rvv_math.cpp.patch) · [运行入口](../../../../../../../../topic/common/rvv-math/log/doc/run-command.md#验证寄存器接入) · [补丁顺序](../../../../../../../../topic/common/rvv-math/log/patch/README.md)

`computeLog` 在输入末尾之外多分配一项，检查哨兵后再返回。顺序用例查各次幂与切换点的相邻 float。混合用例在末批放入负零。标志用例只改变第四项。

```cpp
const std::array<float, 4> x{tiny, large, 1.f, last};
```

last 为 1 时，最大数不应溢出。last 为 −0 时只应新增除零，换成 −2 则应新增无效操作。用例在比较浮点值之前读取标志，并先恢复原有环境。另查其余数学测试，当前共九项，防止共享头改动破坏已有入口。
