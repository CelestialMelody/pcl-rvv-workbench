# 标准数学函数的 RVV 向量化

1. 从[两种语义约定](#2-两类语义合同)确定输入域和特殊值。需要标准库行为时逐项验证边界。有限域近似则记录调用方如何保证合法输入，以及域外怎样回退。
2. 从[数学模型与系数来源](#3-数学模型与系数来源)追到约化、系数和重构。过零点用绝对误差，指数函数再检查相对误差，最后核对完整链路及调用方输出[^math-catalog]。
3. 按[测试与证据矩阵](#5-测试与证据矩阵)分开记录标量参考、RVV 路径、符号反汇编和真实硬件证据。反余弦和三维锐角的构建、验证与性能入口见[数学主题命令](../../../../topic/common/rvv-math/acos/doc/run-command.md)。

## 语义与验证规则

### 1. 适用范围

本文适用于将标量 `std::*` 或 libm 热点改写为 RVV 数学 helper 的工作，包括但不限于：

- `expf`：指数函数，通常需要 `ln2` 约化和 `2^n` 重构。
- `logf`：对数函数，通常需要 exponent / mantissa（指数/尾数）拆分和 `log1p` 多项式。
- `acos`：反余弦函数，可用 `sqrt(1-x) * Q(1-x)` 一类约化模型。
- `atan2`：二维象限角函数，需要象限约化和符号重构。
- `sinf/cosf`：周期函数，需要有限域或高精度 range reduction（范围约化）。

- 数学专题说明辅助函数的输入约定、系数来源、特殊值、专项测试和测量范围。调用方说明实际调用的位置、如何保证输入域、回退策略和下游误差预算。

### 2. 两类语义合同

RVV 数学 helper 首先要声明自己是哪一种语义合同。合同决定输入域、特殊值、fallback、测试矩阵和能否接入真实调用方。

#### 2.1 Strict libm replacement

strict libm replacement（严格替代标准数学库）指 helper 试图在公开语义上替代 `std::sin`、`std::exp`、`std::log` 或对应 libm 函数。它的输入通常是任意 `float` 或较完整的有限浮点域。

这种合同必须处理：

- `NaN`、`+Inf`、`-Inf` 的分类和传播。
- signed zero（带符号零），例如 `sin(-0)` 是否必须返回 `-0`。
- overflow / underflow（上溢/下溢）和 subnormal（次正规数）。
- domain error（定义域错误），例如 `logf(x <= 0)` 或 `acos(|x| > 1)`。
- arbitrary finite float（任意有限浮点数）的范围约化，尤其是周期函数的大幅值输入。
- 与标准库不完全一致时，文档和测试必须明确差异。

严格替代标准数学库的门槛高。周期函数若要覆盖任意有限 `float`，通常不能只靠小范围 mask 分段，需要 Cody-Waite 或 Payne-Hanek 这类更高精度的范围约化方案，并配套舍入模式、常量来源和边界点测试。

#### 2.2 Finite-domain fast approximation

finite-domain fast approximation（有限域快速近似）指 helper 只承诺在特定输入域内快速近似目标函数。输入域通常来自真实调用方，例如角度、归一化点积、Gaussian 参数、正 ratio 或已 clamp 的几何量。

这种合同必须写清：

- 合法输入域是什么，是否包含端点。
- 输入域来自真实 caller（调用方），还是独立探索的实验 helper。
- domain-out（域外输入）如何处理：fallback 到标量、返回 NaN、要求 caller precondition（调用方前置条件），还是通过分派避开。
- 特殊值是否进入快速路径，还是统一合并为 NaN / fallback。
- helper 名称必须暴露有限域属性，例如包含 `finite_domain`，不能伪装成通用 `std::sin` 或 `std::log`。

有限域快速近似可以成为生产 helper，但不能被泛化为 libm 替换。只有当 caller 输入域、domain-out/fallback 合同、特殊值策略和下游 smoke 都闭合后，才能进入受限生产接入。

### 3. 数学模型与系数来源

每个 helper 都应先确定数学形态，再讨论 RVV intrinsic 和性能。多项式只是链路的一部分；范围约化、重构、bit construction（位构造）、mask/merge（掩码/合并）和特殊值合并同样属于数学模型。

#### 3.1 常见模型

`expf` 的典型形态是：

- 使用 `x = n * ln2 + r` 做范围约化，其中 `r` 落在 `[-ln2/2, ln2/2]` 之类的小区间。
- 在小区间上拟合 `exp(r)`。
- 用 `2^n * P(r)` 重构，`2^n` 常通过浮点 exponent 位构造得到。
- 误差目标通常更关注 relative error（相对误差），因为 `exp` 的函数值跨越多个数量级。

`logf` 的典型形态是：

- 拆分输入的 exponent / mantissa。
- 把 mantissa 转成适合 `log1p(u)` 的小区间。
- 拟合 `log1p(u)`，再加回 `e * ln2`。
- 对 `x <= 0`、`NaN`、Inf、subnormal 的处理必须与合同一致。

`acos` 的一个有效形态是：

- 在调用方只需要 `[0, 1]` 或锐角场景时，用 `u = 1 - x`。
- 近似 `acos(x) ~= sqrt(u) * Q(u)`。
- 这个形态把端点附近的平方根奇异性显式拆出来，常比直接在 `x` 上做高次多项式更稳。
- 如果文档名或测试来自 `getAcuteAngle3D`，要明确验证对象为该调用场景下的 `acos` helper。

`atan2` 的典型形态是：

- 先利用象限和对称性把输入约化到小区间，例如 `atan(t)` 的 odd kernel（奇函数核）。
- kernel（约化区间上的多项式核函数）处理小区间；完整 `atan2` 还包含范围约化与象限重构。
- 完整 helper 必须包含象限重构、符号处理、零输入组合和特殊值策略。

`sinf/cosf` 的有限域形态是：

- 对小有限域使用 bounded range reduction（有界范围约化），例如 mask 分段。
- 在 `[-pi/4, pi/4]` 一类约化区间上使用 `sin` odd polynomial 和 `cos` even polynomial。
- 用 quadrant reconstruction（象限重构）完成符号和 `sin/cos` 交换。
- 过零点、象限边界和 `pi/2` 附近必须单独测试；不能只看 kernel error。

这些模型不能跨函数机械套用。`expf` 的 relative-error 目标不自动适合 `sin`；`acos` 的 `sqrt(1-x)` 形态也不自动说明任意 `acos` 输入域已经闭合。

#### 3.2 系数生成方法

常见候选来源包括：

- Taylor baseline（泰勒基线）：用于建立闭环和 debug，后续通过候选比较优化精度。
- Remez：面向 minimax（最大误差最小化）的经典方法，可通过交换法或数值优化得到。
- LP / minimax-on-grid：把密集网格上的最大误差最小化写成线性规划，常用于可复现候选和交叉验证。
- Sollya `fpminimax`：可用于连续区间的高质量候选，但不应成为仓库第一版的必需依赖，除非文档写清运行环境和复现方式。

系数 provenance（来源记录）必须包含：

- 参数脚本路径和运行命令。
- 近似目标函数和区间。
- 多项式形式、次数、基函数和是否使用 odd/even 约束。
- 优化目标：absolute error（绝对误差）、relative error（相对误差）或其它 caller-level 目标。
- 生成方法：Taylor、Remez、LP、Sollya 或组合流程。
- float32 量化前后的系数和误差变化。
- full-chain（完整链路）仿真结果，而不仅是约化区间 kernel 误差。

证据应放在函数专题文档和参数脚本输出中。不要只把常量写进头文件而不保留生成路径；没有 provenance 的系数难以评审，也难以在后续硬件或编译器变化后复核。

### 4. 误差指标

数学 helper 的误差报告需要同时区分“衡量什么”和“在哪条链路上衡量”。单一指标很容易误导接入判断。

#### 4.1 常用指标

absolute error（绝对误差）适合函数值可穿过零点或下游看实际数值偏差的场景。`sin`、`cos`、`atan2`、角度误差和 xyz 下游误差通常都需要绝对误差口径。

relative error（相对误差）适合函数值远离零且比例误差有意义的场景。`expf` 常用 relative error，因为输出跨数量级，绝对误差会被大值区间支配。

ULP / bit-level（以浮点单位或位级比较）适合检查舍入和位级一致性，但不能单独作为所有函数的主指标。`sin` 在过零点附近真实值接近 `0`，很小的绝对误差也可能对应巨大的 ULP 诊断值；这不一定意味着下游失败。

mean / worst-case（平均值 / 最坏值）要一起看。只改善 worst-case 但显著恶化 mean，可能会增加真实 caller 的累计误差；只改善 mean 而放大边界点 worst-case，也可能破坏特殊输入。

caller-level budget（调用方误差预算）是下游可接受误差，例如角度、距离、权重、分类一致性或 pipeline 容差。它帮助判断有限域 helper 的生产接入价值，并与数学专项误差分别验证。

#### 4.2 链路层次

报告误差时至少区分：

- kernel error：只看约化区间上的多项式核函数。
- dense-chain simulation：在脚本里模拟范围约化、float32 Horner、重构、clamp 或 bit construction。
- C++ scalar same-chain：same-chain（同构链路）指标量代码刻意复刻 RVV 操作顺序，用来与 RVV intrinsic 对拍。
- RVV same-chain：同一系数和同一操作链在 RVV intrinsic 下的结果，理想情况下与标量同构链路 `max abs diff = 0`。
- QEMU correctness：验证 RISC-V 构建、RVV intrinsic 路径和功能 gate，不作为性能证据。
- board microbench：板卡微基准，提供局部性能信号；生产调用方另做对应测试。
- caller smoke：caller smoke（调用方冒烟测试）验证真实或近似真实输入形态下的下游误差和域覆盖。

不能只凭 kernel error 替换生产系数。范围约化、float32 FMA、重构、mask merge 和特殊值合并都可能改变最终误差。

### 5. 测试与证据矩阵

新增数学 helper 时，建议按下面矩阵收集证据。每类证据证明的事情不同，不能互相替代。

| 证据 | 放在哪里 | 证明什么 | 不证明什么 |
| --- | --- | --- | --- |
| 参数脚本 | 主题拟合入口 | 约化核、完整链路及 float32 量化后的拟合误差 | C++ 与 RVV 路径单独验证 |
| 标量同构链路 | 主题测试 | 与 RVV 使用相同系数与求值顺序的参考输出 | RVV 特有行为由同构对比检查 |
| RVV 同构链路 | 主题测试 | RVV 与标量同构链路的差异 | 完整 libm 语义需逐项检查 |
| 密集网格 | 主题测试或拟合脚本 | 所选网格上与数学参考的误差 | 边界与特殊值另测 |
| 边界与特殊值 | 主题测试 | 端点、过零点、约化切换、NaN、无穷、带符号零、次正规数和域外行为 | 按函数约定选择输入 |
| QEMU 正确性 | 主题 `verify` | RISC-V 构建和功能路径 | 耗时来自实板 |
| 反汇编 | 主题 `perf-asm` | 最终热函数的 RVV 指令与函数调用 | 数值误差由测试检查 |
| 板卡微基准 | 主题 `board-benchmark` | 在目标板卡上对选定范围计时 | 端到端收益按真实调用范围测量 |
| 调用方冒烟测试 | 调用侧夹具 | 调用方输入域、下游误差和 RVV 路径 | 与数学专项配套 |
| 文档 | 主题教程、报告与命令页 | 说明输入约定、模型、证据和限制 | 随实现与验证同步 |

caller smoke 必须有可失败的验收条件，例如 `domain_out == 0`、`in_contract == samples`、下游误差阈值、RVV 与标量同构链路差异阈值。只打印统计不能作为 gate。

QEMU 只能说明 correctness。性能敏感结论必须以真实板卡为准。板卡 microbench 也只是性能信号；如果真实调用方有不同的数据布局、缓存行为或分派成本，还需要 caller-level 证据。

### 6. 目录与文档归属

- 以 `common/rvv-math/acos` 为例，拟合脚本在主题的 `fit/`，测试在 `test/`，性能程序在 `perf/`。各入口、真实调用关系及产物位置见[镜像说明文件](../../../mirror/topic/common/rvv-math/acos/README.md)。
- 运行命令随主题维护。源码教程、成果报告和现行验证规则分别见[主题文档约定](../../../../.agents/skills/pcl-workbench-authoring/SKILL.md#主题文档的四个入口)与[主题验证规则](../../../../.agents/skills/pcl-workbench-validation/SKILL.md)。

### 7. Production gate

production gate（生产接入门禁）是进入真实生产路径前必须闭合的验收条件。门禁未闭合时，helper 可以保留为 scratch prototype（实验原型）或 test-only integration prototype（仅测试使用的接入原型），但不能宣称已可生产接入。

输入域闭合说明所有允许调用 helper 的生产路径都满足 helper 合同。它需要追踪输入变量从调用方参数、offset、归一化、投影或 clamp 到 helper 的传导过程。完成这项后，可以降低有限域 helper 被误用于域外输入的风险；生产接入前必须完成。

domain-out/fallback 合同说明域外输入如何处理：fallback（回退策略）到标量 libm、返回 NaN、使用 caller precondition，还是通过分派避开。完成这项后，可以保证公开语义不会被静默改变；有限域 helper 进入生产前必须完成。

caller 白名单说明哪些真实调用方允许使用该 helper，并且这些调用方的输入域和下游误差已被证据覆盖。完成这项后，可以避免一个为 RangeImageSpherical 设计的有限域 `sincos` helper 被误用于 base RangeImage 或任意 `std::sin` 热点；生产接入前必须完成。

helper 命名与 wrapper 策略说明 helper 是 paired helper、single wrapper，还是 strict libm 替换。完成这项后，调用形式可以接近普通 `std` 数学函数，同时保留有限域边界；生产接入前必须完成。有限域 helper 的名称应显式暴露 `finite_domain` 或等价含义。

特殊值合同说明 NaN、Inf、signed zero、subnormal、overflow、underflow 和定义域错误如何处理。完成这项后，可以避免 RVV 快速路径与标量参考链路在异常输入上分叉；生产接入前必须完成，除非调用方输入域已严格排除这些值且文档说明为前置条件。

反汇编和板卡复跑说明最终生产形态仍走预期 RVV 快速路径，并在目标板卡上没有明显性能退化。完成这项后，可以降低编译器优化、内联、fallback 或 libm 调用意外改变性能路径的风险；生产接入前必须完成。

文档与代码评审说明实现、测试、fallback、调用方白名单和证据矩阵已经在长期维护位置记录。完成这项后，后续 worker 可以复查、复跑和修改 helper；生产接入前必须完成。

这些门禁不要求在 scratch 阶段全部闭合。scratch 阶段可以只证明数学方案可行；production 接入前必须把语义和调用方风险闭合。

### 8. 从 scratch 到 production 的阶段

scratch prototype（实验原型）用于验证数学方案和候选的可行性。可以使用测试专用头文件、参数脚本和独立的正确性与性能程序。生产接入还需要核对真实调用路径。

test-only integration prototype（仅测试使用的接入原型）用于验证 helper 与真实调用方形态是否匹配。它可以通过测试专用头文件覆盖或原型函数模拟接入方式，但不能修改真实 production caller，不能改变 public API。它验证调用方式和输入域的接入可行性；正式 production 另做代码评审。

limited production helper（受限生产 helper）是进入 模块的生产头文件的受限 helper。它必须有明确名称、有限域合同、特殊值策略、fallback 选择、专项测试和文档。其语义范围由合同明确，strict libm replacement 要求另行验证。

caller integration（真实调用方接入）是把 helper 接到白名单生产 caller。这个阶段必须证明输入域闭合、RVV 分派条件、fallback、下游误差、板卡性能和文档同步。每个 caller 分别闭合输入域和下游 smoke。

阶段之间的结论不能越级。scratch 性能好只能说明值得继续；test-only 接入通过只能说明接入形态可行；只有 production gate 闭合后，才允许把 helper 作为生产事实记录。

### 9. 已有案例索引

- [`sincos-RVV.zh.md`](sincos-RVV.zh.md)：代表有限域周期函数的 paired helper 经验。重点是 bounded range reduction、hi/lo 常量补偿、过零点指标、同构链路、调用方形态冒烟测试和生产门禁边界。
- [`expf-RVV.zh.md`](expf-RVV.zh.md)说明 `ln2` 约化、相对误差目标和 `2^n` 重构。
- [`logf-RVV.zh.md`](logf-RVV.zh.md)说明指数与尾数拆分、`log1p` 多项式、特殊值和下游检查。
- [`atan2-RVV.zh.md`](atan2-RVV.zh.md)：代表象限约化、odd kernel、符号重构和多个候选来源的比较方式。
- [`getAcuteAngle3DRVV.zh.md`](getAcuteAngle3DRVV.zh.md)：代表 `acos` helper 在 `getAcuteAngle3D` 调用场景中的证据归属，重点是 `sqrt(1-x) * Q(1-x)` 约化模型和锐角输入域。
- [`remez-coeffs.zh.md`](remez-coeffs.zh.md)说明 Remez、离散 LP、Sollya 和反余弦拟合入口。

新增案例应优先复用本文的证据矩阵和目录归属规则，再在函数专题文档中记录该函数独有的合同、模型、误差和生产门禁状态。

## 参考资料

[^math-catalog]: [数学函数与系数来源的各专题](README.zh.md)
