# 整云按顺序追加

`AppendsInCloudOrder` 构造 257 点，在整云与显式子集两次调用中使用同一片云和平面。点 17 和 256 恰好满足 `2x - y + z/2 = 3`，其余保留点在正侧。[原文件](../../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/test/src/case/test_append_order.cpp)

## 输出前缀

```cpp
pcl::Indices clipped{101, 17};
clipper.clipPointCloud3D(cloud, clipped);
EXPECT_EQ(clipped, (pcl::Indices{101, 17, 17, 31, 32, 64, 127, 254, 256}));

const pcl::Indices subset{256, 18, 17, 31, 17};
clipped = {101, 17};
clipper.clipPointCloud3D(cloud, clipped, subset);
EXPECT_EQ(clipped, (pcl::Indices{101, 17, 256, 17, 31, 17}));
```

整云调用把跨批次的七个原下标按顺序添加到 `{101, 17}` 后。子集调用从同一前缀出发，排除 18 并按输入次序写入 256、17、31、17。两个断言都比较整个序列。[运行与核对](../../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/test-command.md#输出顺序和追加)
