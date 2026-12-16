# 整云点到平面最小二乘补丁

各补丁分别应用于同一份普通 PCL 源码。按要复现的计算方式选择 `TOPIC_VERSION`，默认先投影、再用双精度累加和求解。

| 计算方式 | 参数值 | 可独立检查的行为 |
| --- | --- | --- |
| 普通 PCL | `v0` | 双迭代器基线 |
| [单精度分块累加](v1/transformation_estimation_point_to_plane_lls.hpp.patch) | `v1` | 浮点部分和溢出、近退化求解偏差 |
| [合并有限性、列缩放与求解检查](v2/transformation_estimation_point_to_plane_lls.hpp.patch) | `v2` | 近退化时退回普通迭代器 |
| [将方程乘积、通道累加及归约扩宽到双精度](v3/transformation_estimation_point_to_plane_lls.hpp.patch) | `v3` | 保留单精度会丢失的微小贡献 |
| [单精度先投影、双精度累加和求解，按布局读取坐标](v4/transformation_estimation_point_to_plane_lls.hpp.patch) | `v4`（默认） | 68 对点恢复已知变换，相邻坐标按普通实现验收 |

- 加入求解检查后仍保留单精度块内累加，适合区分求解保护和提高累加精度各自的作用。
- 扩宽累加的对照实现保留先作坐标差的单精度建行顺序，适合复现投影抵消问题。
- 先投影的实现在目标构建中先计算 y 项，再融合 x 项和 z 项，最后减去源点的三个贡献。
- 双精度建行的取舍见[精度对照](../../../../../doc/topic/registration/point-to-plane-lls/estimate-rigid-transformation/deferred/row-precision.md)。
- 逐级复跑见[行为对照](../doc/test-command.md#逐版对照)。

## 实现来源

- 公开声明位于 PCL 源码树的 `registration/include/pcl/registration/transformation_estimation_point_to_plane_lls.h`。
- 模板实现位于同一目录的 `impl/transformation_estimation_point_to_plane_lls.hpp`。
- 按布局读取坐标的实现依赖 PCL 的 `common/include/pcl/rvv_point_load.h` 与 `impl/rvv_point_load.hpp` 中的 `pcl::rvv_load::strided_load3_f32m1`。先准备含该接口的公共头，再应用整云实现头补丁。[公共接口补丁](../../../../common/rvv-point-kernel/patch/README.md)
- 单精度分块累加、加入求解检查和扩宽累加的三个对照都逐字段读取坐标。
- 候选构建从对应版本的 `pcl-overlay/registration/include/` 读取实现头。
- `TOPIC_VERSION=pcl` 直接读取 `PCL_SOURCE` 中已经应用补丁的实现头。
- 已应用补丁时，复跑版本补丁会用 `TOPIC_ADOPTED_PATCH_VERSION` 在构建副本内恢复普通基线。[隔离副本复验](../doc/run-command.md#隔离副本复验) · [补丁流程](../../../../../doc/workflow/pcl-patch.md)
