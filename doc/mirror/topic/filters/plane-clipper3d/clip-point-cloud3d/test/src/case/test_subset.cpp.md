# 显式子集的顺序和重复项

`AppendsSubsetInItsOwnOrder` 对 130 点云传入一个乱序子集。[原文件](../../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/test/src/case/test_subset.cpp)

## 按给定次序写出

```cpp
pcl::Indices clipped{7, 8};
clipper.clipPointCloud3D(cloud, clipped, subset);
```

子集为 `{129, 4, 12, 4, 0}`。平面负侧的 12 被排除，普通模式和先判断显式子集再决定是否向量化的实现都保留两次处于舍入边界的 4，最终得到 `{7, 8, 129, 4, 4, 0}`。先尝试向量入口再判断子集的实现改变了常量折叠，运行时的融合乘加使两次点 4 都落选，结果为 `{7, 8, 129, 0}`。前缀保持 `{7, 8}`。[运行与核对](../../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/test-command.md#子集点布局和虚函数)
