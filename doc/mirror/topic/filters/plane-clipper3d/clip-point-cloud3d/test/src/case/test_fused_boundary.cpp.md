# 消去与 64 点边界

`ClassifiesCancellationAtDispatchBoundary` 在 63、64 和 65 点上核对三组消去输入的完整下标。[原文件](../../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/test/src/case/test_fused_boundary.cpp)

## 构造可区分的点

```cpp
const Example examples[] = {
    {"ax", {below_one, 1, 0}, {above_one, -1, 0}, residual},
    {"by", {1, below_one, 0}, {-1, above_one, 0}, 0.0f},
    {"cz", {1, 0, below_one}, {-1, 0, above_one}, residual},
};
```

- `residual` 为 $-2^{-46}$，由略小于 1 的精确乘积与 −1 融合得到。
- Release 先独立计算 `b*y`，所以第二个例子的乘积先舍入到 1，与 −1 相消后为零。
- 每个消去位置的默认预期用于普通、向量整云与显式子集，长列表分别有 63、64、65 和 129 项。
- 阈值涵盖两个预期残差的等号和邻近单精度值。[运行与核对](../../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/test-command.md#平面与切换边界)
