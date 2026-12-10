# RVV 技术参考

- 选择要核对的向量机制，按下面的入口找到算例和限制。各案例的用途与当前验证入口见[研究参考总览](../README.md#来源与复用)。
- 验证当前工作台的点字段读写时，[按行为选择单项测试](../../../topic/common/rvv-point-kernel/doc/test-command.md#按行为选择)。导出当前性能程序的指令时，使用[符号级反汇编命令](../../../topic/common/rvv-point-kernel/doc/run-command.md#xyz-读写性能程序)。

## 访存与工作区

- 选择跨步或索引读写、逐字段或段指令时，查[加载与写回策略](RVV%20Load%20Store%20Strategy.zh.md)中的布局条件和实现族对照。
- 决定临时数组是否有必要时，查[工作区与中转策略](RVV%20Buffer%20and%20Staging%20Strategy.zh.md)中的消费者、保序要求和容量检查。
- 将多个命中字段组装成结构体时，查[多字段压缩与组装](RVV%20Multi-Field%20Compress%20Staging.zh.md)中的同一掩码、中转数组和连续字段限制。
- 将辅助函数用于不同点类型时，查[泛型点类型策略](RVV%20Generic%20Point%20Type%20Strategy.zh.md)中的源点和目标点布局、索引上界及回退条件。

## 掩码与向量长度

- 展开条件选择、分桶和有条件除法时，查[条件判断与掩码](Conditional%20Judgment.md)。
- 核对 NaN（非数）、无穷和区间端点是否输出时，查[多谓词掩码合并](RVV%20Mask%20Predicate%20Convergence.zh.md)中的盒裁剪算例。
- 将命中元素按输入顺序写入索引表时，查[保序索引压缩](RVV%20Compress%20Index%20Output.zh.md)中的六通道算例和容量限制。
- 按指令实际返回的长度推进循环时，查[向量长度无关循环](RVV%20VLA.zh.md)。在缩短向量长度后还要归约时，查[尾部策略与跨轮累加](Tail-Agnostic-Tail-Undisturbed.zh.md)。
- 要核算寄存器组、掩码和宽化写回时，查[`vfloat32m2_t` 的选型](Why%20vfloat32m2_t.zh.md)。

## 调试与数值语义

- 从出错的输入定位实际符号与指令时，查[反汇编诊断手册](RVV%20Disassembly%20Diagnostic.zh.md)。要把舍入模式差异做成可干预的实验，查[反汇编调试案例](RVV%20Debugging%20with%20Disassembly.zh.md)。
- 区分编译器生成的指令与显式 RVV 后，查[GCC 自动向量化报告](RVV%20Compiler%20Auto%20Vectorization%20Diagnostics.zh.md)解释循环为何采用或放弃一种变换。
- 将坐标量化成体素索引时，查[浮点转整数与舍入模式](RVV%20Float-to-Int%20Rounding%20and%20FRM.zh.md)的负输入与保存、恢复方法。
- 浮点差异改变像素、阈值或输出顺序时，查[Eigen 表达式语义对齐](RVV%20Eigen%20Expression%20Semantic%20Alignment.zh.md)中的融合乘加、平方根精度和比较位置。
- 核对 PCL 算例中的内建函数名称和常见用途时，查[内建函数参考表](RVV%20Intrinsics%20Used%20in%20PCL.zh.md)。

## 数学函数

- 从[数学函数索引](math/README.zh.md)查约化公式、系数来源、误差和调用方验证。索引也指向反余弦的拟合入口与 Remez、线性规划和 Sollya 的方法对照。

## 规范

- 指令行为见 RVV 1.0 指令集规范。旧资料中的 `riscv-v-spec-1.0.pdf` 指该版本[^rvv-spec]。
- C/C++ 内建函数参数与类型见 RVV Intrinsics 1.0 规范。旧资料中的 `v-intrinsic-spec.pdf` 指这一类规范材料[^intrinsic-spec]。
- 迁入时沿用了文件名，含空格、`.zh.md` 后缀及原有的 `Conditional Judgment.md`。

## 参考资料

[^rvv-spec]: [RISC-V Vector 指令集 1.0 正式规范](https://github.com/riscvarchive/riscv-v-spec/blob/v1.0/v-spec.adoc)
[^intrinsic-spec]: [RISC-V Vector Intrinsics 1.0 正式版本](https://github.com/riscv-non-isa/riscv-rvv-intrinsic-doc/releases/tag/v1.0-ratified)
