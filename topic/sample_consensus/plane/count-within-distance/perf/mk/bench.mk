# 从 make perf-build、perf-check 或 perf-asm 进入，输出计数程序和热点反汇编。
# 说明见 doc/mirror/topic/sample_consensus/plane/count-within-distance/perf/mk/bench.mk.md。
PROGRAM_SOURCES := $(TOPIC_DIR)/perf/src/bench_plane_count.cpp
TOPIC_BUILD_ROOT := $(TOPIC_BUILD_ROOT)/perf/$(BENCH)
TOPIC_LOG_ROOT := $(or $(PLANE_BOARD_BUILD_LOG),$(TOPIC_LOG_ROOT)/perf/$(BENCH))
TOPIC_INCLUDE_DIRS := $(ROOT)/util/lib/cpp $(PLANE_INCLUDES)
TOPIC_REQUIRED_FILES := $(PLANE_FILES) $(ROOT)/util/lib/cpp/perf/timer.hpp
TOPIC_LDLIBS := $(call sh_quote,$(PCL_LIB_DIR)/libpcl_common.so) -pthread -lm
TOPIC_RUNTIME_LIBRARY_PATH := $(PCL_LIB_DIR)
CPPFLAGS += -DPLANE_BENCH='"$(BENCH)"'

NM ?= $(CROSS_PREFIX)nm
OBJDUMP ?= $(CROSS_PREFIX)objdump
NM_EXECUTABLE := $(call tool_path,$(NM))
OBJDUMP_EXECUTABLE := $(call tool_path,$(OBJDUMP))

.PHONY: verify asm check-asm-tools
verify: build check-qemu
	$(call run_program,compiler-auto-vec,count,--check)
ifneq ($(filter rvv,$(BUILD_MODES)),)
	$(call run_program,rvv,count,--check)
endif
ifeq ($(DRY_RUN),0)
	@$(PRINT_STATUS) pass verify $(call sh_quote,$(PROGRAM_NAME))
endif

check-asm-tools:
	@$(CHECK_INPUTS) --label $(call sh_quote,$(PROGRAM_NAME)/asm) \
	  --tool NM $(call sh_quote,$(NM_EXECUTABLE)) --tool OBJDUMP $(call sh_quote,$(OBJDUMP_EXECUTABLE))

define dump_plane_count
@$(RUN_COMMAND) --phase asm --label $(call sh_quote,$(PROGRAM_NAME)/$(1)) $(PREVIEW_OPTION) \
  --log $(call sh_quote,$(TOPIC_LOG_ROOT)/count-$(1).asm) -- \
  env PYTHONPATH=$(call sh_quote,$(ROOT))$${PYTHONPATH:+:"$$PYTHONPATH"} \
  $(call sh_quote,$(PYTHON_EXECUTABLE)) -B $(call sh_quote,$(TOPIC_DIR)/perf/util/inspect_binary.py) \
  $(call sh_quote,$(NM_EXECUTABLE)) $(call sh_quote,$(OBJDUMP_EXECUTABLE)) $(1) $(call sh_quote,$(call binary,$(1))) $(TOPIC_VERSION)
endef

asm: build check-asm-tools
	$(call dump_plane_count,compiler-auto-vec)
ifneq ($(filter rvv,$(BUILD_MODES)),)
	$(call dump_plane_count,rvv)
endif
ifeq ($(DRY_RUN),0)
	@$(PRINT_STATUS) info asm $(call sh_quote,$(PROGRAM_NAME)) --path $(call sh_quote,$(TOPIC_LOG_ROOT))
endif
