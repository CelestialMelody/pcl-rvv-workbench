# 点到平面最小二乘补丁

各补丁分别应用于同一份普通 PCL 源码。按要复现的计算方式选择 `TOPIC_VERSION`，默认先投影、再用双精度累加和求解。

| 计算方式 | 参数值 | 可独立检查的行为 |
| --- | --- | --- |
| 普通 PCL | `v0` | 双迭代器基线 |
| [单精度分块累加](v1/transformation_estimation_point_to_plane_lls.hpp.patch) | `v1` | 浮点部分和溢出、近退化求解偏差 |
| [合并有限性、列缩放与求解检查](v2/transformation_estimation_point_to_plane_lls.hpp.patch) | `v2` | 近退化时退回普通迭代器 |
| [将方程乘积、通道累加及归约扩宽到双精度](v3/transformation_estimation_point_to_plane_lls.hpp.patch) | `v3` | 保留单精度会丢失的微小贡献 |
| [单精度先投影、双精度累加和求解，按布局读取坐标](v4/transformation_estimation_point_to_plane_lls.hpp.patch) | `v4`（整云对照） | 68 对点恢复已知变换，相邻坐标按普通实现验收 |
| [分块取对并构建连续行缓冲区](v5/transformation_estimation_point_to_plane_lls.hpp.patch) | `v5`（重算对照） | 四个重载每块只建行一次，索引配对直接读点号，保留双精度求解保护 |
| [有限方程被拒绝时直接按原点号重算](v6/transformation_estimation_point_to_plane_lls.hpp.patch) | `v6`（默认） | 三个索引重载复用普通逐对公式和求逆逻辑，省去重算时复制索引 |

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
- 已应用补丁时，复跑版本补丁会用 `TOPIC_ADOPTED_PATCH_VERSION` 在构建副本内恢复普通基线。[隔离副本复验](../doc/run-command.md#隔离副本复验) · [补丁流程](../../../../../.agents/skills/pcl-workbench-layout/references/pcl-patch.md)


## 分块建行与索引配对

- 整云和索引入口共享行缓存。四条路径每块最多处理 64 对，建一次行并缓存七个字段，共 1,792 字节。各组只从缓存读取所需列。按组重新读取整云的实现可用作性能对照。
- 对应表按记录步长分别读取 `index_query`、`index_match`。索引列表用单位步长读取。按两片原云的点记录大小将下标换算为字节偏移，复用 `indexed_load3_f32m2` 的登记字段收集。一次收集的有效批长限定为原建行的 `f32m1` 通道数。
- 源侧索引的目标字段按连续记录读取。其余两条路径的目标坐标及法线按目标下标收集。每块建成七个连续浮点数组，四组正规方程扩宽乘加从数组读取。每条配对的有效性只计一次。
- 整云两侧及源侧索引的连续目标均用 `size_t` 定位批次，跨步读取无需检查 U32 字节偏移。
- 索引向量尝试要求 `float` 矩阵、32 位索引、源与目标实际类型及注册字段布局兼容、每个按点号读取的原云符合 U32 偏移界限、配对数至少 64、`e32m1` 最大批长不超过 64。调试损失日志、空或短配对和非有限方程均走迭代器。两种长度不等的调用先报错并返回。
- 三个入口保留原始索引次序和重复贡献。求解成功后一次写入矩阵。有限方程求解被拒绝时，默认实现直接读取原配对，按普通次序累加并求逆。迭代器重算对照会先构造两个普通迭代器。整云仍由普通迭代器重算。[索引配对复跑命令](../doc/run-command.md#索引配对重载) · [验收用例](../doc/test-command.md#索引配对重载)
