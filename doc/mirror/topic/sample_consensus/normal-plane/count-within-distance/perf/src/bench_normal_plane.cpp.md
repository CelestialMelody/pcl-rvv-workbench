# 公开计数性能驱动

本入口服务 `count-contiguous`、`count-ordered`、`count` 和 `nan-tail`。共同输入生成后，计时的调用包装进入 `SampleConsensusModelNormalPlane::countWithinDistance()`，包含模型参数检查和实际分流。以下是 `normal_plane_count_call()` 的返回语句。[驱动源码](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/perf/src/bench_normal_plane.cpp) · [采样命令](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/doc/run-command.md#新建板卡采样)

```cpp
return model.PclModel::countWithinDistance(plane, threshold);
```

用 `noipa` 保留每次调用，便于在反汇编确认实际路径及计时边界。普通和 RVV 两侧用同一共享逻辑检查计数与样本。[共享计时逻辑](../include/bench_normal_plane.hpp.md) · [反汇编检查](../util/inspect_binary.py.md)
