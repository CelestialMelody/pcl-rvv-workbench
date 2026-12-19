# 由主题 Makefile 读取，构建、检查并反汇编所选点型或配对负载。
# 文件说明见 doc/mirror/topic/registration/point-to-plane-lls/estimate-rigid-transformation/perf/mk/bench.mk.md。
PROGRAM_SOURCES := $(TOPIC_DIR)/perf/src/bench_lls.cpp
TOPIC_BUILD_ROOT := $(TOPIC_BUILD_ROOT)/perf/$(BENCH)
TOPIC_LOG_ROOT := $(or $(LLS_BOARD_BUILD_LOG),$(TOPIC_LOG_ROOT)/perf/$(BENCH))
TOPIC_INCLUDE_DIRS := $(ROOT)/util/lib/cpp $(LLS_INCLUDES)
TOPIC_REQUIRED_FILES := $(LLS_FILES) $(ROOT)/util/lib/cpp/perf/timer.hpp
TOPIC_LDLIBS := $(call sh_quote,$(PCL_LIB_DIR)/libpcl_common.so) -pthread -lm
TOPIC_RUNTIME_LIBRARY_PATH := $(PCL_LIB_DIR)
LLS_BENCH_FLAG := $(call sh_quote,-DLLS_BENCHMARK="$(BENCH)")
override MODE_FLAGS_compiler-auto-vec += $(LLS_BENCH_FLAG)
override MODE_FLAGS_rvv += $(LLS_BENCH_FLAG)

NM ?= $(CROSS_PREFIX)nm
OBJDUMP ?= $(CROSS_PREFIX)objdump
NM_EXECUTABLE := $(call tool_path,$(NM))
OBJDUMP_EXECUTABLE := $(call tool_path,$(OBJDUMP))

.PHONY: verify asm check-asm-tools
verify: build check-qemu
	$(call run_program,compiler-auto-vec,$(BENCH),--check)
ifneq ($(filter rvv,$(BUILD_MODES)),)
	$(call run_program,rvv,$(BENCH),--check)
endif
ifeq ($(DRY_RUN),0)
	@$(PRINT_STATUS) pass verify $(call sh_quote,$(PROGRAM_NAME))
endif

check-asm-tools:
	@$(CHECK_INPUTS) --label $(call sh_quote,$(PROGRAM_NAME)/asm) \
	  --tool NM $(call sh_quote,$(NM_EXECUTABLE)) --tool OBJDUMP $(call sh_quote,$(OBJDUMP_EXECUTABLE))

define dump_lls
@$(RUN_COMMAND) --phase asm --label $(call sh_quote,$(PROGRAM_NAME)/$(1)) $(PREVIEW_OPTION) \
  --log $(call sh_quote,$(TOPIC_LOG_ROOT)/lls-$(1).asm) -- \
  env PYTHONPATH=$(call sh_quote,$(ROOT)) \
  $(call sh_quote,$(PYTHON_EXECUTABLE)) -B $(call sh_quote,$(TOPIC_DIR)/perf/util/inspect_binary.py) \
  $(call sh_quote,$(NM_EXECUTABLE)) $(call sh_quote,$(OBJDUMP_EXECUTABLE)) \
  $(if $(filter pcl,$(TOPIC_VERSION)),$(TOPIC_ADOPTED_PATCH_VERSION),$(TOPIC_VERSION)) \
  $(1) $(call sh_quote,$(call binary,$(1)))
endef

asm: build check-asm-tools
	$(call dump_lls,compiler-auto-vec)
ifneq ($(filter rvv,$(BUILD_MODES)),)
	$(call dump_lls,rvv)
endif
ifeq ($(DRY_RUN),0)
	@$(PRINT_STATUS) info asm $(call sh_quote,$(PROGRAM_NAME)) --path $(call sh_quote,$(TOPIC_LOG_ROOT))
endif
