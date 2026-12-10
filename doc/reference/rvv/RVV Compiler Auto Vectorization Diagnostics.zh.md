# GCC 自动向量化诊断

- 用 GCC 的 `-fopt-info-vec-missed` 查看未采用向量化的理由。常见原因是控制流、访存、别名、归约识别、内联或成本模型[^gcc-opt-info]。
- 通过目标符号的反汇编确认最终生成的指令。点字段性能程序分别导出普通实现、显式逐字段和段指令的热函数。[xyz 性能程序](../../../topic/common/rvv-point-kernel/doc/run-command.md#xyz-读写性能程序)

## 从报告追到机器码

1. 记录实际编译器、源码和实测构建参数，包括优化级别、`-march`、`-mabi`、Eigen 向量配置和 `__RVV10__`。用本次实际参数生成报告。
2. 将报告位置映射到热点。模板实例化与内联可能让行号指向外层函数。某个循环没有诊断时，检查它是否被展开、内联、删除、常量折叠，或位于其他编译单元。
3. 在最终二进制中按符号定位指令。报告中的 `missed` 针对具体的变换，其他循环和显式 RVV（RISC-V 向量扩展）仍可能含向量指令。标量尾段出现 `vfred*` 时，进一步确认它所属的循环[^asm-attribution]。
4. 用测试与符号级反汇编核对执行路径。在目标硬件上测量相同范围的耗时。

## 用工作台生成报告

- 从工作台根执行。以下在独立构建目录用 GCC 编译 `strided_xyz_load`，在公共默认 `CXXFLAGS` 上追加诊断选项。若本机覆盖了 `CXXFLAGS`，保留本次比较所用的参数并追加同一选项。选项未指定文件时，诊断进入该编译命令的日志[^gcc-opt-info]<sup>,</sup>[^topic-build]。

```bash
run_id="vec-missed-$(date -u +%Y%m%dT%H%M%S)"
make perf-asm TOPIC=common/rvv-point-kernel BENCH=strided_xyz_load \
  RUN_ID="$run_id" BUILD_ROOT="build/vec-diagnostics/$run_id" \
  CXXFLAGS='-O3 -fPIC -fno-strict-aliasing -std=c++17 -fopt-info-vec-missed'
```

- 在命令显示的本轮 `perf/` 目录中，查看 `compile-compiler-auto-vec-bench_strided_xyz_load.log`，再对照同一构建的 `load_xyz_auto.asm`。显式 RVV 侧也有单独的编译日志和符号反汇编。默认目录为 `log/topic/common/rvv-point-kernel/<run_id>/perf/`[^bench-asm]<sup>,</sup>[^topic-build]。
- 已经另有独立的 GCC 编译命令时，也可用 `-fopt-info-vec-missed=<file>` 为该编译单元指定报告文件。多条命令需各自归属到源码、构建模式和二进制[^gcc-opt-info]。

## 记录诊断

- 写下生成命令、目标循环、报告中的理由和最终符号中的指令。引用测量结果时，同时注明真实执行的输入、分支和计时边界。

## 参考资料

[^gcc-opt-info]: [GCC 16.1 的向量化诊断选项](https://gcc.gnu.org/onlinedocs/gcc-16.1.0/gcc/Developer-Options.html#index-fopt-info)
[^bench-asm]: [点字段主题对三个热函数的反汇编规则](../../../topic/common/rvv-point-kernel/perf/mk/bench.mk)
[^topic-build]: [编译参数、日志与命令记录](../../mirror/mk/topic.mk.md)
[^asm-attribution]: [按符号范围归属指令的方法](RVV%20Disassembly%20Diagnostic.zh.md)
