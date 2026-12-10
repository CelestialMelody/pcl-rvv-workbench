# 根 Make 的 perf-check 和 perf-asm 通过此处按 BENCH 选择计时程序、核对输出和检查最终 ELF。
# 说明见 doc/mirror/topic/sample_consensus/normal-plane/count-within-distance/perf/mk/bench.mk.md。
BENCH_SOURCE := $(if $(filter count-precomputed-angle%,$(BENCH)),bench_precomputed_angle,bench_normal_plane)
PROGRAM_SOURCES := $(TOPIC_DIR)/perf/src/$(BENCH_SOURCE).cpp
PERF_INCLUDE := $(TOPIC_DIR)/perf/include
TOPIC_BUILD_ROOT := $(TOPIC_BUILD_ROOT)/perf/$(BENCH)
TOPIC_LOG_ROOT := $(or $(COUNT_BOARD_BUILD_LOG),$(TOPIC_LOG_ROOT)/perf/$(BENCH))
TOPIC_INCLUDE_DIRS := $(PERF_INCLUDE) $(ROOT)/util/lib/cpp $(COUNT_INCLUDES)
TOPIC_REQUIRED_FILES := $(COUNT_FILES) $(PERF_INCLUDE)/bench_normal_plane.hpp \
  $(ROOT)/util/lib/cpp/perf/timer.hpp $(PCL_LIB_DIR)/libpcl_common.so
TOPIC_LDLIBS := $(call sh_quote,$(PCL_LIB_DIR)/libpcl_common.so) -pthread -lm
TOPIC_RUNTIME_LIBRARY_PATH := $(PCL_LIB_DIR)
DATA_FLAGS := -DNORMAL_PLANE_BENCH_NAN_TAIL=$(if $(filter nan-tail,$(BENCH)),1,0) \
  $(if $(filter count-contiguous,$(BENCH)),-DNORMAL_PLANE_BENCH_CONTIGUOUS) \
  $(if $(filter %-ordered,$(BENCH)),-DNORMAL_PLANE_BENCH_ORDERED)
override MODE_FLAGS_compiler-auto-vec += $(DATA_FLAGS)
override MODE_FLAGS_rvv += $(DATA_FLAGS)

NM ?= $(CROSS_PREFIX)nm
OBJDUMP ?= $(CROSS_PREFIX)objdump
NM_EXECUTABLE := $(call tool_path,$(NM))
OBJDUMP_EXECUTABLE := $(call tool_path,$(OBJDUMP))
.PHONY: verify asm check-asm-tools
verify: build check-qemu
	$(call run_program,compiler-auto-vec,$(BENCH),--check)
ifneq ($(COUNT_VERSION),v0)
	$(call run_program,rvv,$(BENCH),--check)
endif
ifeq ($(DRY_RUN),0)
	@$(PRINT_STATUS) pass verify $(call sh_quote,$(PROGRAM_NAME))
endif

check-asm-tools:
	@$(CHECK_INPUTS) --label $(call sh_quote,$(PROGRAM_NAME)/asm) \
	  --tool NM $(call sh_quote,$(NM_EXECUTABLE)) --tool OBJDUMP $(call sh_quote,$(OBJDUMP_EXECUTABLE))

define dump_count
@$(RUN_COMMAND) --phase asm --label $(call sh_quote,$(PROGRAM_NAME)/$(1)) $(PREVIEW_OPTION) \
  --log $(call sh_quote,$(TOPIC_LOG_ROOT)/count-$(1).asm) -- \
  $(TOPIC_PYTHON) $(call sh_quote,$(TOPIC_DIR)/perf/util/inspect_binary.py) \
  $(call sh_quote,$(NM_EXECUTABLE)) $(call sh_quote,$(OBJDUMP_EXECUTABLE)) $(1) $(BENCH) $(call sh_quote,$(call binary,$(1)))
endef

asm: build check-asm-tools
	$(call dump_count,compiler-auto-vec)
ifneq ($(COUNT_VERSION),v0)
	$(call dump_count,rvv)
endif
ifeq ($(DRY_RUN),0)
	@$(PRINT_STATUS) info asm $(call sh_quote,$(PROGRAM_NAME)) --path $(call sh_quote,$(TOPIC_LOG_ROOT))
endif
