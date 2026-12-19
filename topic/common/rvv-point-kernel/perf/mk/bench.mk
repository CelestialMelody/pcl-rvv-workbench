# 用途：从同一源构建普通 C++ 和显式 RVV 性能程序，核对字段并导出热函数反汇编。
# 输入：所选 bench 的 C++ 源码、PCL 读写头副本及工作台交叉配置。
# 输出：两份目标程序，QEMU 检查日志和三个函数的 .asm 文件。
# 使用：从工作台根执行 make perf-build、make perf-check、make perf-asm。
# 文件说明：doc/mirror/topic/common/rvv-point-kernel/perf/mk/bench.mk.md
PROGRAM_SOURCES := $(TOPIC_DIR)/perf/src/$(PROGRAM_NAME).cpp
override MODE_FLAGS_compiler-auto-vec := -U__RVV10__
override MODE_FLAGS_rvv := -D__RVV10__
ifeq ($(TOPIC_VERSION),v0)
override MODE_FLAGS_compiler-auto-vec += -DXYZ_BENCH_NO_POINT_TRAITS
endif
TOPIC_BUILD_ROOT := $(TOPIC_BUILD_ROOT)/perf
TOPIC_INCLUDE_DIRS := $(TOPIC_DIR)/perf/include $(ROOT)/util/lib/cpp $(POINT_OVERLAY_INCLUDE) $(PCL_INCLUDE_DIRS)
operation := $(if $(filter %_store,$(PROGRAM_NAME)),store,load)
symbol := $(operation)_xyz
TOPIC_REQUIRED_FILES := $(PCL_REQUIRED_FILES) \
  $(addprefix $(PCL_SOURCE_ROOT)/common/include/pcl/,point_types.h impl/point_types.hpp)
TOPIC_LOG_ROOT := $(TOPIC_LOG_ROOT)/perf

include $(ROOT)/mk/topic.mk

.PHONY: verify asm check-objdump
verify: build check-qemu
	$(call run_program,compiler-auto-vec,xyz,--check)
ifneq ($(TOPIC_VERSION),v0)
	$(call run_program,rvv,xyz,--check)
endif
ifeq ($(DRY_RUN),0)
	@$(PRINT_STATUS) info qemu $(PROGRAM_NAME) --path $(call sh_quote,$(TOPIC_LOG_ROOT))
	@$(PRINT_STATUS) pass verify $(PROGRAM_NAME)
endif

OBJDUMP ?= $(CROSS_PREFIX)objdump
OBJDUMP_EXECUTABLE := $(call tool_path,$(OBJDUMP))
check-objdump:
	@$(CHECK_INPUTS) --label $(PROGRAM_NAME)/asm --tool OBJDUMP $(call sh_quote,$(OBJDUMP_EXECUTABLE))

define dump_function
@$(RUN_COMMAND) --phase asm --label $(2) $(PREVIEW_OPTION) \
  --log $(call sh_quote,$(TOPIC_LOG_ROOT)/$(2).asm) -- \
  $(call sh_quote,$(PYTHON_EXECUTABLE)) -B $(call sh_quote,$(ROOT)/util/lib/python/perf/disassembly.py) \
  $(call sh_quote,$(OBJDUMP_EXECUTABLE)) $(call sh_quote,$(call binary,$(1))) $(2)
endef
asm: build check-objdump
	$(call dump_function,compiler-auto-vec,$(symbol)_auto)
ifneq ($(TOPIC_VERSION),v0)
	$(call dump_function,rvv,$(symbol)_fields)
	$(call dump_function,rvv,$(symbol)_segment)
endif
ifeq ($(DRY_RUN),0)
	@$(PRINT_STATUS) info asm $(PROGRAM_NAME) --path $(call sh_quote,$(TOPIC_LOG_ROOT))
endif
