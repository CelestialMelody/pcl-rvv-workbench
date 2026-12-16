# 仅写回 XYZ

这个实现只更新三个坐标，保留原有第四分量。用 `TOPIC_VERSION=v1` 复跑。公开整云矩阵入口先按原流程准备目标云，在稠密且满足 `float` 和点布局条件时调用 `transformPointCloudXYZRVV`。该函数按 16 点分流。

```cpp
const std::size_t vl = __riscv_vsetvl_e32m2 (n - i);
```

每次根据剩余点数取一批，读取三个坐标向量、分行融合乘加、跨步写回 XYZ。运行 `perf-asm` 可核对这些指令。

[原文件](../../../../../../../../topic/common/transforms/transform-point-cloud/patch/v1/transforms.hpp.patch) · [实现教程](../../../../../../../topic/common/transforms/transform-point-cloud/tutorial.md)
