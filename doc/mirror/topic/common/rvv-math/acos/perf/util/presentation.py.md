# 生成角度报告和分组折线

- `report` 以真实采样方法名呈现耗时、误差与配对比值，详表追加逐轮值。
- `plot` 读取 `plot.toml`，从逐轮耗时或同轮比值取中位数和范围。函数从采样记录中的 VLEN 计算段长，由共享的 `save_boundary_scaling_plot()` 选择边界档位与二次幂规模。左右子图共用纵轴，左侧分别显示点和误差棒，右侧以实际坐标连接二次幂。两个版式经工作台共用入口导出。
- 原始批次重绘时按样本里的方法名显示，当前批次沿用源码方法名。由根运行 `make plot TOPIC=common/rvv-math/acos` 导出 PNG、SVG、PDF。

[原文件](../../../../../../../../topic/common/rvv-math/acos/perf/util/presentation.py) · [源码教程](../../../../../../../topic/common/rvv-math/acos/tutorial.md) · [运行命令](../../../../../../../../topic/common/rvv-math/acos/doc/run-command.md) · [文件索引](../../README.md)
