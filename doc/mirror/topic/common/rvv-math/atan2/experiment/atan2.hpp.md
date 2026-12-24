# 输入与方法

[原文件](../../../../../../../topic/common/rvv-math/atan2/experiment/atan2.hpp) · [运行入口](../../../../../../../topic/common/rvv-math/atan2/doc/run-command.md)

性能程序选定函数后才计时。输入依次给 y、x 的连续起始地址，输出不重叠，第三项为元素数。

```text
using Operation = void (*)(Input, float *, std::size_t);
```
