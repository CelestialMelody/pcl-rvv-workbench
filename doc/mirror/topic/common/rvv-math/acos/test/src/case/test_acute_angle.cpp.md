# 锐角输入合同测试

- `UnitVectors` 用已归一化向量比较同一截断点积的长精度 acos、独立三维几何角和当前 PCL 普通角度，由此区分多项式误差和点积舍入。
- `NonUnitAndInvalid` 选取不同尺度、零向量、NaN 与无穷，核对这些输入的实测语义。可用 `TEST_FILTER=AcuteAngle.*` 从根再跑。

[原文件](../../../../../../../../../topic/common/rvv-math/acos/test/src/case/test_acute_angle.cpp) · [源码教程](../../../../../../../../topic/common/rvv-math/acos/tutorial.md) · [运行命令](../../../../../../../../../topic/common/rvv-math/acos/doc/run-command.md) · [文件索引](../../../README.md)
