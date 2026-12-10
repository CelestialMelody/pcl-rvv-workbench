# 主题 Make 构建与验证

- 以点字段用例 `test_indexed_store3.cpp` 为例，从主题选择追到单文件对象、RVV 测试驱动和 QEMU（仿真器）输出。运行命令和产物的快速入口见[主题命令速查](../../../topic/common/rvv-point-kernel/doc/run-command.md)。

## 配置读取与主题选择

**根配置从哪里读**

- 根 Makefile 以自己的位置为 `ROOT`。它依次加载公共默认值、可选的本机配置和路径解析规则[^root-make]。

```make
ROOT := $(abspath $(dir $(lastword $(MAKEFILE_LIST))))
include $(ROOT)/config/default.mk
-include $(ROOT)/config/local.mk
include $(ROOT)/mk/env.mk
```

- 默认值用 `?=` 接收已存在的环境值。本机文件的普通赋值可覆盖默认值，命令行赋值优先。本机路径放在 Git 忽略的 `config/local.mk`[^defaults]<sup>,</sup>[^build-config]。
- `root_path` 对相对路径加上 `ROOT`，绝对路径直接使用。`tool_path` 在字段包含斜杠时解析路径，简单程序名交给 `PATH`。`sh_quote` 为传入命令的路径和标签保留单个参数的边界[^env-make]。
- Make 内置的 `CXX=g++` 由 `CROSS_PREFIX` 构成的交叉编译器替换。显式指定的 `CXX` 直接使用。解析出的可执行文件位置既用于实际命令，也可作为 Make 的文件依赖[^env-make]。

**主题和模式**

- 根入口检查普通或分组主题的 Makefile，并按 `TOPIC` 载入对应入口。`check-config` 读取主题声明的源文件、头、库和输出位置。仿真器与反汇编器在各自入口检查。检查会指出缺失输入以及覆盖源码或安装目录的输出位置[^root-make]<sup>,</sup>[^input-check]<sup>,</sup>[^shared-make]。
- 点字段主题为测试驱动声明两个源集合[^topic-make]。

```make
COMPILE_SOURCE := $(TEST_DIR)/src/compile_api.cpp
PROGRAM_SOURCES := $(TEST_SOURCES) $(COMPILE_SOURCE)
PROGRAM_SOURCES_compiler-auto-vec := $(CASE_DIR)/test_field_offsets.cpp $(CASE_DIR)/test_index_offset_bound.cpp $(COMPILE_SOURCE)
PROGRAM_SOURCES_rvv := $(PROGRAM_SOURCES)
BUILD_MODES := compiler-auto-vec rvv
MODE_FLAGS_compiler-auto-vec := -U__RVV10__
MODE_FLAGS_rvv := -D__RVV10__
```

- `compiler-auto-vec` 编译两项字段特征用例及编译覆盖源，`rvv` 编译十四项用例及编译覆盖源。`test_indexed_store3.cpp` 只进入 `rvv` 集合。两侧共享优化级别、指令集、向量位宽和 Eigen 配置，由宏选择 PCL 显式 RVV（RISC-V 向量扩展）实现。关闭宏的一侧仍使用带 V 扩展的指令集[^topic-make]<sup>,</sup>[^defaults]。
- 用例共享头来自主题 `test/include/`，被测原语来自所选 PCL 源码目录。PCL 安装提供生成配置，Eigen、Boost 和 GoogleTest 来自依赖安装，`gtest_main` 提供测试驱动的入口[^topic-make]。

## 源集合与逐文件对象

- `mode_sources` 优先使用模式声明的集合，否则读取公共集合。空集合和重复源文件基名在生成规则时被报告。下面的路径函数把模式和源码基名映射到对象文件[^shared-make]。

```make
binary = $(TOPIC_BUILD_ROOT)/$(1)/$(PROGRAM_NAME)
mode_sources = $(if $(filter undefined,$(origin PROGRAM_SOURCES_$(1))),$(PROGRAM_SOURCES),$(PROGRAM_SOURCES_$(1)))
source_key = $(basename $(notdir $(1)))
object = $(TOPIC_BUILD_ROOT)/$(1)/obj/$(call source_key,$(2)).o
objects = $(foreach source,$(call mode_sources,$(1)),$(call object,$(1),$(source)))
```

- 对本例而言，输入 `test_indexed_store3.cpp` 形成 `rvv/obj/test_indexed_store3.o`。`compile_command` 用模式选宏，用 `-I` 带入头目录。`-MMD` 记录本编译单元实际读取的项目头，`-MF` 指定对象旁的 `.d` 文件，`-MT` 指出归属的对象目标，`-MP` 为所列头部依赖补空规则[^shared-make]。

## 命令记录与链接集合

**命令决定产物能否复用**

- 一个对象对应一份 `.o.command`，一个驱动对应一份链接 `.command`。Make 每次构建都通过 `FORCE` 检查实际命令。记录中包含工作目录和经过引用的程序参数，内容相同就保留时间戳，变化时更换记录[^shared-make]<sup>,</sup>[^record-command]。

```make
$(call object,$(1),$(2)): $(call object,$(1),$(2)).command $(2) $(CXX_PATH) $(MAKEFILE_LIST) | check-config
```

- 对象依赖源文件、命令记录、解析到的编译器和已加载的 Make 配置。`| check-config` 让输入检查先执行，检查目标本身的更新时间不触发重编。匹配的 `.d` 另外提供头依赖[^shared-make]。

**对象如何进入驱动**

- 链接命令逐项列出当前模式的对象。移除一个用例时，链接记录中的对象列表随之变化，驱动按新的列表重新生成。构建目录里可能还有旧对象，是否参与链接以当前列表为准。修改 Makefile 也可能触发其依赖对象重编[^shared-make]<sup>,</sup>[^record-command]。

| 默认位置 `build/topic/<topic>/<mode>/` 下的文件 | 谁生成、谁读取 |
| --- | --- |
| `obj/<name>.o.command` | 记录工具写入，Make 用它检查该对象的编译条件 |
| `obj/<name>.o` | 编译器生成，链接器按当前源集合读取 |
| `obj/<name>.o.d` | 编译器生成，Make 据此判断头文件变化 |
| `test_point_kernel.command` | 记录工具写入链接参数和对象列表，Make 据此判断是否重链 |
| `test_point_kernel` | 链接器生成，QEMU 加载并运行 |

## 头文件依赖与配置切换

- 同一配置下仅编辑 `test_indexed_store3.cpp` 时，它自己的对象重编，`rvv` 驱动重新链接。编辑共享 `point_data.hpp` 时，实际包含该头的对象根据各自 `.d` 重编[^shared-make]。
- Make 载入 `.d` 前运行记录工具的 `--check`。例如更换 `PCL_SOURCE` 改变头目录时，旧编译上下文随之失效。新构建按当前参数生成命令记录和头依赖[^shared-make]<sup>,</sup>[^record-command]。
- `DRY_RUN=1` 走预览配方，检查输入并展示两个模式计划执行的编译、链接和运行命令。实际构建时才写入对象和命令记录。失败时 Make 的目标链停止[^shared-make]<sup>,</sup>[^root-make]。

## QEMU 与测试选择

- 常规 `verify` 分三次运行，选择两种模式的字段特征及 RVV 读写用例。指定 `TEST_FILTER` 则在 RVV 驱动中运行匹配项。以下是主题的选择分支[^topic-make]。

```make
verify: build check-qemu
ifeq ($(strip $(TEST_FILTER)),)
	$(call run_program,compiler-auto-vec,traits,$(GTEST_ARGS) '--gtest_filter=RVVPointTraits.*')
	$(call run_program,rvv,traits,$(GTEST_ARGS) '--gtest_filter=RVVPointTraits.*')
	$(call run_program,rvv,load-store,$(GTEST_ARGS) '--gtest_filter=RVVPointLoadStore.*')
else
	$(call run_program,rvv,selection,$(GTEST_ARGS) $(call sh_quote,--gtest_filter=$(TEST_FILTER)))
endif
```

- 这三段常规输出各含 2、2、12 项通过结果。筛选阶段使用 GoogleTest 的空注册和空选择失败选项。所有预期调用成功后，主题才显示最终 `[PASS]`[^topic-make]。
- `run_program` 将目标系统根目录（sysroot）传给 QEMU 的 `-L`。已指定 `SYSROOT` 时按配置查找，留空时向选定编译器查询。`-E LD_LIBRARY_PATH=…` 为目标程序指定 GoogleTest 共享库位置[^shared-make]。
- 公共命令应用通过 `--echo` 保留 GoogleTest 原始输出。完整日志进入同一次调用的 `LOG_ROOT/<topic>/<run_id>/`，单项运行的原始输出在 `verify-rvv-selection.log`[^env-make]<sup>,</sup>[^shared-make]<sup>,</sup>[^console-guide]。

## 文件与日常操作

- 从工作台根执行下列命令。要核对参数可给 `verify` 加 `DRY_RUN=1`，要筛选输入和断言可查点字段测试教程[^test-guide]。

```bash
make check-config
make build
make verify
```

- `perf-build`、`perf-check` 和 `perf-asm` 把程序名和本次 `RUN_ID` 交给子 Make，再用普通 C++ 与显式 RVV 两种模式展开同一组构建规则。本地性能程序产物及日志进入各自的 `perf/` 子目录[^topic-make]<sup>,</sup>[^perf-guide]。
- Make 工具自身的阶段验收按工具测试保留规则存放[^tool-validation]。

## 参考资料

[^root-make]: [根 Makefile 的配置读取、主题选择和失败处理](../../../Makefile)
[^defaults]: [公共构建默认值](../../../config/default.mk)
[^build-config]: [主题构建的输入和配置优先级](../../config/topic-build.md)
[^env-make]: [路径、工具和运行编号的解析](../../../mk/env.mk)
[^input-check]: [配置检查入口](../../../util/mk/check_inputs.py)
[^shared-make]: [对象规则、链接、增量判断和仿真执行](../../../mk/topic.mk)
[^topic-make]: [点字段主题的源集合、模式及验证目标](../../../topic/common/rvv-point-kernel/Makefile)
[^record-command]: [命令记录的比较与写入](../../../util/mk/record_command.py)
[^console-guide]: [公共终端与命令执行](../console/tutorial.md)
[^test-guide]: [点字段测试的数据与判定](../common/rvv-point-kernel/tutorial.md)
[^perf-guide]: [四项 xyz 性能程序](../common/rvv-point-kernel/tutorial.md#性能程序的三种方法)
[^tool-validation]: [工作台工具验收与测试保留](../../../.agents/skills/pcl-workbench-validation/SKILL.md#工具验收)
