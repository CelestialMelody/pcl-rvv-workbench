# 构建两种模式的选点性能程序，在 QEMU 检查输出，并从最终 ELF 核对选点指令。
# 从工作台根运行 make perf-check 或 make perf-asm，BENCH 选择输入。
# 说明见 doc/mirror/topic/sample_consensus/normal-plane/select-within-distance/perf/mk/bench.mk.md。
PROGRAM_SOURCES := $(TOPIC_DIR)/perf/src/bench_select.cpp
TOPIC_BUILD_ROOT := $(TOPIC_BUILD_ROOT)/perf/$(BENCH)
TOPIC_LOG_ROOT := $(or $(SELECT_BOARD_BUILD_LOG),$(TOPIC_LOG_ROOT)/perf/$(BENCH))
TOPIC_INCLUDE_DIRS := $(ROOT)/util/lib/cpp $(SELECT_INCLUDES)
TOPIC_REQUIRED_FILES := $(SELECT_FILES) $(ROOT)/util/lib/cpp/perf/timer.hpp $(PCL_LIB_DIR)/libpcl_common.so
TOPIC_LDLIBS := $(call sh_quote,$(PCL_LIB_DIR)/libpcl_common.so) -pthread -lm
TOPIC_RUNTIME_LIBRARY_PATH := $(PCL_LIB_DIR)
SELECT_DATA_FLAGS := -DNORMAL_PLANE_SELECT_DENSE=$(if $(filter select-dense,$(BENCH)),1,0)
override MODE_FLAGS_compiler-auto-vec += $(SELECT_DATA_FLAGS)
override MODE_FLAGS_rvv += $(SELECT_DATA_FLAGS)

NM ?= $(CROSS_PREFIX)nm
OBJDUMP ?= $(CROSS_PREFIX)objdump
NM_EXECUTABLE := $(call tool_path,$(NM))
OBJDUMP_EXECUTABLE := $(call tool_path,$(OBJDUMP))
.PHONY: verify asm check-asm-tools
verify: build check-qemu
	$(call run_program,compiler-auto-vec,$(BENCH),--check)
ifneq ($(SELECT_VERSION),v0)
	$(call run_program,rvv,$(BENCH),--check)
endif
ifeq ($(DRY_RUN),0)
	@$(PRINT_STATUS) pass verify $(call sh_quote,$(PROGRAM_NAME))
endif

check-asm-tools:
	@$(CHECK_INPUTS) --label $(call sh_quote,$(PROGRAM_NAME)/asm) \
	  --tool NM $(call sh_quote,$(NM_EXECUTABLE)) --tool OBJDUMP $(call sh_quote,$(OBJDUMP_EXECUTABLE))

define dump_select
@$(RUN_COMMAND) --phase asm --label $(call sh_quote,$(PROGRAM_NAME)/$(1)) $(PREVIEW_OPTION) \
  --log $(call sh_quote,$(TOPIC_LOG_ROOT)/select-$(1).asm) -- \
  $(TOPIC_PYTHON) $(call sh_quote,$(TOPIC_DIR)/perf/util/inspect_binary.py) \
  $(call sh_quote,$(NM_EXECUTABLE)) $(call sh_quote,$(OBJDUMP_EXECUTABLE)) $(SELECT_VERSION) $(1) $(call sh_quote,$(call binary,$(1)))
endef

asm: build check-asm-tools
	$(call dump_select,compiler-auto-vec)
ifneq ($(SELECT_VERSION),v0)
	$(call dump_select,rvv)
endif
ifeq ($(DRY_RUN),0)
	@$(PRINT_STATUS) info asm $(call sh_quote,$(PROGRAM_NAME)) --path $(call sh_quote,$(TOPIC_LOG_ROOT))
endif
