# 恢复公共数学头的已有内容

[原文件](../../../../../../../topic/common/rvv-math/exp/baseline/upstream.patch) · [验证步骤](../../../../../../../topic/common/rvv-math/exp/patch/README.md)

仅在固定上游缺少共享文件时重建。除这处测试登记，还原头文件安装清单、三种既有数学运算和六个原生用例。对已有数学头的 PCL 只审阅两份局部补丁。

```diff
+PCL_ADD_TEST(common_common test_common
+             FILES test_common.cpp test_rvv_math.cpp
+             LINK_WITH pcl_gtest pcl_common)
```
