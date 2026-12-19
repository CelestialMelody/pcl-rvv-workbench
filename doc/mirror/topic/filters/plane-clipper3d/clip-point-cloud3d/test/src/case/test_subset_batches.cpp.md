# 显式子集跨批与别名

`ClipsExplicitSubsetBatches` 以 257 点云测试显式索引的追加、重复项、边界浮点值与分流门槛。[原文件](../../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/test/src/case/test_subset_batches.cpp)

## 构造预期序列

```cpp
const pcl::Indices prefix{7, 1, 64};
const pcl::Indices kept_points{1, 17, 33, 64, 128, 256};
```

平面系数为 `(1, 0, 0, -1)`。点 1 恰好在平面上，点 17 位于相邻的正侧，点 33 的 x 为正无穷且 y、z 有限。对含 NaN 或无穷 y、z 的点按实际乘加结果判定。预期结果先写入已有前缀，再逐项查固定的保留点号集合。五种列表长度覆盖 63、64、65、129 和 513 项，三种列表分别全保留、全剔除与混合命中。等长置换另查按列表次序输出。

`AppendsAliasedSubset` 在包含独立普通回退的补丁重放及当前直接源码的两个正确性模式运行，以同一容器传入两个索引参数，预期按原列表只遍历一次。用预留容量和初始未预留额外容量的情况分别核对扩容安全。[单项命令](../../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/test-command.md#显式索引跨批)
