# 平面整云裁剪补丁

三种实现均从普通 PCL 的 `filters/include/pcl/filters/impl/plane_clipper3D.hpp` 独立生成。用 `TOPIC_VERSION` 选择下表中的实现。[选择版本](../doc/run-command.md#选择实现和检查配置) · [构建入口](../Makefile)

| 裁剪方式 | 参数值 | 核对重点 |
| --- | --- | --- |
| [原始整云分流，逐字段读取](v1/plane_clipper3D.hpp.patch) | `v1` | 复现原有整云向量路径 |
| [增加回退检查，逐字段读取](v2/plane_clipper3D.hpp.patch) | `v2` | 保护派生类、未对齐点型及显式子集 |
| [增加回退检查，按布局读取](v3/plane_clipper3D.hpp.patch) | `v3`（默认） | 相邻合读，有间隔时逐字段读取，与已接入的 PCL 一致 |

三种实现都先算 `b*y`，再依次融合加入 `a*x` 和 `c*z`。工作台沿用目标 Release 的乘加设置。原始整云分流的测试记录已知行为差异，增加回退检查后要求整云和显式子集都与普通实现逐项一致。[回归测试](../doc/test-command.md)

- [原始整云分流](../../../../../doc/mirror/topic/filters/plane-clipper3d/clip-point-cloud3d/patch/v1/plane_clipper3D.hpp.patch.md)
- [增加回退检查的逐字段对照](../../../../../doc/mirror/topic/filters/plane-clipper3d/clip-point-cloud3d/patch/v2/plane_clipper3D.hpp.patch.md)
- [按布局读点](../../../../../doc/mirror/topic/filters/plane-clipper3d/clip-point-cloud3d/patch/v3/plane_clipper3D.hpp.patch.md)
