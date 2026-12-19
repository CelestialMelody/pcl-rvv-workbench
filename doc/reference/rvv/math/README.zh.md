# RVV 数学函数参考

## 选择语义和证据

1. 先按[数学向量化总则](std-math-vectorization.zh.md#2-两类语义合同)明确输入域、特殊值和回退条件，确定采用标准数学库语义或有限域近似。
2. 要比较系数时，按[求系数与误差验证](remez-coeffs.zh.md)选择 Remez（交换法）、线性规划或 Sollya，记录拟合区间、优化目标和实际使用的系数。
3. 阅读具体函数时，从约化、核函数到完整返回值核对误差。用 QEMU（仿真器）检查正确性和执行路径，在目标板卡上测量耗时。[主题验证规则](../../../../.agents/skills/pcl-workbench-validation/SKILL.md#性能测量与测试接入)

## 当前主题

- `common/rvv-math/acos` 提供反余弦拟合、单列 `acos`、三维锐角和法线平面夹具的正确性检查。板卡性能程序覆盖单列 `acos` 与三维锐角。[主题命令](../../../../topic/common/rvv-math/acos/doc/run-command.md) · [成果报告](../../../topic/common/rvv-math/acos/report.md)
- `atan2`、`expf`、`logf` 和 `sinf/cosf` 的页面用于查找数学方案、输入限制和拟定用例。当前工作台的数学主题仅提供上述反余弦和三维锐角入口。

## 函数案例

- [`atan2` 的比值约化与象限重构](atan2-RVV.zh.md)包括 Hastings 奇次多项式和多个系数候选。
- [`expf` 的 `ln2` 约化与指数重构](expf-RVV.zh.md)说明相对误差目标、Remez/Taylor 对照和正常范围限制。
- [`logf` 的指数拆分与尾数近似](logf-RVV.zh.md)说明次正规数缩放、`log1p` 多项式和特殊值。
- [`acos` 与三维向量锐角](getAcuteAngle3DRVV.zh.md)从 `getAcuteAngle3D` 调用条件解释 `sqrt(1-x) * Q(1-x)`。
- [有界 `sinf/cosf` 原型](sincos-RVV.zh.md)说明共享约化、过零点误差、调用方冒烟测试（最小接入检查）和接入状态。

## 文档归属

- 各函数页说明模型、系数和特殊值。当前主题的命令、源码教程和实测结果按[工作台文档约定](../../../../.agents/skills/pcl-workbench-authoring/SKILL.md#主题文档的四个入口)维护。
- 调用方文档链接到辅助函数，说明输入域、回退条件和下游误差。
