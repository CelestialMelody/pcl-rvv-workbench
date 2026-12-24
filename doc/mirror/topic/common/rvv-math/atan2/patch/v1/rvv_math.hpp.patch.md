# Split-17 向量函数补丁

[原补丁](../../../../../../../../topic/common/rvv-math/atan2/patch/v1/rvv_math.hpp.patch) · [验证命令](../../../../../../../../topic/common/rvv-math/atan2/doc/run-command.md#验证寄存器接口补丁)

补丁向构建副本中已有的 `rvv_math.hpp` 添加 Split-17 函数，沿用头文件的条件编译和命名空间。测试每次加载 vl 对分量，传给 `pcl::atan2_RVV_f32m2`，再写回 vl 个角。九个系数按单精度十六进制常量保存。两组融合乘加分别算出偶次与奇次部分，再合并。

```cpp
const auto p = __riscv_vfmacc(even, z, odd, vl);
auto r = __riscv_vfmul(t, p, vl);
```

以 (2,1) 为例，t 为 0.5，z 为 0.25。乘回 t 后的小角约为 0.463648 rad。交换补偿使输出约为 1.107149 rad。无穷和 NaN 按通道处理。与实验数组版本的区别见[补丁说明](../../../../../../../../topic/common/rvv-math/atan2/patch/README.md)。
