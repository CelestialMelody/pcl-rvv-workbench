# 在固定上游恢复共享数学文件

[原文件](../../../../../../../topic/common/rvv-math/log/baseline/upstream.patch) · [运行入口](../../../../../../../topic/common/rvv-math/log/doc/run-command.md#验证寄存器接入) · [补丁顺序](../../../../../../../topic/common/rvv-math/log/patch/README.md)

只有指定上游同时缺少共享数学头和测试源时，`verify-patch` 才在构建目录应用这份前置补丁。它创建含 acos、锐角与 atan2 的数学头，恢复六项原生用例，补充头文件安装清单和测试源登记。测试登记中的关键行是

```cmake
FILES test_common.cpp test_rvv_math.cpp
```

前置补丁内没有 log。若单独在这个起点运行 log 筛选，应找不到用例。本题的两个 v1 增量应用后才有三项新测试。已有共享文件的源码不能再叠加此文件。
