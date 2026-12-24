# 整云矩阵变换补丁

按要复现的行为选择 `TOPIC_VERSION`。普通循环只构建 `compiler-auto-vec` 模式，其余选项同时构建 `compiler-auto-vec` 和 `rvv`。

| 要复现的行为 | 参数值 | 核对重点 |
| --- | --- | --- |
| [直接读取 `data` 数组并合并写回](v6/transforms.hpp.patch) | `v6`（默认） | XYZ 与数组分开存放时仍可向量化 |
| [按 XYZ 成员偏移读取并合并写回](v5/transforms.hpp.patch) | `v5` | XYZ 与数组分开存放时退回普通循环 |
| [检查坐标布局后分开写回](v4/transforms.hpp.patch) | `v4` | 分两次写回，未对齐时用局部数组中转 |
| [先合并旋转项再加平移](v3/transforms.hpp.patch) | `v3` | 分开写回，未检查 XYZ 与数组是否共用存储 |
| [提前加平移并单独写回齐次分量](v2/transforms.hpp.patch) | `v2` | 旋转项抵消时可能丢失平移或溢出 |
| [仅写回 XYZ](v1/transforms.hpp.patch) | `v1` | 向量循环保留原有第四分量 |
| 只运行普通 PCL 循环 | `v0` | 从所选源码构建，关闭显式 RVV |
| 直接编译 PCL 已接入的实现 | `pcl` | 从所选源码读取实现头，无需补丁副本 |

- 两种合并写回的实现都一次写入三个坐标和齐次分量。比较读法时，使用[独立坐标区用例核对向量指令](../doc/run-command.md#核对独立坐标区是否使用向量指令)。
- 直接读取 `data` 数组时，未对齐的记录不会实例化向量助手。普通路径仍要求传给 `se3` 的浮点地址有效且对齐。[适用范围](../../../../../doc/topic/common/transforms/transform-point-cloud/deferred/unaligned-access.md)
- 六个补丁各自以同一份普通 PCL 头文件为起点，只替换 `common/include/pcl/common/impl/transforms.hpp`。
- 普通模式直接读取所选源码。应用补丁时，RVV 模式优先搜索 `build/` 中的头文件副本。
- 若源码已包含变换补丁，`TOPIC_ADOPTED_PATCH_VERSION` 指定在构建副本中先反向应用的补丁。默认按直接读取 `data` 数组的实现识别。[补丁与源码来源](../../../../../.agents/skills/pcl-workbench-layout/references/pcl-patch.md)
- 两项原生回归用例由 PCL 的 `test/common/test_transforms.cpp` 提供。[原生回归用例](../doc/test-command.md#整云变换原生回归) · [源码复验](../doc/run-command.md#使用接入副本复跑)

[复跑入口](../doc/run-command.md) · [实现教程](../../../../../doc/topic/common/transforms/transform-point-cloud/tutorial.md)
