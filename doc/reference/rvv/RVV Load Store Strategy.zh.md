# RVV 点字段加载与写回

- AoS（结构数组）中的各点按点结构大小排列。选择加载或写回前，先证明字段类型、偏移和点步长，再按固定步长或输入索引选择原语。
- 在本工作台[运行三字段加载或写回用例](../../../topic/common/rvv-point-kernel/doc/test-command.md#三字段加载与写回)，核对源点、向量通道和目标字段。要比较逐字段指令与段指令时，从 [xyz 性能程序](../../../topic/common/rvv-point-kernel/doc/run-command.md#xyz-读写性能程序)导出各实现的符号级指令，并按[板卡测量规则](../../../.agents/skills/pcl-workbench-validation/SKILL.md#实板采集与离线汇总)采样。

## 索引如何变成字节偏移

- 当前工作台 `IndexedThreeFieldLoadReadsEveryLane` 在每个分块倒排点索引，再将索引乘以点步长交给三字段读取。以下摘自该用例[^indexed-load-source]。

```cpp
    const vuint32m2_t offsets =
        pcl::rvv::byte_offsets_u32m2<pcl::PointXYZI>(indices, vl);

    vfloat32m2_t vx, vy, vz;
    pcl::rvv_load::indexed_load3_f32m2<pcl::PointXYZI, kX, kY, kZ>(
        base, offsets, vl, vx, vy, vz);
```

- 例如分块起点为 8、长度为 3 时，索引向量是 `[10, 9, 8]`，三个结果向量的第 0 个通道应分别等于第 10 个点的 x、y、z。用例逐通道校验，能发现地址顺序或字段不一致[^indexed-load-source]。

现行接口与研究期名称的区别见[字段来源和分流](../../topic/common/rvv-point-kernel/tutorial.md#点字段特征的命名与选用)。以下研究期示例保留原接口。

## 研究期实现与证据

- 下文用一种指令分派方案说明点字段接口。实际默认策略以本次构建选定的 PCL 源码为准。工作台主题分别测试点字段行为和显式访存实现。

### 分层职责

PCL 点云常用 AoS（结构数组）布局。一个 RVV 算法从点数组读写字段时，应把三个问题分开处理：

| 层级 | 负责的问题 | 不负责的问题 |
| --- | --- | --- |
| traits（类型萃取） | 字段是否已注册、是否为单个 `float`、AoS 偏移与对齐是否满足合同。 | 算法是否值得进入 RVV。 |
| load/store helper | 把已证明安全的布局映射到跨步、离散、连续、segment（段访存）或带掩码指令。 | 索引是否合法、输出顺序、算法级 fallback（回退）。 |
| 调用方算法 | 公开入口分发、输入语义、规模与状态门禁、索引校验、非 RVV 路径和端到端证据。 | 不应复制公共 helper 已统一的地址生成和访存原语。 |

生产特性门禁使用构建定义的 `__RVV10__`。公共向量 helper 只在该门禁下声明和定义。
`rvv_point_traits.h` 不依赖 RVV intrinsic（内建函数），标量构建也能使用和测试其布局合同。

### 布局合同

`RVVFloatFieldLayout<PointT, Field>` 只证明一个注册字段是单 `float`。
`RVVXYZFloatFields<PointT>` 和 `RVVNormalFloatFields<PointT>` 分别描述 xyz 与 normal 三元组的字段语义。
需要直接通过字节偏移访问 AoS 时，调用方应使用 `RVVXYZFloatLayout<PointT>` 或
`RVVXYZNormalFloatLayout<PointT>` 这类更强合同。

布局门禁仍然不覆盖算法语义：

- source 和 target 点类型需要分别检查；
- `intensity`、`curvature`、颜色和其它额外字段需要分别检查；
- 使用整点复制、点类型运算符或输出构造的算法需要额外证明；
- indexed（索引）路径必须验证索引，并保证 `index * sizeof(PointT)` 能表示为 32 位字节偏移；
- `PointXY`、非 `float` 字段、SoA（数组结构）和 packed-byte（紧密字节布局）需要自己的 helper 或路径。

`rvvMaxU32ByteOffsetElements<PointT>()` 给出合法元素索引仍可表示为 32 位字节偏移的最大点数。
它不读取索引内容，也不替代调用方校验。

### 原语与自动分发

显式原语用于固定指令形态。名称中的 `seg` 表示 segment 指令，`fields` 表示逐字段指令。
两类原语全部保留，便于调用方按自身证据显式选择，也便于做同边界 A/B 和反汇编归属。

| 访存模式 | 显式逐字段形式 | 显式 segment 形式 |
| --- | --- | --- |
| 固定步长三字段加载 | `strided_load3_fields_f32m2` | `strided_load3_seg_f32m2` |
| 索引三字段加载 | `indexed_load3_fields_f32m2` | `indexed_load3_seg_f32m2` |
| 固定步长三字段存储 | `strided_store3_fields_f32m2` | `strided_store3_seg_f32m2` |
| 索引三字段存储 | `scatter_store3_fields_f32m2` | `scatter_store3_seg_f32m2` |

下表列出公共入口的默认选择。[索引加载与显式入口的适用条件](../../topic/common/rvv-point-kernel/tutorial.md#索引加载的字节偏移)

| 自动 helper | 默认行为 |
| --- | --- |
| `indexed_load3_f32m2` | 三字段按请求顺序连续时使用一次 `vluxseg3ei32`，其余情况使用三次 `vluxei32`。 |
| `scatter_store3_f32m2` | 三字段连续时使用一次 `vsuxseg3ei32`；字段分离时使用三次 `vsuxei32`。 |
| `strided_load3_f32m1` | 按 `e32,m1` 批长加载，三字段按顺序连续时用一次 `vlsseg3e32`，其余用三次 `vlse32`。 |
| `strided_load3_f32m2` / `strided_store3_f32m2` | 保留既有的连续字段 segment、分离字段 fields 编译期选择。 |
| 四字段 store/scatter helper | 保留既有行为，本次生产决定未改变。 |

- 对比索引加载与索引存储时分别测量。即使字段组合相同，读取与写回也可能支持不同的默认策略。记录点类型、访问规模、字段布局和实际指令。

### 调用方选择

调用方可以按以下顺序决定：

1. 先用 traits 证明实际使用字段的注册语义和 AoS 布局。
2. 对 indexed 路径证明索引有效性和 32 位字节偏移上界。
3. 操作一个字段时使用单字段或字段标签 helper。
4. 操作完整三元组且没有调用方特有证据时使用自动 helper。
5. 已有同一调用方、同一计时边界和同一目标硬件的实现族证据时，可以显式调用 `seg` 或 `fields` 原语。
6. 在公开入口保留非 RVV 与不满足门禁时的算法级 fallback。

普通调用方沿用现有调用参数。公共层也不根据 `sizeof(PointT)`、字段 offset、stride 或输入规模在运行时切换策略。
若未来需要动态策略，应作为独立设计处理，并重新闭合正确性、反汇编、目标硬件和维护成本证据。

### 索引分块示例

以 `PointXYZI` 和索引 `[5, 1, 9]` 为例：

```text
byte_offsets = [5, 1, 9] * sizeof(PointXYZI)
```

三字段自动加载分别从 `base + x_offset`、`base + y_offset`、`base + z_offset` 使用同一个 offset 向量执行 `vluxei32`。
因此三个向量的 lane（向量通道）顺序都与索引顺序一致。

三字段连续的自动存储把三个向量组成元组，并从第一个字段基址执行 `vsuxseg3ei32`。
只写目标三字段，点结构中的其它字段保持不变。尾部不足完整向量长度时由实际 `vl` 覆盖剩余元素。

### 证据范围

| 证据层 | 允许的结论 |
| --- | --- |
| production unit test（生产单元测试） | traits、字段偏移、排列、尾部、未写字段和 helper API 行为正确。 |
| QEMU | RVV 构建、路径执行、checksum 和日志形状正确。QEMU 计时不用于性能结论。 |
| 反汇编 | 自动或显式 wrapper 命中预期指令族。 |
| 板卡 helper 对比 | 在同一输入和计时边界内比较 RVV 实现族。 |
| caller algorithm evidence（调用方算法证据） | 真实算法入口、fallback 和端到端目标硬件性能。 |

共享 helper 的板卡结果不能写成任意 PCL 算法加速。某个算法若要引用这些 helper，仍需在自身边界证明公开入口命中、输入语义、fallback、反汇编归属和目标硬件性能。

### 工作台验证

- 主题编译所选 PCL 源码中的 `rvv_point_traits.h`、`rvv_point_load.h`、`rvv_point_store.h` 及其实现。各项测试的源码与入口见[点字段测试教程](../../topic/common/rvv-point-kernel/tutorial.md#本地用例与被测实现)。
- 在工作台根目录执行下列命令，先验证字段行为，再检查索引写回的性能程序输出并导出热函数。需要实板计时时，按同一任务的[采集和报告步骤](../../../topic/common/rvv-point-kernel/doc/run-command.md#板卡测量报告与图)执行。

```bash
make verify TOPIC=common/rvv-point-kernel
make perf-check TOPIC=common/rvv-point-kernel BENCH=indexed_xyz_store
make perf-asm TOPIC=common/rvv-point-kernel BENCH=indexed_xyz_store
```

## 参考资料

[^indexed-load-source]: [索引三字段加载的倒序输入、偏移和逐通道断言](../../../topic/common/rvv-point-kernel/test/src/case/test_indexed_load3.cpp)
