# RVV 数学函数求系数

1. 先写出拟合变量、区间和误差指标。例如，`exp(r)` 的约化区间为 `[-ln2/2, ln2/2]`，应把相对误差目标与完整指数重构一起检查。
2. 按[方法对照](#1-总览三种求系数层次)选择 Remez 交换法、密集网格优化、线性规划（LP）或 Sollya。求解后重新计算量化成 `float` 的系数在约化、求值和重构各阶段的误差[^highs]<sup>,</sup>[^sollya]。
3. 工作台提供反余弦的拟合与验证。函数模型与输入限制见[数学函数索引](README.zh.md)，现行拟合见[数学主题命令](../../../../topic/common/rvv-math/acos/doc/run-command.md#在工作台求系数)。

## 求解方法与比较

### 1. 总览：三种「求系数」层次

| 层次 | 优化问题 | 常用方法 |
| --- | --- | --- |
| 离散线性规划 | 在有限网格上最小化所有采样点的最大误差，近似式对未知系数为线性 | HiGHS，例如通过 SciPy 的 `linprog`[^highs] |
| 数值优化 | 交替更新误差极值点，或在固定网格上直接搜索系数 | Remez 交换法、Powell 法 |
| 区间上的浮点系数逼近 | 在指定区间和基函数上求有限精度系数 | Sollya `fpminimax`[^sollya] |

#### 1.1 Remez：交换法（remez1）与密栅优化（remez2）

- 研究记录中的 `remez1` 是交换法。对于一个有 \(n+1\) 个系数、满足交换法条件的基，从 \(n+2\) 个参考点解出多项式系数和交替误差幅值 \(E\)。再找误差极值、按符号交替更新参考点并迭代。使用奇次等受限基时，要核对参考点和基在拟合区间内的条件。
- `remez2` 是记录中的密集网格配方名。它从 LP 解等初值出发，用 Powell 法搜索系数，目标为网格上的最大误差。工作台的反余弦主题按求解器称它为 Powell 配方。[拟合过程](../../../topic/common/rvv-math/acos/tutorial.md#powell-如何使用初值)
- 对线性模型，可以将每个网格点误差的正负两边都约束在共同上界 \(E\) 内，用 LP 最小化 \(E\)。对于 \(\arccos(x)\approx\sqrt{u}Q(u)\)、\(u=1-x\)，可用 \(\sqrt{u}u^i\) 作为基，直接最小化角度误差。PCL SIMD 的八常数式含 \(\sqrt{b_0+b_1x}\)，对八个未知量是非线性的，历史配方用 Nelder–Mead 处理。[两种模型](../../../topic/common/rvv-math/acos/tutorial.md#现有的两种数学结构)
- 网格最大值只覆盖本次采样。独立复核时另取更密的网格、端点和约化切换点，再在实际的 `float` 求值顺序下测量误差。

### 2. 为何 exp 的系数优化目标要看 relative

- 若目标是 `expf` 的相对误差，可在约化区间 \([-\ln 2/2,\ln 2/2]\) 最小化 \(\max_r\lvert e^r-P(r)\rvert/e^r\)。这个区间与 \(n=\operatorname{round}(x/\ln 2)\) 后的余项一致。
- 单项式基 \(1,r,\ldots,r^7\) 的拟合可能对求解器和网格敏感。量化后用同样的 `float` Horner、融合乘加和 \(2^n\) 重构复核候选。[历史七次多项式示例](expf-RVV.zh.md#23-多项式逼近)
- 对 `log1p(u)` 还要单独检查 \(u=0\) 及其邻域。原对数案例的已有系数是早期 LP 解，另一次 LP 求解会受目标函数、采样与量化影响。与指数相同的相对误差汇总需要考虑分母接近零的输入。[对数约化](logf-RVV.zh.md#22-参数与脚本)

### 3. 运行反余弦拟合

- 从工作台根目录执行。先按[拟合环境步骤](../../../../topic/common/rvv-math/acos/doc/run-command.md#在工作台求系数)准备 NumPy 和 SciPy，再运行六系数 Powell 配方。

```bash
make fit TOPIC=common/rvv-math/acos FIT_METHOD=rvv-powell-6
```

- `FIT_METHOD=rvv-angle-lp-6` 可比较同为五次多项式的角度 LP 配方。拟合报告列出采样区间、目标、系数及 float32 位型。源文件中的固定系数以及相同网格上的求解对照见[数学主题报告](../../../topic/common/rvv-math/acos/report.md#32-固定模型和网格的求解对照)。

### 4. 按函数选择拟合目标

| 函数 | 约化变量和多项式 | 首要核对 |
| --- | --- | --- |
| [`atan2`](atan2-RVV.zh.md) | \(t\in[-1,1]\)，奇次核 \(tP(t^2)\) | 核的绝对误差与完整象限角误差分别记录，覆盖零和近轴输入 |
| [`expf`](expf-RVV.zh.md) | \(r\in[-\ln2/2,\ln2/2]\)，七次 \(P(r)\) | 相对误差，复核 \(2^n\) 重构 |
| [`logf`](logf-RVV.zh.md) | \(u=m-1\in[0,1)\)，近似 \(\log(1+u)\) | 检查 \(x\approx1\)、次正规数与特殊值 |
| [`acos`](getAcuteAngle3DRVV.zh.md) | \(u=1-x\)，\(\sqrt{u}Q(u)\) | 弧度误差，两端点以及下游阈值 |
| [`sinf/cosf`](sincos-RVV.zh.md) | \(r\in[-\pi/4,\pi/4]\)，奇次正弦核和偶次余弦核 | 过零、象限切换和高低位约化常量 |

### 5. Sollya 示例

- 用 `fpminimax` 比较量化到指定精度的候选。记录区间、允许的次数、系数格式，以及绝对或相对误差选项。指数可选 \([-\ln2/2,\ln2/2]\) 上的七次相对误差近似，对数可从 \([0,1]\) 上的绝对误差目标开始。参数含义见 Sollya 8.0 手册[^sollya]。
- 给 `atan` 选全次数基与奇次基时，保留各自的多项式形式。用全次数候选做奇延拓时，在负半轴采用 \(-P(-t)\)，并单独核对零点。若限制奇次基后求解不稳，可将 \(t\) 提出并在网格上对基 \(t,t^3,\ldots\) 做线性规划。
- Sollya 可在独立环境运行。对比各候选时仍使用同一组输入、精度和完整链路。

### 6. 工作台的 C++ 正确性验证

- 在工作台根目录准备好交叉构建依赖后运行反余弦和三维锐角测试。其他函数页提供拟合和用例设计参考。[数学主题正确性入口](../../../../topic/common/rvv-math/acos/doc/run-command.md#配置与正确性)

```bash
make verify TOPIC=common/rvv-math/acos
```

- 分别比较数学参考与完整实现，以及采用相同系数、求值顺序的标量和 RVV 链路。用真实目标硬件测量两种输入范围的耗时。[测试与证据矩阵](std-math-vectorization.zh.md#5-测试与证据矩阵)

### 7. 与《atan2 文章》及单元测试的衔接

- `atan2` 参考页给出 Mazzo 文章使用的奇次系数和象限重构。比较候选时，保留相同的分母处理和重构，再分别测量约化核与完整角度的误差[^mazzo]。

## 参考资料

[^mazzo]: [Mazzo 的 atan2 奇次逼近及实现](https://mazzo.li/posts/vectorized-atan2.html)
[^sollya]: [Sollya 8.0 用户手册，含 fpminimax 与参数定义](https://www.sollya.org/sollya-8.0/sollya.php)
[^highs]: [SciPy linprog 的 HiGHS 离散线性规划接口](https://docs.scipy.org/doc/scipy-1.15.3/reference/optimize.linprog-highs.html)
