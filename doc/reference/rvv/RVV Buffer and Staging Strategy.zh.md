# RVV 工作区与中转数组

- 先找到中间值的消费者。后续会按原顺序累加、构造对象或继续处理保序候选时，临时数组承接跨阶段状态。只消费固定数量归约值时，可比较寄存器内归约。
- 历史例子来自 PCL 研究分支。需要跟踪筛选后的多字段候选时，查[多字段压缩与组装](RVV%20Multi-Field%20Compress%20Staging.zh.md)中的源通道映射和容量条件。

## 按消费者选择

| 作用 | 保留条件 | 可比较的实现 | 研究期源码位置 |
| --- | --- | --- | --- |
| 连续工作区 | 后续要多次读取同批 `float`，如归约、归一化或二次写回 | 直接写回、重算、分两次写回 | `2d/include/pcl/2d/impl/kernel.hpp` |
| 参数中转 | 后续辅助函数从数组加载参数，或标量递推较合适 | 用 `vid`、常量和算术生成通道参数 | `2d/include/pcl/2d/impl/kernel.hpp` |
| 压缩后中转 | 多个命中字段需保序组装成结构数组（AoS） | 段存储、按索引写回、让消费者读取按字段分列的数组（SoA） | `registration/include/pcl/registration/impl/correspondence_estimation_organized_projection.hpp` |
| 保序累加 | `radiusSearch` 邻居、`push_back` 或状态更新须保留原顺序 | 允许改变求和顺序时比较分块规约 | `filters/include/pcl/filters/impl/bilateral.hpp` |
| 固定行数组 | 消费者逐行处理压缩后的项，单块有明确上界 | 分块规约或 `vfredosum` | `registration/include/pcl/registration/impl/transformation_estimation_symmetric_point_to_plane_lls.hpp` |

## 保留、移除与容量

1. 如后段仍要做候选构造、距离重算、追加、求解器状态更新或顺序求和，先列出必须传下去的字段和原顺序。
2. 如后段可以直接消费部分和，比较去掉临时写读的分块规约。如参数可以由通道编号生成，比较去掉参数数组。
3. 固定数组按本轮的数据类型检查最大向量长度。容量为 64 时，`__riscv_vsetvlmax_e32m2() <= 64` 可覆盖全部通道命中的情况。容量为 128 时按对应类型核对 `vlmax <= 128`。
4. 上界超过容量时先走标量回退。需要扩大覆盖时，再比较动态工作区、分块写出、较小的寄存器组倍率（LMUL）或直接消费中间值。
5. 板卡测量覆盖临时值写入、读取和后段消费，确认中转或替代方案的实际成本。当前工作台测量按[主题验证规则](../../../.agents/skills/pcl-workbench-validation/SKILL.md#性能测量与测试接入)执行。

## 研究期实现

- CEOP（有组织点云投影对应估计）压缩 `source_index`、`target_index` 和 x、y、z，将各字段写到临时数组，再按保留顺序组装 `Candidate`、`ProjectedOrganizedProjectionCandidate` 或 `AcceptedOrganizedProjectionCandidate` 一类对象。
- 对称点到平面 LLS（线性最小二乘）保留 `a_buf`、`b_buf`、`c_buf`、`d_buf`、`nx_buf`、`ny_buf`、`nz_buf`，将压缩后的行项传给后续标量累加。
- 双边滤波使用 `weights[256]`、`contribs[256]` 保存 `radiusSearch` 返回的邻居顺序。标量累加采用 GCC pragma 关闭自动向量化，保持原加法顺序。
- 二维核的 `std::vector<float> buf` 供规约与归一化使用。`tmp[MAX_SAFE_VL]`、`tmp_arg[MAX_SAFE_VL]`、`tmp_one_minus[MAX_SAFE_VL]` 先接收标量生成的参数，再由 `expf_RVV` 相关计算读取。`tmp` 可在通道坐标能够按原语义向量生成时移除。
- 加权点到平面 LLS 的 `registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls_weighted.hpp` 把法方程的 27 个项拆成 A/B/C/N 四组，在寄存器内局部累加，再用 `vfredosum` 汇总至 `ata`、`atb`。

## 补充实例

- CEOP 的完整字段示例见[压缩后的组装过程](RVV%20Multi-Field%20Compress%20Staging.zh.md#ceop-研究案例)。配准中若输出还要经过矩阵运算或阈值筛选，可对照[求值顺序与误差检查](RVV%20Eigen%20Expression%20Semantic%20Alignment.zh.md)。
- 记录新的中转设计时，列出数组的角色、输入、输出、顺序、保留原因、可替代方案、容量和实际验证范围。
