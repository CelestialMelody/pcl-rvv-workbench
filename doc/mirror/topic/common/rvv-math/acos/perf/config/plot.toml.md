# 角度实测的折线配置

- 由 `make plot TOPIC=common/rvv-math/acos` 从 `presentation.py` 读取。 `series` 按源码方法名设置颜色和点形。 `plot` 选择用哪些方法、哪种纵轴及是否需要基线。
- `baseline-latency` 只画普通双精度 acos 基线和参考 Powell 六系数。 `baseline-speedup` 单列两者的配对比值。 `powell-count` 比较 5 和 8 个系数，`same-count` 单独看同为 6 个系数的角度 LP。
- 展示脚本为边界图提供等距档位，为规模图提供真实对数横轴。两边用十进制显示实际规模。基准加速比用线性纵轴，棒端为逐轮观测范围。修改配置后，以同一个 `RUN_ID` 重绘。

[原文件](../../../../../../../../topic/common/rvv-math/acos/perf/config/plot.toml) · [源码教程](../../../../../../../topic/common/rvv-math/acos/tutorial.md) · [运行命令](../../../../../../../../topic/common/rvv-math/acos/doc/run-command.md) · [文件索引](../../README.md)
