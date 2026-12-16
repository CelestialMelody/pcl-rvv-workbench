# 单倍寄存器组三字段跨步加载

[测试源文件](../../../../../../../../topic/common/rvv-point-kernel/test/src/case/test_strided_load3_m1.cpp)用 17 行、每行 5 个浮点数的数组模拟点记录。每行占 20 字节。第 0 列留作前缀，检查加载时是否加上了首字段偏移。

```cpp
  checkStridedTriple<1, 2, 3>();
  checkStridedTriple<1, 3, 4>();
  checkStridedTriple<3, 2, 1>();
```

第 2 行的五个值为 20、21、22、23、24。三个调用在这一行应依次读到 (21, 22, 23)、(21, 23, 24)、(23, 22, 21)。如果无条件从首字段起连读，第二组会把 22 错当成 23。

批长由 `__riscv_vsetvl_e32m1` 决定。向量位宽为 256 位时，每批最多处理 8 行。测试按实际批长前进，用 `EXPECT_EQ` 逐通道比较三个向量和原数组中对应的值，覆盖最后的短批。[单项命令与结果](../../../../../../../../topic/common/rvv-point-kernel/doc/test-command.md#三字段加载与写回)
