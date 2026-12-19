# FPFH 加权补丁

从普通加权基线出发，各候选按文件保存可独立应用的源码差异。[构建与复验命令](../doc/run-command.md#选择构建版本)

| 实现行为 | 构建选择 | 补丁 |
| --- | --- | --- |
| 三段各 11 箱的专用向量加权 | `v1` | [声明](v1/fpfh.h.patch) · [实现](v1/fpfh.hpp.patch) |
| 统一入口、逐邻居有序归约贡献 | `v2` | [声明](v2/fpfh.h.patch) · [实现](v2/fpfh.hpp.patch) |
| 统一入口、按箱块在寄存器内累加 | `v3`（当前默认及已接入） | [声明](v3/fpfh.h.patch) · [实现](v3/fpfh.hpp.patch) |

三段实际列数确定通用助手的分段偏移和向量批长度。寄存器内累加实现对每段、每箱块保持 float 箱值和 double 贡献累计，遍历邻居后归约。两种统一实现均在合法布局与索引条件下处理所有正箱数组合。[当前实现教程](../../../../doc/topic/features/fpfh/tutorial.md) · [成果报告](../../../../doc/topic/features/fpfh/report.md) · [固定箱数的历史实现](../../../../doc/topic/features/fpfh/fixed-11-bins/tutorial.md)

工作台可以从 `9b98b6ec1` 的普通加权基线生成各候选，也可以从已接入寄存器内累加的 PCL 源码在构建副本中撤下已接入补丁后生成。`TOPIC_VERSION=v0` 验证普通计算，`TOPIC_VERSION=pcl` 直接复验配置指定的 PCL 源码。历史源码仍采用专用分流时，设置 `TOPIC_ADOPTED_PATCH_VERSION=v1` 以识别其已接入的实现。当前原生测试直接从 PCL 源树读取。[测试来源与复跑](../doc/test-command.md)
