# 有限方程拒绝后直接按索引重算

`TOPIC_VERSION=v6` 选择本补丁，`TOPIC_VERSION=pcl` 直接编译已接入源码。四个入口沿用前一版 64 行分块。索引重载的向量方程有限时，求解保护拒绝后，`retryPointToPlaneLLSIndexed` 新建零方程，按原配对顺序读取点指针[^patch]。

```cpp
if constexpr (std::is_same_v<PairRecords, pcl::Correspondences>) {
  src = &source[pairs[i].index_query];
  tgt = &target[pairs[i].index_match];
}
```

索引列表分别按 `pairs[i]`、`(*indices_tgt)[i]` 取点，只有源侧带索引时目标点用 `i`。每条配对通过共用的 `accumulatePointToPlaneLLSPair` 做有限性检查与普通累加。普通迭代器也调用此助手，并由外层循环推进两个迭代器。两条路径都以 `solvePointToPlaneLLSOrdinary` 补齐对称项并求逆。

[分流和计算说明](../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/tutorial.md#索引求解被拒绝时怎样重算) · [斜法线测试](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/test-command.md#斜法线近退化回归)

## 参考资料

[^patch]: [原补丁](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/patch/v6/transformation_estimation_point_to_plane_lls.hpp.patch)
