# 构建与验证法线平面计数

[总览](tutorial.md) · **构建与验证** · [实板采集](board-benchmark.md) · [离线报告](report.md) · [离线绘图](plot.md)

`make verify` 和 `make perf-check` 都会在 QEMU（指令集模拟器）里运行程序。前者用测试驱动检查模型行为，后者运行即将部署到板卡的性能程序，检查它构造的输入和计数结果。Make 怎样在它们之间切换？

在工作台根目录按[环境说明](../../../README.md#配置与预览)准备工具和依赖。本篇使用 `COUNT_VERSION=pcl`。两种模式都直接读取所选 PCL 源码中的模型模板，`BENCH=count-contiguous` 让性能程序按连续索引访问点云[^topic-make]<sup>,</sup>[^bench-make]。

## 两类程序分别检查什么

| 目标 | 构建或运行的程序 | 可以观察到什么 |
| --- | --- | --- |
| `build` | `test_normal_plane` | 两种模式的测试驱动 |
| `verify` | `test_normal_plane` | QEMU 中的 GoogleTest 结果 |
| `perf-build` | `bench_count-contiguous` | 两种模式的性能程序 |
| `perf-check` | 同一性能程序加 `--check` | 每种规模返回多少内点 |
| `perf-asm` | 读取性能程序的机器码 | 两份反汇编及指令检查结果 |

先在主机检查输入、构建并验证。`verify` 自己依赖 `build`，把两条命令分开执行，可以观察第二次是否复用刚刚编译的对象[^input-check]<sup>,</sup>[^shared-make]。

```bash
topic=sample_consensus/normal-plane/count-within-distance
make check-config TOPIC="$topic" COUNT_VERSION=pcl
make build TOPIC="$topic" COUNT_VERSION=pcl
make verify TOPIC="$topic" COUNT_VERSION=pcl
```

普通 C++ 和显式 RVV（RISC-V 向量扩展）分别运行同一套 PCL 原生测试和工作台用例。先看每种模式的 GoogleTest 摘要，再看末尾是否有 `[PASS] verify`。临界阈值附近的用例会专门核对路径差异，判断依据见[单项测试](../../../topic/sample_consensus/normal-plane/count-within-distance/doc/test-command.md)和[临界点与总计数](../sample_consensus/normal-plane/count-within-distance/report.md#临界点与总计数)。

## 源集合与逐文件对象

### 两种模式如何选源码

主题 Makefile 先把默认程序名设为 `test_normal_plane`。如果子 Make 指定了 `bench_$(BENCH)`，就改读性能程序的构建规则[^topic-make]。

```make
PROGRAM_NAME := test_normal_plane
ifeq ($(PROGRAM_NAME),bench_$(BENCH))
include $(TOPIC_DIR)/perf/mk/bench.mk
else
PROGRAM_SOURCES := $(PCL_TEST_SOURCE) $(sort $(wildcard $(TOPIC_DIR)/test/src/case/*.cpp))
```

测试驱动把 PCL 的 `test_sample_consensus_plane_models.cpp` 和工作台 `test/src/case/` 下的用例编在一起。两个模式都传入 `-DPCL_NO_PRECOMPILE` 和 `-fno-fast-math`，在驱动中实例化模型模板。普通 C++ 侧用 `-U__RVV10__` 关闭项目显式向量入口，`rvv` 侧用 `-D__RVV10__` 打开显式 RVV 实现。两侧都使用相同的优化级别与目标指令集，普通侧仍允许编译器自动向量化[^topic-make]<sup>,</sup>[^defaults]。

如果改用当前默认补丁版本，构建规则会在 `pcl-overlay/` 中准备候选头文件，显式侧优先读取副本。要确认某次编译实际读到了哪一份实现，可以在对象旁的 `.o.d` 里搜索 `sac_model_normal_plane.hpp`[^overlay]<sup>,</sup>[^topic-make]。

### 从文件名找到对象

如果主题为当前模式单列了源文件，`mode_sources` 就用这份清单，否则用公共清单。空清单或同一模式下有两个同名源文件都会报错。下面的路径函数把模式和源码基名映射到对象文件[^shared-make]。

```make
binary = $(TOPIC_BUILD_ROOT)/$(1)/$(PROGRAM_NAME)
mode_sources = $(if $(filter undefined,$(origin PROGRAM_SOURCES_$(1))),$(PROGRAM_SOURCES),$(PROGRAM_SOURCES_$(1)))
source_key = $(basename $(notdir $(1)))
object = $(TOPIC_BUILD_ROOT)/$(1)/obj/$(call source_key,$(2)).o
objects = $(foreach source,$(call mode_sources,$(1)),$(call object,$(1),$(source)))
```

以显式侧为例。把 `rvv` 和 `test_indexed_tail.cpp` 分别代入 `object` 的 `$(1)` 和 `$(2)`。`source_key` 先去掉目录和扩展名，拼回模式目录和 `.o` 后缀，就得到了 `rvv/obj/test_indexed_tail.o`。这也解释了为什么同一模式下的源文件不能同名，它们会写入同一个对象文件。

`compile_command` 用模式选宏，用 `-I` 带入头目录。`-MMD` 记录本编译单元实际读取的项目头，`-MF` 指定对象旁的 `.d` 文件，`-MT` 指出归属的对象目标，`-MP` 为所列头部依赖补空规则[^shared-make]。

## 命令记录与链接集合

### 命令决定产物能否复用

一个对象对应一份 `.o.command`，一个驱动对应一份链接 `.command`。Make 每次构建都通过 `FORCE` 检查实际命令。记录中包含工作目录和经过引用的程序参数，内容相同就保留时间戳，变化时更换记录[^shared-make]<sup>,</sup>[^record-command]。

```make
$(call object,$(1),$(2)): $(call object,$(1),$(2)).command $(2) $(CXX_PATH) $(MAKEFILE_LIST) | check-config
```

对象依赖源文件、命令记录、解析到的编译器和已加载的 Make 配置。`| check-config` 让输入检查先执行，检查目标本身的更新时间不触发重编。匹配的 `.d` 另外提供头依赖[^shared-make]。

### 对象如何进入驱动

链接命令逐项列出当前模式的对象。移除一个用例源文件时，链接记录中的对象列表随之变化，驱动按新的列表重新生成。构建目录里可能还有旧对象，是否参与链接以当前列表为准。修改 Makefile 也可能触发其依赖对象重编[^shared-make]<sup>,</sup>[^record-command]。

| 默认位置 `build/topic/<topic>/<version>/<mode>/` 下的文件 | 谁生成、谁读取 |
| --- | --- |
| `obj/<name>.o.command` | 记录工具写入，Make 用它检查该对象的编译条件 |
| `obj/<name>.o` | 编译器生成，链接器按当前源集合读取 |
| `obj/<name>.o.d` | 编译器生成，Make 据此判断头文件变化 |
| `test_normal_plane.command` | 记录工具写入链接参数和对象列表，Make 据此判断是否重链 |
| `test_normal_plane` | 链接器生成，QEMU 加载并运行 |

## 头文件依赖与配置切换

同一配置下只改 `test_indexed_tail.cpp`，普通和显式两侧都编译了这份源码，所以各重编一个对应对象，再分别重链。改共享的 `normal_plane_model.hpp` 时，哪些对象受影响取决于各自的 `.o.d`。可从[尾段用例](../../../topic/sample_consensus/normal-plane/count-within-distance/test/src/case/test_indexed_tail.cpp)查看这个头文件的引用。

Make 载入 `.d` 前运行记录工具的 `--check`。例如更换 `PCL_SOURCE` 改变头目录时，旧编译上下文随之失效。新构建按当前参数生成命令记录和头依赖[^shared-make]<sup>,</sup>[^record-command]。

`DRY_RUN=1` 走预览配方，检查输入并展示两个模式计划执行的编译、链接和运行命令。实际构建时才写入对象和命令记录。失败时 Make 的目标链停止[^shared-make]<sup>,</sup>[^root-make]。

## QEMU 与测试选择

`verify` 使用 QEMU运行交叉编译得到的程序。它把 PCL 的 `sac_plane_test.pcd` 作为测试数据传给驱动，指定 `TEST_FILTER` 时还会把用例名传给 GoogleTest。在 `pcl` 版本下，两种模式都执行所选用例[^topic-make]。

```bash
topic=sample_consensus/normal-plane/count-within-distance
make verify TOPIC="$topic" COUNT_VERSION=pcl TEST_FILTER=NormalPlaneCount.IndexedXYZTail
```

在两种模式的 `[ RUN      ]` 行核对用例名，再看是否通过。这个用例会打乱索引顺序、跳过部分点并重复访问某些点。下文的 `count-contiguous` 则按顺序连续访问。即使访问项数相同，两种输入也可能得到不同的内点数[^test-guide]<sup>,</sup>[^fixture]。

`run_program` 将目标系统根目录（sysroot）传给 QEMU 的 `-L`。已指定 `SYSROOT` 时按配置查找，留空时向选定编译器查询。`-E LD_LIBRARY_PATH=…` 为目标程序指定 GoogleTest 共享库位置[^shared-make]。

公共命令执行器通过 `--echo` 保留 GoogleTest 原始输出。完整日志进入同一次调用的 `<LOG_ROOT>/<topic>/<run_id>/<version>/`，单项运行的两份输出分别在 `verify-compiler-auto-vec-selection.log` 和 `verify-rvv-selection.log`[^env-make]<sup>,</sup>[^shared-make]<sup>,</sup>[^console-guide]。

## 性能程序如何切换构建模式

运行以下命令时，主题 Makefile 将 `perf-build`、`perf-check`、`perf-asm` 分别转成 `build`、`verify`、`asm`。它再次调用 Make，在命令行指定 `PROGRAM_NAME=bench_count-contiguous`，让前面的条件分支选中 `perf/mk/bench.mk`。后两条命令也会先构建所需程序[^topic-make]<sup>,</sup>[^bench-make]。

```bash
topic=sample_consensus/normal-plane/count-within-distance
make perf-build TOPIC="$topic" COUNT_VERSION=pcl BENCH=count-contiguous
make perf-check TOPIC="$topic" COUNT_VERSION=pcl BENCH=count-contiguous
make perf-asm TOPIC="$topic" COUNT_VERSION=pcl BENCH=count-contiguous
```

`bench.mk` 选择 `bench_normal_plane.cpp`，给两个模式都加上 `-DNORMAL_PLANE_BENCH_CONTIGUOUS`。两份程序的名字一样，分别位于 `build/topic/<TOPIC>/pcl/perf/count-contiguous/` 的 `compiler-auto-vec/` 和 `rvv/` 下。两边最终测量的都是 `normal_plane_count_call()` 中的公开计数调用[^driver]。

```cpp
  return model.PclModel::countWithinDistance(plane, threshold);
```

`perf-check` 在 QEMU 中给性能程序传入 `--check`。先看 `benchmark` 和 `method`，再按 `indices` 找到相同规模的输出。两种方法的 `inliers` 都应符合输入构造时的预期。这里不产生实板计时样本[^fixture]。

`perf-asm` 用 `nm` 找符号，用 `objdump` 把机器码转成可读指令。打开终端提示目录下的 `count-compiler-auto-vec.asm` 和 `count-rvv.asm`。检查脚本在普通侧查双精度 `acos` 调用，在显式侧查分段坐标读取、法线索引读取、阈值比较和掩码计数等指令[^inspect]。

实板采集会在本批独立目录重新执行 `perf-asm`。下一篇[实板采集](board-benchmark.md)跟着这些程序上板，查看计时请求怎样变成一条样本。

## 参考资料

[^topic-make]: [法线平面计数的版本、源文件与目标](../../../topic/sample_consensus/normal-plane/count-within-distance/Makefile)
[^bench-make]: [性能程序的源码选择、检查与反汇编](../../../topic/sample_consensus/normal-plane/count-within-distance/perf/mk/bench.mk)
[^input-check]: [配置检查入口](../../../util/mk/check_inputs.py)
[^shared-make]: [对象规则、链接、增量判断和仿真执行](../../../mk/topic.mk)
[^defaults]: [公共构建默认值](../../../config/default.mk)
[^overlay]: [按主题准备 PCL 源码副本](../../../mk/pcl-overlay.mk)
[^record-command]: [命令记录的比较与写入](../../../util/mk/record_command.py)
[^root-make]: [根 Makefile 的配置读取、主题选择和失败处理](../../../Makefile)
[^test-guide]: [测试输入与单项复跑](../../../topic/sample_consensus/normal-plane/count-within-distance/doc/test-command.md)
[^fixture]: [计时输入、输出检查与计时区间](../../../topic/sample_consensus/normal-plane/count-within-distance/perf/include/bench_normal_plane.hpp)
[^env-make]: [路径、工具和运行编号的解析](../../../mk/env.mk)
[^console-guide]: [公共终端与命令执行](../console/tutorial.md)
[^driver]: [公开计数调用和任务选择](../../../topic/sample_consensus/normal-plane/count-within-distance/perf/src/bench_normal_plane.cpp)
[^inspect]: [最终程序的符号与指令检查](../../../topic/sample_consensus/normal-plane/count-within-distance/perf/util/inspect_binary.py)
