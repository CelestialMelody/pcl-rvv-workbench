# 字段复制测试

`OrganizedCopyAllFields` 对 7×5 点云调用 `copy_all_fields=true`，逐点查强度等于输入，并核对 XYZ 和云元数据。`NoCopyReusesDestination` 用 `copy_all_fields=false` 分别检查空输出和已有 19 个强度为 −7 的点。

```cpp
EXPECT_EQ(output[i].intensity, i < prefix ? -7.0f : pcl::PointXYZI{}.intensity);
```

断言能区分复制了输入强度、擦掉原有目标强度和新建了默认点。

[原文件](../../../../../../../../../topic/common/transforms/transform-point-cloud/test/src/case/test_copy_all_fields.cpp) · [单项测试](../../../../../../../../../topic/common/transforms/transform-point-cloud/doc/test-command.md)
