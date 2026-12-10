# PCL RVV 研究参考

- 准备或排查本工作台的环境，从[构建依赖](../env/dependency/README.md)和[安装 PCL](../env/pcl/rvv.md)开始。验证现有主题时，使用[主题命令速查](../../README.md#工作台命令)。
- 追查早期工具链、第三方依赖和链接错误，打开[构建与环境索引](build/README.md)。
- 查找向量访存、掩码、尾部、浮点语义或反汇编线索，打开[RVV 技术索引](rvv/README.md)。
- 复核数学辅助函数的输入域、系数来源和误差，打开[数学函数索引](rvv/math/README.zh.md)。

## 来源与复用

- 本目录收录 PCL RVV 开发中用到的构建方法、指令算例和数值模型。历史案例说明设计动机及其适用条件。
- 当前主题的结果以所配置的 PCL 源码、本次构建、输入和实际执行范围为依据。正确性与实板测量的要求见[主题验证规则](../../.agents/skills/pcl-workbench-validation/SKILL.md)。
- 反余弦拟合、三维锐角验证和性能测量已有工作台入口。按[数学主题命令](../../topic/common/rvv-math/acos/doc/run-command.md)复核。
