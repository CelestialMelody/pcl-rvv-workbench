# 运行时单精度系数

[原文件](../../../../../../../topic/common/rvv-math/exp/experiment/exp_coefficients.hpp) · [运行步骤](../../../../../../../topic/common/rvv-math/exp/doc/run-command.md)

系数按幂次升序。三条六次链共用本表，七次保存原 PCL RVV 的相对误差交换法快照，许可在头部。make fit 对照十六进制位模式，FrozenValues 检查目标编译器实际读到的值。

```cpp
inline constexpr float six[] = {
    0x1p+0f, 0x1p+0f, 0x1p-1f, 0x1.5554a4p-3f, 0x1.555688p-5f,
    0x1.122f80p-7f, 0x1.6b6e46p-10f};
```
