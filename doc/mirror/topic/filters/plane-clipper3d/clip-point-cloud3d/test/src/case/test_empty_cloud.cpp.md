# 空云保留输出

`LeavesOutputForEmptyCloud` 以空输入测试短云普通路径。[原文件](../../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/test/src/case/test_empty_cloud.cpp)

## 已有下标

```cpp
pcl::Indices clipped{2, 1};
clipper.clipPointCloud3D(cloud, clipped);
EXPECT_EQ(clipped, (pcl::Indices{2, 1}));
```

调用入口时已有两个下标。测试比对调用后的完整序列，清空输出会失败。[运行与核对](../../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/test-command.md#输出顺序和追加)
