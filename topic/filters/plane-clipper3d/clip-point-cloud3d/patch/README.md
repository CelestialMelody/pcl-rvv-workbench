# 平面点云裁剪补丁

各补丁均从普通 PCL 基线独立生成。当前 PCL 接入整云与显式索引子集分流及 Standard 回退，工作台默认使用 `TOPIC_VERSION=v4` 重放，从已接入状态恢复原始普通基线再应用所选补丁。[选择版本](../doc/run-command.md#选择实现和检查配置) · [构建入口](../Makefile)

| 裁剪方式 | 参数值 | 核对重点 |
| --- | --- | --- |
| [原始整云分流，逐字段读取](v1/plane_clipper3D.hpp.patch) | `v1` | 保留原研究实现及已知差异 |
| [增加回退检查，逐字段读取](v2/plane_clipper3D.hpp.patch) | `v2` | 保护派生类、对齐和 Release 判据 |
| [整云按布局读取](v3/plane_clipper3D.hpp.patch) | `v3` | 相邻字段合读，复跑逐字段与分段读取的对照 |
| [整云与显式索引子集分发](v4/plane_clipper3D.hpp.patch) · [类声明](v4/plane_clipper3D.h.patch) | `v4`（默认，已接入） | 子集 64 项起索引加载，`clipPointCloud3DStandard` 统一普通回退 |

[复跑 V3 与 V4](../doc/run-command.md#比较整云和显式子集)时，输入均为已接入 V4 的当前 PCL。V3 表示整云算法，现行补丁已适配 `XYZMembers`。旧接口时期的整云实现头与这份补丁的上下文不同，不能直接用作撤下 V3 的输入。

V1 保留原研究实现的算法行为。含回退保护的逐字段读点实现与按布局整云读点实现分别保留，以复跑读法的实测对照。显式索引加载与独立 Standard 回退合为当前已接入实现，完整差异包含类声明和实现头。各向量实现先算 `b*y`，再依次融合加入 `a*x` 和 `c*z`，工作台沿用目标 Release 浮点融合设置。

当前公开入口选择整云和索引子集 RVV 助手，对不符合条件的合法输入调用 `clipPointCloud3DStandard`。非别名索引沿用原范围遍历，别名输入按原列表长度逐项追加。普通侧与 RVV 侧均使用所选版本的同一源码副本，普通侧关闭 `__RVV10__`。直接复验当前 PCL 时选择 `TOPIC_VERSION=pcl`。[回归测试](../doc/test-command.md) · [子集运行命令](../doc/run-command.md#显式索引子集)

- [原始整云分流](../../../../../doc/mirror/topic/filters/plane-clipper3d/clip-point-cloud3d/patch/v1/plane_clipper3D.hpp.patch.md)
- [增加回退检查的逐字段对照](../../../../../doc/mirror/topic/filters/plane-clipper3d/clip-point-cloud3d/patch/v2/plane_clipper3D.hpp.patch.md)
- [整云按布局读点](../../../../../doc/mirror/topic/filters/plane-clipper3d/clip-point-cloud3d/patch/v3/plane_clipper3D.hpp.patch.md)
- [子集向量读取、普通成员和分发](../../../../../doc/mirror/topic/filters/plane-clipper3d/clip-point-cloud3d/patch/v4/plane_clipper3D.hpp.patch.md)
- [独立普通成员的类声明](../../../../../doc/mirror/topic/filters/plane-clipper3d/clip-point-cloud3d/patch/v4/plane_clipper3D.h.patch.md)
