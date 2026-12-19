# xyz 性能程序的构建入口

**同源双构建**

- 主题 Makefile 根据 `BENCH` 选择 `PROGRAM_NAME`，子 Make 用下面的规则编译对应的 `perf/src/bench_*.cpp`[^parent]<sup>,</sup>[^source]。

```makefile
PROGRAM_SOURCES := $(TOPIC_DIR)/perf/src/$(PROGRAM_NAME).cpp
override MODE_FLAGS_compiler-auto-vec := -U__RVV10__
override MODE_FLAGS_rvv := -D__RVV10__
ifeq ($(TOPIC_VERSION),v0)
override MODE_FLAGS_compiler-auto-vec += -DXYZ_BENCH_NO_POINT_TRAITS
endif
```

- `compiler-auto-vec` 使用普通 C++ 循环并允许编译器自动向量化，`rvv` 使用显式向量入口。两侧沿用共享构建的优化级别和指令集。`v0` 可在没有公共头的树上独立检查范围。默认 `v1` 两侧的字段检查与显式侧的读写原语从 `perf/pcl-overlay/common/include/` 读取。`pcl` 使用所选 PCL 源码中的实现。两种版本构造输入的普通点类型都来自选定 PCL[^source]<sup>,</sup>[^make-guide]。

**检查与产物**

- `v1` 和 `pcl` 的 `perf-check` 对两份程序分别运行 `--check`，输出 QEMU（指令集模拟器）字段检查日志。
- `perf-asm` 使用[共用反汇编导出](../../../../../util/lib/python/perf/disassembly.py.md)提取基线侧的 `*_xyz_auto`，以及显式侧的 `*_xyz_fields`、`*_xyz_segment`，并核对每份 `.asm` 是否含指定函数标签。可从[性能程序命令](../../../../../../../topic/common/rvv-point-kernel/doc/run-command.md#xyz-读写性能程序)执行这两项[^source]。

## 参考资料

[^source]: [模式宏、验证规则及反汇编导出](../../../../../../../topic/common/rvv-point-kernel/perf/mk/bench.mk)
[^parent]: [主题命令到性能子 Make 的分派](../../Makefile.md)
[^make-guide]: [共享 Make 构建教程](../../../../../../topic/topic-make/build.md)
