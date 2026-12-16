# 剖析与编译证据

用于复筛或进入优化工作后的定向核查。

复筛时先汇总全部暂缓项的疑问，按可共用的输入和证据安排编译诊断、剖析或测量，再核对结论对各项的适用性。

## 确定要回答的问题

- **复筛。** 找出决定是否立项的缺口，优先看已有材料能否补足。例如源码可证明某分支遍历整个输入数组，实际应用会不会走到它需要从调用记录确认。
- **优化验证。** 已经确定改法的方向时，核对普通路径的实现，再验证候选能否保留行为并降低所测入口的耗时。检查结果也可以推翻原先的收益假设。

## 确认热点

- **输入的来源。** 优先用用户提供的场景、已有应用记录或项目基准。只有示例和测试时，说明它们覆盖哪条路径、哪些规模或布局，把实际使用频率和未观测的输入分布标为未知。
- **定位所耗时间。** 用已有分段计时或调用链区分自身计算和被调函数的时间。遇到内联模板，在实际调用方核对对应片段。[Linux `perf report` 的开销统计](https://man7.org/linux/man-pages/man1/perf-report.1.html#OVERHEAD_CALCULATION)
- **采样入口。** 在可运行的 Linux 目标上，可用 `perf record -e cycles -g -o <记录文件> -- <现有程序及参数>`，再以 `perf report -i <记录文件> --stdio` 查看调用链。用 `--no-children` 查看自身占比，记录事件及分母。[Linux `perf record`](https://man7.org/linux/man-pages/man1/perf-record.1.html) · [Linux `perf report`](https://man7.org/linux/man-pages/man1/perf-report.1.html)
- **了解处理量。** 结合调用次数、每次迭代次数和耗时理解结果。内层很短、外层反复执行时，核对跨外层批处理的空间。[Intel Advisor 循环与迭代次数](https://www.intel.com/content/www/us/en/docs/advisor/user-guide/2025-1/analyze-loop-call-count.html)

## 核对现有构建

- **找到实际编译命令。** 从 `compile_commands.json` 等构建记录中找包含目标函数的编译单元。保留优化级别、指令集、浮点选项、宏和依赖，确认编译的是所选源码和目标类型。诊断产物放临时目录。
- **看编译诊断。** Clang 可加 `-Rpass=loop-vectorize -Rpass-missed=loop-vectorize -Rpass-analysis=loop-vectorize`。查同一代码块内能合并的独立操作时，可把通道改成 `slp-vectorizer`。GCC 用 `-fopt-info-vec-all` 收集诊断，`-fopt-info-vec-missed` 可单看未向量化的部分。[LLVM 向量化诊断](https://llvm.org/docs/Vectorizers.html#diagnostics) · [GCC 优化诊断](https://gcc.gnu.org/onlinedocs/gcc/Developer-Options.html#index-fopt-info)
- **解释诊断。** 关联实际类型和内联调用，区分语义或依赖限制、编译器无法证明的条件，以及成本模型对短循环、运行时检查和间接访存的判断。[GCC 向量化成本模型](https://gcc.gnu.org/onlinedocs/gcc/Optimize-Options.html#index-fvect-cost-model) · [LLVM 的指针检查和规约](https://llvm.org/docs/Vectorizers.html#features)
- **核对比较对象。** 查最终被调函数或内联调用处的指令，确认分流、向量循环和尾部。以当前普通构建为基线，保留自动向量化和依赖后端，在同一目标、优化级别、浮点约定和输入下做对照。

## 估计能影响的时间

- **局部与整次调用。** 有同一负载的分段时间时，令 $p$ 为待改片段占原入口时间的比例，$s$ 为片段加速比。其余耗时相同且无额外开销时，入口加速比估计为 $1 / ((1-p)+p/s)$。以分段时间确定 $p$，将采样事件占比按实际含义报告。[Amdahl 并行加速上限](https://www.cs.cmu.edu/~18742/papers/Amdahl1967.pdf)
- **代入耗时。** 原入口耗时 100 微秒，片段用 20 微秒。片段提速两倍后剩 10 微秒，整次调用约提速 1.11 倍。计入新增重排、分流和复制的时间后再估算。
- **读写流量。** 核对每条记录读写或复制多少字节。若传输已接近所用缓存或内存层的带宽，优先查看能否减少数据搬运。[Roofline 模型](https://amcr.lbl.gov/departments/computer-science-department/ppan/roofline-performance-model/)
- **按索引取数据。** 保留实际索引的局部性和工作集大小，用连续、跨步或乱序输入做对照，检查取数等待和计算各占多少。[Spatter 访存研究](https://www.aaronvose.net/p220-lavin.pdf#page=5) · [AVX2 间接读取实测](https://johnnysswlab.com/when-vectorization-hits-the-memory-wall-investigating-the-avx2-memory-gather-instruction/)
- **RVV 条件。** 核对不满一批时的处理、掩码和类型转换，以及寄存器分组带来的读写成本。分别记录生成的指令与目标设备上的耗时。[RISE RISC-V 优化指南](https://riscv-optimization-guide.riseproject.dev/#optimizing-vector) · [RVV 实板案例](https://arxiv.org/html/2605.10860v2#S6)
