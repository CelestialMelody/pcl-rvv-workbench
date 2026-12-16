# 扫描点云坐标测试

从主题 `verify` 提供的 `PCL_TRANSFORM_SCAN` 读取 PCL 的 `test/bun0.pcd`，检查 397 点的原始顺序和元数据。矩阵含一般旋转及平移。

每个输出坐标和对应的双精度行乘积之和比较。容差为四倍单精度机器精度乘该行所有项的绝对值之和，覆盖被测范围内的单精度运算舍入。

[原文件](../../../../../../../../../topic/common/transforms/transform-point-cloud/test/src/case/test_scan.cpp) · [扫描点云用例](../../../../../../../../../topic/common/transforms/transform-point-cloud/doc/test-command.md)
