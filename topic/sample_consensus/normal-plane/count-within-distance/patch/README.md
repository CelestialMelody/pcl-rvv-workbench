# 法线平面计数的版本补丁

复跑时，所选 PCL 源码应提供[按字段间距选择指令的索引加载助手](../../../../../doc/topic/common/rvv-point-kernel/tutorial.md#索引加载的字节偏移)。如果同名入口固定逐字段加载，程序可能通过数值测试却缺少预期的分段指令。

默认补丁以已接入 RVV 计数的 PCL 为起点。Make 为 RVV 模式在 `pcl-overlay/` 中准备法线平面实现和共用数学头。复验已接入的源码时选 `COUNT_VERSION=pcl`。[源码选择](../doc/run-command.md#选择计数版本) · [补丁工作流程](../../../../../.agents/skills/pcl-workbench-layout/references/pcl-patch.md)

## 计数内核与基类点距

- `sac_model_normal_plane.h` 声明计数使用的内核模板，原入口继续通过同一个 RVV 成员分流。[公开头补丁](v4/sac_model_normal_plane.h.patch)
- `impl/sac_model_normal_plane.hpp` 先在编译期筛选点型，进入内核后按整次调用的条件提前退出。通过后用一个向量循环读取点和法线、比较残差并累加。[法线平面实现头补丁](v4/sac_model_normal_plane.hpp.patch)
- `impl/rvv_math.hpp` 增加向量对标量方向的锐角重载。它直接使用三个平面系数，用掩码限定有限点积的截断范围，并复用同一多项式。[公共数学头补丁](v4/rvv_math.hpp.patch)

## 历史补丁构建

按[复跑历史计数](../doc/run-command.md#复跑历史计数)从当前 PCL 在临时目录准备两份输入。各版本都沿用当前的点字段头、测试源和点云。构建时普通侧直接读取所选 `PCL_SOURCE`，RVV 侧在此基础上重放一组补丁。V0 只构建普通计数。

| `COUNT_VERSION` | 模型起点 | RVV 数学头 |
| --- | --- | --- |
| `v1` | `initial` 中首次接入计数前的四个模型头 | `initial` 中的双向量锐角函数 |
| `v2`、`v3` | `base` 中已有向量计数，尚未拆出独立内核 | 各版数学补丁加入标量方向重载 |
| `v4`（默认） | 当前 PCL，构建时撤下并重放 V4 | V4 数学补丁加入标量方向重载 |
| `pcl` | 当前 PCL，直接编译 | 当前公共数学头 |

- [共同起点](../doc/run-command.md#还原-v2-和-v3-的共同起点)从当前源码副本依次撤下[选点 V3](../../select-within-distance/patch/README.md)和计数 V4。第二步同时还原 `rvv_math.hpp`。V2 根据调用规模与字段布局选择读法，V3 只根据布局选择。[规模分流实验](../../../../../doc/topic/sample_consensus/normal-plane/count-within-distance/deferred/size-based-normal-load.md)
- [V1 起点](../doc/run-command.md#还原-v1-的四个模型头)在上述副本上另行替换 `sac_model_plane` 和 `sac_model_normal_plane` 两组声明与实现。当前 V1 补丁使用 `XYZFields` 和 `NormalFields`，旧提交中的公共头无法提供这套接口。V1 分别读取三个法线分量，并向锐角函数传入向量形式的平面方向。[计数声明](v1/sac_model_normal_plane.h.patch) · [基类点距](v1/sac_model_plane.h.patch) · [计数实现](v1/sac_model_normal_plane.hpp.patch)
- V2 和 V3 的补丁各自对 `base` 生效。将现行 V1 的结果继续叠加 V2 或 V3 会遇到不同的坐标加载代码。重放版本只还原对应算法，原始样本仍按采集时的实现解读。[点字段补丁](../../../../common/rvv-point-kernel/patch/README.md) · [数学补丁](../../../../common/rvv-math/acos/patch/README.md)
