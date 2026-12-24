# 球模型计数补丁

复跑时，所选 PCL 源码应提供[按字段间距选择指令的索引加载助手](../../../../../doc/topic/common/rvv-point-kernel/tutorial.md#索引加载的字节偏移)。如果同名入口固定逐字段加载，程序可能通过数值测试却缺少预期的分段指令。

- 默认按点型选择索引读法，按普通路径的顺序累加平方项（`TOPIC_VERSION=v5`）。[构建来源](../doc/run-command.md#核对构建来源)
- 已接入优化的源码可用 `TOPIC_VERSION=pcl` [直接编译](../doc/run-command.md#直接复验-pcl-源码)。
- 允许自动向量化的普通模式直接读取当前 PCL 头文件。
- 选择补丁版本时，显式 RVV 模式从隔离副本读取所选版本的头文件。

| 计数实现 | `TOPIC_VERSION` | 头文件 |
| --- | --- | --- |
| 由项目宏选择 PCL 的普通或 RVV 计数 | `pcl` | PCL 源码 |
| 当前 PCL 的普通 C++ 实现 | `v0` | PCL 源码 |
| 逐字段按索引取数，单精度球壳界限，比较掩码后计数 | `v1` | [声明](v1/sac_model_sphere.h.patch)与[实现](v1/sac_model_sphere.hpp.patch) |
| 用双精度计算球壳界限后转成单精度 | `v2` | [声明](v2/sac_model_sphere.h.patch)与[实现](v2/sac_model_sphere.hpp.patch) |
| 双精度界限，入口检查点型和偏移，按 x、y、z 累加 | `v3` | [声明](v3/sac_model_sphere.h.patch)与[实现](v3/sac_model_sphere.hpp.patch) |
| 逐字段读取，按 z、y、x 累加 | `v4` | [声明](v4/sac_model_sphere.h.patch)与[实现](v4/sac_model_sphere.hpp.patch) |
| 按 z、y、x 累加，相邻 XYZ 按索引分段读取，有间隔时逐字段读取 | `v5` | [声明](v5/sac_model_sphere.h.patch)与[实现](v5/sac_model_sphere.hpp.patch) |

- 每种 RVV 实现各有两份补丁，从同一基线依次应用声明补丁和实现补丁。
- `TOPIC_ADOPTED_PATCH_VERSION` 默认识别已按布局选择读法的源码（`v5`）。[^overlay]
- 若隔离副本已含其他版本，按实际应用的版本设置此参数。
- 工作台在构建副本还原已含补丁，再应用 `TOPIC_VERSION`。[^overlay]

- 按布局读取与从 z 累加的[声明说明](../../../../../doc/mirror/topic/sample_consensus/sphere/count-within-distance/patch/v5/sac_model_sphere.h.patch.md) · [实现说明](../../../../../doc/mirror/topic/sample_consensus/sphere/count-within-distance/patch/v5/sac_model_sphere.hpp.patch.md)
- 逐字段读取与从 z 累加的[声明说明](../../../../../doc/mirror/topic/sample_consensus/sphere/count-within-distance/patch/v4/sac_model_sphere.h.patch.md) · [实现说明](../../../../../doc/mirror/topic/sample_consensus/sphere/count-within-distance/patch/v4/sac_model_sphere.hpp.patch.md)
- 单精度界限的[声明说明](../../../../../doc/mirror/topic/sample_consensus/sphere/count-within-distance/patch/v1/sac_model_sphere.h.patch.md) · [实现说明](../../../../../doc/mirror/topic/sample_consensus/sphere/count-within-distance/patch/v1/sac_model_sphere.hpp.patch.md)
- 双精度界限的[声明说明](../../../../../doc/mirror/topic/sample_consensus/sphere/count-within-distance/patch/v2/sac_model_sphere.h.patch.md) · [实现说明](../../../../../doc/mirror/topic/sample_consensus/sphere/count-within-distance/patch/v2/sac_model_sphere.hpp.patch.md)
- 点型检查与从 x 累加的[声明说明](../../../../../doc/mirror/topic/sample_consensus/sphere/count-within-distance/patch/v3/sac_model_sphere.h.patch.md) · [实现说明](../../../../../doc/mirror/topic/sample_consensus/sphere/count-within-distance/patch/v3/sac_model_sphere.hpp.patch.md)

## 索引分段读取的分组变体

默认 m2 使用上表两份 V5 补丁。可选 `SPHERE_LMUL=m1` 在重放 V5 后追加[分组补丁](v5/m1/group.patch)，仅供该组构建副本使用。新增的两个 common 头副本与球模型声明和实现一起生效。[选择、计时与复算](../doc/run-command.md#v5-分组对照)

## 参考资料

[^overlay]: [补丁与源码来源流程](../../../../../.agents/skills/pcl-workbench-layout/references/pcl-patch.md)
