# 数组接口和方法身份

[原文件](../../../../../../../topic/common/rvv-math/exp/experiment/exp.hpp) · [运行步骤](../../../../../../../topic/common/rvv-math/exp/doc/run-command.md)

测试与性能程序传入独立输入、输出指针及元素数。零项不访问数组。普通模式只返回标准库循环，RVV 模式只接受五个显式方法。scalar 在两种构建中均可按对应顺序复算。

```cpp
using Operation = void (*)(const float *, float *, std::size_t);
Operation operation(Method);
float scalar(Method, float);
std::size_t vector_lanes();
```
