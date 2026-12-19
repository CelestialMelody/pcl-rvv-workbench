# 三个索引配对的语义与分流

`IndexedPairs` 从逻辑点对出发，独立打乱两片原云的位置，另保存目标连续云。首对的点号特意设为超出配对条数，检查以原云大小判断访问范围的要求。第 5 至 7 对（从 0 编号）分别构造重复源点、不同源记录指向相同目标及完全重复的点对。对应记录距离含 NaN，单侧和双侧索引与对应记录的逻辑几何相同[^source]。

`check_pairing` 调用公开重载及独立逻辑迭代器，向量模式另将原始点号和七个实际行字段写回数组逐通道核对。混合输入覆盖无效坐标、无效目标法线及无关字段的 NaN。64 对中五对无效，向量应接受 59 对。`check_equation` 对有效行以双精度独立累加，并用相应绝对贡献和归一化误差。系数矩阵检查 21 项，右端向量检查 6 项。

`check_layout_and_geometry` 使用有间隔的注册字段以及已知纯平移。`check_projection` 比较大切向位移和相邻可表示坐标的结果。`check_fallback` 验证空输入、双精度矩阵和点字段、实际非标准布局的 POD 包装、调试日志、接近奇异及非有限建行。近退化非零平移跨两个整块和尾批，拒绝向量路径后公开调用须恢复普通完整矩阵。

`RetriesObliqueNormalsInPairOrder` 以 131 对交替斜法线触发求解保护。先检查向量解拒绝写出，再检查直接按原配对重算得到完整普通矩阵。已知 z 平移为 1/16。前述跨块用例另加入重复点号和分散在两个整块与尾批的三个无效字段。[复跑斜法线用例](../../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/test-command.md#斜法线近退化回归)

偏移上限测试按各自记录大小计算边界。对应表与双侧索引均要求两侧通过。源侧索引允许连续目标超过 U32 字节偏移上限，同时保留源侧检查、配对数门槛和批长上限。长度不符保持预填矩阵的用例优先读取 PCL 测试源。旧源码树尚未登记该测试时，由当前文件提供同名检查。[原生测试的输入和断言](../../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/test-command.md#原生索引回归)

[索引重载单项命令与通过数量](../../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/test-command.md#索引配对重载)

## 参考资料

[^source]: [测试源文件](../../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/test/src/case/test_indexed_pairs.cpp)
