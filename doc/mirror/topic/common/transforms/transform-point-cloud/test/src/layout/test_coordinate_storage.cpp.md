# 坐标区与独立成员

`CoordinateStorage` 在 15、16、17、33 点上检查原地和异地的两种复制标志。

```cpp
ASSERT_EQ(result[i].data[0], 3.25f);
ASSERT_EQ(result[i].data[1], 0.5f);
```

首点从 (−2, 3, 0) 变为 (3.25, 0.5, 3)。对独立坐标区，异地仅写坐标时三个具名成员保持输出的 201、202、203，其余情况保持输入的 101、102、103。前置标签点型的坐标从偏移 4 开始，标签由复制标志和写回方式决定。

`SeparateCoordinatesNonDense` 用 33 点检查普通路径。第 16 号点的具名 x 为 NaN，尽管数组内容有限，仍应保留输出准备后的值。相邻点和末点要正常变换。

[原文件](../../../../../../../../../topic/common/transforms/transform-point-cloud/test/src/layout/test_coordinate_storage.cpp) · [核对方法](../../../../../../../../../topic/common/transforms/transform-point-cloud/doc/test-command.md)
