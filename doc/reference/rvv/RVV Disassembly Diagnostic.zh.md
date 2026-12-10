# RVV 反汇编诊断操作手册

- 对照结果不一致时，先固定触发输入、首处差异和预期调用入口，再从该构建的最终二进制定位实际符号。确认计算、转换或回退差异后，用同一个输入复跑。
- 当前工作台可从[xyz 读写性能程序](../../../topic/common/rvv-point-kernel/doc/run-command.md#xyz-读写性能程序)导出各实现的热函数。下文给出通用诊断步骤，并用研究期 CEOP（有组织点云投影对应估计）的指令形态说明求值顺序和输出边界。

## 当前工作台的符号导出

- 以 `BENCH=indexed_xyz_store` 为例，`perf-asm` 读取普通与显式 RVV 两份最终二进制，分别导出 `store_xyz_auto`、`store_xyz_fields` 和 `store_xyz_segment`。Make 规则中的 `dump_function` 根据构建模式选二进制，调用工作台的公共导出器，把输出按符号保存在本轮日志目录[^bench-asm]<sup>,</sup>[^indexed-store-entry]。

```make
define dump_function
@$(RUN_COMMAND) --phase asm --label $(2) $(PREVIEW_OPTION) \
  --log $(call sh_quote,$(TOPIC_LOG_ROOT)/$(2).asm) -- \
  $(call sh_quote,$(PYTHON_EXECUTABLE)) -B $(call sh_quote,$(ROOT)/util/lib/python/perf/disassembly.py) \
  $(call sh_quote,$(OBJDUMP_EXECUTABLE)) $(call sh_quote,$(call binary,$(1))) $(2)
endef
```

- 公共导出器核对输出中的 `<符号名>:`，符号缺失时使目标失败。检查成功后，分别阅读字段逐次写入与段写入的函数。[^shared-asm]
- 对照 Eigen 的融合乘加、舍入模式和多字段压缩时，分别按各自的语义条件核对指令[^eigen-order]<sup>,</sup>[^rounding]<sup>,</sup>[^staging]。

## 1. 适用场景

出现以下任一现象时，应进入反汇编诊断：

- Std / RVV checksum、输出数量、首个差异元素或 ordered sequence 不一致；
- 单个 helper 测试通过，但 production-shaped diagnostic 或 production direct case 失败；
- QEMU correctness 失败，源码公式看起来相同；
- 差异集中在像素、voxel、bucket、threshold、`static_cast<int>`、floor 或 tie 附近；
- 手工展开了 Eigen 小矩阵、小向量、`getVector*fMap()` 或 `Vector3f::norm()`；
- 怀疑 `vfcvt`、`vcompress`、`vsetvli`、`vfred*`、`fsrm`、`frrm`、`frcsr` 等指令影响结果；
- 需要通过运行与符号归因确认 production RVV helper 的真实路径命中。

如果问题只涉及性能，先看板卡 bench 和 profile。反汇编提供路径、指令形态和语义线索，真实性能结论来自目标硬件测量。

## 2. 诊断闭环

一次完整反汇编诊断应形成下面闭环：

```text
记录现象
-> 固定最小复现 / adversarial case
-> 确认入口和分流条件
-> 导出反汇编
-> 定位符号和关键指令窗口
-> 对照标量 lowering 与 RVV intrinsic
-> 修改 intrinsic / gate / fallback / tail
-> 复跑 test、bench checksum 和 asm
-> 写入主题文档与评估文档
```

每一步保留可复查的输入、路径、差异与归因依据。

### 2.1 记录现象

先记录 case、入口层级、输出差异和构建环境。建议至少包含：

```text
case: ceop production non-identity fake-indices pointxyz 64K
entry: CorrespondenceEstimationOrganizedProjection::determineCorrespondences
std checksum: <该次运行的 std checksum>
rvv checksum: <该次运行的 rvv checksum>
output size: same / different
first mismatch: source_index / target_index / distance / predicate
build: std binary vs rvv binary
platform: QEMU / board
```

若输出是 sequence，例如 correspondences、indices、sampled indices 或 staging candidates，应同时记录输出数量和首个差异元素。checksum 标记整体结果差异，顺序、数量和字段值由逐项对照定位。

### 2.2 固定最小复现

反汇编诊断应优先配合一个最小 adversarial case，用于定位触发差异的条件。

常见构造：

| 风险                       | 最小 case                                                                |
| -------------------------- | ------------------------------------------------------------------------ |
| FMA contraction            | 让 `fx*x + cx*z` 或 row-dot 结果接近整数 / 阈值边界。                  |
| `static_cast<int>` / RTZ | 让除法结果位于 `N - epsilon`、`N`、`N + epsilon` 附近。            |
| `Vector3f::norm()`       | 让 `float_norm` 等于或紧邻 `float(max_distance)`。                   |
| `vcompress` 顺序         | 构造 keep mask 类似 `[1,0,1,1,0]`，检查压缩后字段是否同 lane 对齐。    |
| gather layout              | 使用 `setIndices()` 的乱序、重复、非连续 subset 和不同点类型。         |
| fallback tail              | 构造前一阶段 RVV 成功、后一阶段因规模 / VLEN / traits gate 失败的 case。 |

最小 case 通过后，再回到 production direct 或 full diagnostic case 验证。

### 2.3 确认入口和 gate

在看 asm 前，先确认 case 应该命中哪一层：

- low-level helper；
- production-shaped diagnostic；
- production direct；
- fallback / staged fallback；
- RVV-only bit / threshold 诊断。

同时检查 gate：

- `__RVV10__` 是否定义；
- 点类型 traits 是否满足；
- `indices.size()`、`vlmax`、32-bit offset、organized width/height 是否满足；
- identity fast path 或 non-identity path；
- 是否在某个 staging 后回到 scalar tail。

反汇编只能解释二进制实际执行的代码。若 case 本来回退标量，就不应在 RVV helper 中寻找差异。

## 3. 导出与定位反汇编

### 3.1 生成 asm

从工作台根执行下列命令，并在同一终端执行后面的搜索。该例导出索引写回的三个热函数。默认日志根为 `log/topic`，本机配置覆盖时将 `asm_dir` 设为命令显示的目录。[xyz 读写性能程序](../../../topic/common/rvv-point-kernel/doc/run-command.md#xyz-读写性能程序)

```bash
run_id="asm-indexed-store-$(date -u +%Y%m%dT%H%M%S)"
make perf-asm TOPIC=common/rvv-point-kernel BENCH=indexed_xyz_store RUN_ID="$run_id"
asm_dir="log/topic/common/rvv-point-kernel/$run_id/perf"
```

### 3.2 搜索符号

已导出的文件按符号命名。程序另有模板实例或内联函数时，从调用它的外层热函数定位指令。

```bash
rg -n '<store_xyz_(auto|fields|segment)>:' "$asm_dir"/store_xyz_*.asm
```

### 3.3 搜索指令族

索引写回示例可用同组指令名比较三个函数。

```bash
rg -n 'vsetvli|vsuxei32|vsuxseg|vse32' "$asm_dir"/store_xyz_*.asm
```

- 在其他主题上定位时，按问题选择指令族。查融合乘加、开方与转换可用 `fmadd`、`vfmacc`、`vfsqrt`、`vfcvt`。查掩码与保序压缩可用 `vmand`、`vcompress`、`vcpop`。查浮点环境可用 `fsrmi`、`fsrm`、`frrm`、`frcsr`。

## 4. 指令线索如何解释

| 指令 / 形态                                 | 诊断含义                           | 需要追问                                                 |
| ------------------------------------------- | ---------------------------------- | -------------------------------------------------------- |
| `fmadd.s` / `vfmacc.*`                  | fused multiply-add，乘加只舍入一次 | 标量和 RVV 是否都 fused，操作数顺序是否一致。            |
| `fmul` + `fadd` / `vfmul` + `vfadd` | 分离乘法和加法，多次舍入           | 是否与标量 lowering 一致，边界 predicate 是否受影响。    |
| `fsqrt.s` / `vfsqrt.v`                  | sqrt 的计算域通常是当前元素类型    | `Vector3f::norm()` 是否先得到 float，再拓宽为 double。 |
| `fcvt.d.s` / `vfwcvt`                   | float 结果拓宽                     | 谓词是 double(float_result) 还是 double 计算结果。       |
| `vfcvt.rtz.x.f.v`                         | 向 0 截断                          | 输入值是否已与标量一致；转换本身不能修复前序 FMA 差异。  |
| `fsrm` / `frrm` / `frcsr`             | 浮点环境读写                       | helper 是否保存恢复，是否污染后续 fallback。             |
| `vcompress.vm` + `vcpop.m`              | 按 mask 保序压缩                   | 多字段是否使用同一 mask 和同一 count。                   |
| `vsetvli ... e32,m2`                      | 当前 SEW/LMUL/tail policy          | 固定 buffer 的 `vlmax` gate 是否匹配。                 |
| `vluxei32.v`                              | 32-bit byte-offset gather          | offset、field layout、target_index 是否正确。            |
| `vfred*`                                  | 向量规约                           | 是否允许容差，是否改变顺序敏感输出。                     |

反汇编结论应写成“某个源码表达式对应某组指令”，例如：

```text
`projection_matrix_ * p_src3` 中 uv0 的 RVV 路径为 `vfmul.vf` 初始化 `z*cx`，
再用 `vfmacc.vf` 融合 `fx*x`，随后 `vfdiv.vv` 和 `vfcvt.rtz.x.f.v`。
这对齐标量路径中进入 `static_cast<int>` 前的 FMA contraction。
```

## 5. 把线索变成修复

### 5.1 FMA contraction 差异

现象：

- projection / transform / distance 公式源码相同，但边界 lane 输出不同；
- `static_cast<int>` 后像素差一格；
- 阈值附近输出数量不同。

诊断：

1. 查看标量路径是否有 `fmadd.s` / `fmsub.s`。
2. 查看 RVV 是否写成 `vfmul + vfadd`。
3. 构造像素或阈值边界 case。
4. 改成 `vfmacc` / `vfmsac` 或与标量相同的部分和结构。

CEOP projection-pixel 的修复就是该模式：早期 RVV 用分离乘加计算 `(fx*x + cx*z)`，QEMU 对拍在像素边界改变 correspondence 数量。反汇编确认标量存在 FMA contraction 后，RVV 改为：

```text
uv0 = z * cx
uv0 = vfmacc(uv0, fx, x)
uv1 = z * cy
uv1 = vfmacc(uv1, fy, y)
```

复测覆盖默认索引、显式 `setIndices()` 子集、恒等和非恒等变换的像素边界。

### 5.2 `Vector3f::norm()` 计算域差异

现象：

- distance 阈值附近 Std/RVV 输出数量不同；
- 源码写成 `const double dist = (...).norm()`，容易误判为 double 域距离。

诊断：

1. 确认对象类型是 `Eigen::Vector3f` 还是 `Vector3d`。
2. 查标量反汇编是否为 `fmul.s + fmadd.s + fmadd.s + fsqrt.s + fcvt.d.s + flt.d`。
3. RVV distance predicate 应使用 `vfmul.vv + vfmacc.vv + vfmacc.vv + vfsqrt.v` 得到 float norm。
4. threshold 谓词保留 `double(float_norm) < max_distance`，不能简化为 `float_norm < float(max_distance)`。

CEOP production 采用 `<` / `<=` 分支处理 double threshold 边界：当 `double(float(max_distance)) < max_distance` 时，用 `<= float(max_distance)` 接受等于 float threshold 的 lane；否则用 `< float(max_distance)`。`DistanceRvvMatchesEigenNormBits` 和 `DistanceRvvThresholdPredicateMatchesDoubleScalarPredicate` 分别保护 bit pattern 与 predicate。

### 5.3 `vfcvt` 和 FRM/FCSR

现象：

- float-to-int 后 index / voxel / pixel 变化；
- 单独跑 fallback 正常，先跑某个 RVV case 后 fallback 异常；
- asm 中出现 `fsrmi`、`fsrm`、`frrm`。

诊断：

1. 区分转换输入差异和转换指令差异。`vfcvt.rtz.x.f.v` 只保证同一输入按向 0 截断。
2. 若使用 `_rm` 或显式修改 FRM，确认 helper 进入和退出时保存恢复。
3. 增加同进程序列测试：先跑 RVV 主路径，再跑 fallback / scalar case。
4. 文档记录是否读写 FRM/FCSR。

CEOP 案例的像素转换使用 `vfcvt.rtz.x.f.v` 对齐 `static_cast<int>` 的向零截断。比较像素差异时，同时检查转换前的 FMA 输入。

### 5.4 `vcompress` 顺序和多字段 staging

现象：

- 输出数量相同但顺序不同；
- 单字段 checksum 对齐，多字段字段错位；
- staging tail 读取到错误的 `source_index` / `target_index` / `x/y/z` 组合。

诊断：

1. 确认所有字段使用同一个 keep mask。
2. 确认 `vcpop` 的 count 同时用于所有字段 store。
3. 检查固定 buffer 是否有 `vlmax <= buffer_length` gate。
4. 构造稀疏 mask case，检查压缩后第 0、1、2 个 candidate 的字段都来自同一原 lane。

CEOP projection-pixel staging 把 `source_index`、`target_index`、`x`、`y`、`z` 分别 `vcompress` 到临时 SoA buffer，再用短标量循环组装 `ProjectedOrganizedProjectionCandidate`。该短标量循环负责 AoS staging 组装，predicate 已在前序 RVV 阶段求值。production helper 使用 `vlmax_e32m2 <= 64` gate 保护 `[64]` buffer。

### 5.5 gather / layout / target index

现象：

- 某个点类型通过，另一个点类型失败；
- fake indices 通过，显式 subset 失败；
- organized target 读取位置错。

诊断：

1. 核实 traits 和字段 offset。
2. 核实 byte offset 是否能放入 32-bit offset。
3. 对 organized cloud，确认 `target_index = v * width + u` 与 `target.at(u, v)` 的线性映射一致。
4. subset case 覆盖乱序、重复、非连续 indices。

CEOP target-predicate production 使用 projected staging 中的 `target_index` 直接 gather target `x/y/z`。该 index 来自 projection-pixel staging 的 `v * width + u`，对应 PCL organized cloud 的二维访问语义。

## 6. CEOP 研究期案例

本节以有组织点云投影对应估计的历史实现说明诊断。本工作台当前的符号导出示例覆盖点字段读写。设计 CEOP 专项时，可从输入索引、像素坐标和距离阈值确定用例。

### 6.1 标量语义边界

CEOP 标量入口的核心流程：

```cpp
for (const auto& src_idx : (*indices_)) {
  if (isFinite((*input_)[src_idx])) {
    const Eigen::Vector4f p_src(src_to_tgt_transformation_ *
                                (*input_)[src_idx].getVector4fMap());
    const Eigen::Vector3f p_src3(p_src[0], p_src[1], p_src[2]);
    const Eigen::Vector3f uv(projection_matrix_ * p_src3);
    if (uv[2] <= 0)
      continue;
    const int u = static_cast<int>(uv[0] / uv[2]);
    const int v = static_cast<int>(uv[1] / uv[2]);
    const PointTarget& pt_tgt = target_->at(u, v);
    const double dist = (p_src3 - pt_tgt.getVector3fMap()).norm();
    if (dist < max_distance)
      append correspondence;
  }
}
```

案例中的 RVV 计算分成三段。

| production helper                                     | RVV 负责                                                                                                   | 反汇编重点                                                                                   |
| ----------------------------------------------------- | ---------------------------------------------------------------------------------------------------------- | -------------------------------------------------------------------------------------------- |
| `projectOrganizedProjectionCandidatesRVV()`         | source gather、finite、identity fast path、Eigen-aligned 4x4 transform、`z > 0`、source staging compress | `vluxei32.v`、`vfmacc.vf`、`vfadd.vv`、`vcompress.vm`                                |
| `projectOrganizedProjectionPixelsRVV()`             | projection-pixel、`vfdiv`、RTZ 截断、in-bounds、`target_index`、projected staging compress             | `vfmacc.vf`、`vfdiv.vv`、`vfcvt.rtz.x.f.v`、`vcompress.vm`                           |
| `acceptProjectedOrganizedProjectionCandidatesRVV()` | target gather、target finite、depth mask、distance predicate、accepted staging compress                    | `vluxei32.v`、`vfmul.vv`、`vfmacc.vv`、`vfsqrt.v`、`vmflt/vmfle`、`vcompress.vm` |

append 和 stored distance 写出仍保留标量。accepted lane 写出 `pcl::Correspondence` 前重算 Eigen `norm()`，用于保持 `Correspondence::distance` bit pattern 绑定 production 标量表达式。

### 6.2 source transform：Eigen 4x4 row-dot

non-identity transform 的风险是把 `Matrix4f * getVector4fMap()` 按数学式随意重排。CEOP 诊断确认当前标量 lowering 是两个 FMA 部分和再相加，RVV 使用同构结构：

```text
lo = m1*y
lo = fmacc(lo, m0, x)
hi = m3*w
hi = fmacc(hi, m2, z)
out = hi + lo
```

RVV 对应形态：

```cpp
vfloat32m2_t tx_lo = __riscv_vfmul_vf_f32m2(y, transform(0, 1), vl);
tx_lo = __riscv_vfmacc_vf_f32m2(tx_lo, transform(0, 0), x, vl);
vfloat32m2_t tx_hi = __riscv_vfmv_v_f_f32m2(transform(0, 3), vl);
tx_hi = __riscv_vfmacc_vf_f32m2(tx_hi, transform(0, 2), z, vl);
vfloat32m2_t tx = __riscv_vfadd_vv_f32m2(tx_hi, tx_lo, vl);
```

asm 窗口中应能看到：

```text
vluxei32.v    # gather source x/y/z
vfmul.vf      # 部分和初值
vfmacc.vf     # fused multiply-add
vfadd.vv      # 两个部分和合并
vcompress.vm  # 保序输出 OrganizedProjectionCandidate
```

诊断结论：4x4 transform 的运算顺序影响浮点结果。若输出进入 projection boundary，应对齐当前 Eigen lowering，并用 non-identity boundary case 回归。

### 6.3 projection-pixel：FMA 后接 RTZ

标量 projection 在 CEOP 中等价为：

```text
uv0 = fx*x + cx*z
uv1 = fy*y + cy*z
u = static_cast<int>(uv0 / z)
v = static_cast<int>(uv1 / z)
```

RVV production 使用：

```text
uv0 = z*cx
uv0 = vfmacc(uv0, fx, x)
uv1 = z*cy
uv1 = vfmacc(uv1, fy, y)
u/v = vfdiv.vv + vfcvt.rtz.x.f.v
```

典型 asm 线索：

```asm
vfmul.vf        # z * cx / z * cy
vfmacc.vf       # + fx*x / + fy*y
vfdiv.vv        # uv / z
vfcvt.rtz.x.f.v # static_cast<int>
vmand.mm        # in-bounds mask
vcompress.vm    # source_index / target_index / x / y / z
vcpop.m
vse32.v
```

诊断结论：`vfcvt.rtz.x.f.v` 只证明转换方向正确。若转换输入来自不同 FMA 结构，像素仍可能不同。修复应从 projection 表达式的 FMA contraction 入手。

### 6.4 target-predicate：float norm 与 double predicate

标量源码：

```cpp
const double dist = (p_src3 - pt_tgt.getVector3fMap()).norm();
if (dist < max_distance)
  append correspondence;
```

案例中的计算对象是 `Eigen::Vector3f`。标量核心是 float 域：

```text
dx/dy/dz float
sum = dx*dx + dy*dy + dz*dz
float_norm = sqrtf(sum)
dist = double(float_norm)
predicate = dist < max_distance
```

production RVV distance predicate 对应：

```text
vfmul.vv       # dx*dx
vfmacc.vv      # + dy*dy
vfmacc.vv      # + dz*dz
vfsqrt.v       # float norm
vmflt/vmfle.vf # double(float_norm) < max_distance 的等价 float predicate
vcompress.vm   # accepted candidates
```

压缩后 stored distance 标量重算仍可在 asm 中看到：

```text
fsqrt.s
fcvt.d.s
flt.d
```

这些标量指令属于 append 前重算 stored distance 的步骤。诊断时要区分“predicate 已 RVV 化”和“输出字段仍标量重算”。

### 6.5 证据与回归

- 正确性用例覆盖默认索引、乱序或重复的显式索引、恒等与非恒等变换。检查输出数量、首个差异元素以及记录的距离字段。
- 阈值用例同时比较 norm 位型和距离谓词。再从目标二进制确认压缩前的距离谓词和 append 前的标量距离属于不同阶段。
- QEMU 上比较同一批输入的输出和路径。在实板测量完整入口时，将读取、计算和追加结果纳入同一计时范围。

## 7. 其它常见诊断模式

### 7.1 自动向量化干扰

有些主题手写 RVV 后仍保留短标量尾段。编译器可能把尾段自动改成 vector reduction，导致差异同时包含“手写 RVV 近似”和“尾段规约顺序变化”。这类判断应通过反汇编确认。若后续复核 `filters/bilateral` 或类似邻域权重路径，应把尾段是否出现非预期自动 vector reduction 作为独立检查项，再决定是否需要局部限制 tree vectorizer 或调整诊断归因。

需要解释某一循环的自动向量化决策时，生成实际构建参数下的 GCC 优化报告。[工作台生成报告](RVV%20Compiler%20Auto%20Vectorization%20Diagnostics.zh.md#用工作台生成报告)

反汇编检查点：

```text
helper 内应出现手写 RVV load / exp / store
尾段不应出现非预期自动 vector reduction
```

如果最终采用 pragma 或其它编译器控制，文档要说明作用范围、保护的语义边界，以及它不影响手写 RVV intrinsic。

### 7.2 规约类路径

`norms`、`centroid`、covariance 这类路径通常会出现 `vfredosum`、`vfredmax`、`vfredmin`。这类指令改变累加树或条带归约顺序，通常不能要求 bit 等价，但必须说明容差预算和业务可接受性。

反汇编结论应写成：

```text
该路径命中 `vfredosum`，因此与标量左到右累加顺序不同；测试采用容差而非 bit equality。
```

若规约结果进入排序、采样、bucket 或确定性输出序列，应重新评估是否允许容差。例如，协方差采样需单独对照最终索引序列和顺序。

### 7.3 多谓词 mask 收敛

`frustum_culling` 这类路径会对同一 VL chunk 计算多个几何谓词，再用 `vmand` 收敛：

```text
distance = a*x + b*y + c*z + d
mask = distance <= 0
inside = mask_left & mask_right & ... & mask_near
vcompress(source_index, inside)
```

反汇编重点是 `vfmacc` / `vmfle` 重复出现、`vmand` 链、最终 `vcompress`。若 `negative_` 或 removed indices 也参与输出，要确认 keep / removed mask 的互补关系和两路压缩顺序。

## 8. 结果记录模板

写入主题文档或评估文档时，建议使用的字段：

```text
### 反汇编诊断：<问题名>

现象：
- case:
- Std/RVV checksum:
- output size / first mismatch:

最小复现：
- adversarial data:
- 覆盖入口:

标量语义：
- 源码表达式:
- 标量 lowering:

RVV 线索：
- helper / symbol:
- 关键指令:
- 与源码阶段的映射:

归因：
- FMA / conversion / FRM / compress / gather / tail:

修复：
- intrinsic / gate / fallback / tail 变化:

回归：
- tests:
- bench checksum:
- asm:
- board performance:

生产判断：
- production direct / diagnostic / bench-only:
- 保留标量边界:
```

该模板可以按段落组织，保留上述信息，尤其写清“哪些证据只是 QEMU 路径和 checksum，哪些证据来自板卡性能”。

## 9. 工作台功能对照

从工作台根执行以下命令，验证点字段 API 与索引写回程序的功能。随后导出同一基准的指令，逐个核对热点符号。[导出与定位](#3-导出与定位反汇编)

```bash
make verify TOPIC=common/rvv-point-kernel
make perf-check TOPIC=common/rvv-point-kernel BENCH=indexed_xyz_store
```

## 参考资料

[^bench-asm]: [工作台反汇编规则、输出位置和符号检查](../../../topic/common/rvv-point-kernel/perf/mk/bench.mk)
[^shared-asm]: [公共反汇编工具与符号检查](../../mirror/util/lib/python/perf/disassembly.py.md)
[^indexed-store-entry]: [索引写回普通、逐字段与段写入入口](../../../topic/common/rvv-point-kernel/perf/src/bench_indexed_xyz_store.cpp)
[^eigen-order]: [Eigen 小矩阵与阈值求值顺序](RVV%20Eigen%20Expression%20Semantic%20Alignment.zh.md)
[^rounding]: [浮点转整数与舍入状态](RVV%20Float-to-Int%20Rounding%20and%20FRM.zh.md)
[^staging]: [多字段压缩的字段对应和写回数](RVV%20Multi-Field%20Compress%20Staging.zh.md)
