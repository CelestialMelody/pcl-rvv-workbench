# 原地坐标写回测试

把同一朵 35 点组织云传给输入和输出，两个复制标志分别运行。

```cpp
pcl::transformPointCloud(cloud, cloud, matrix(), copy_all_fields);
```

样例第一个点的原始 x 是 −2，输出 x 是 3.25，输出 y 必须为 0.5。逐点查原输入算出的结果，可识别覆盖原 x 后才计算 y 的错误，同时核对强度、元数据和存储地址。

[原文件](../../../../../../../../../topic/common/transforms/transform-point-cloud/test/src/case/test_in_place.cpp) · [单项测试](../../../../../../../../../topic/common/transforms/transform-point-cloud/doc/test-command.md)
