# 坐标布局和分开写回

在实例化向量读写前核对记录对齐、步长、坐标区起点及 XYZ 和 `data` 的对应关系。紧凑点型通过局部数组调用普通变换。用 `TOPIC_VERSION=v4` 复跑。

```cpp
std::memcpy (coordinates, point.data, 3 * sizeof (float));
tf.se3 (coordinates, coordinates);
std::memcpy (cloud_out[i].data, coordinates, sizeof (coordinates));
```

满足向量条件时分别写出 XYZ 和齐次分量，作为四字段写回的对照。

[原文件](../../../../../../../../topic/common/transforms/transform-point-cloud/patch/v4/transforms.hpp.patch) · [核对方法](../../../../../../../topic/common/transforms/transform-point-cloud/tutorial.md)
