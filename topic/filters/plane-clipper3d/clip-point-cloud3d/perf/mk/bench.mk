# 输入为 BENCH 和 TOPIC_VERSION，输出为性能 ELF、仿真校验及热点反汇编。
# 从工作台根运行 make perf-build、make perf-check 或 make perf-asm。
# 说明：doc/mirror/topic/filters/plane-clipper3d/clip-point-cloud3d/perf/mk/bench.mk.md
PROGRAM_SOURCES := $(TOPIC_DIR)/perf/src/bench_clip.cpp
TOPIC_BUILD_ROOT := $(TOPIC_BUILD_ROOT)/perf/$(BENCH)
TOPIC_LOG_ROOT := $(or $(CLIP_BOARD_BUILD_LOG),$(TOPIC_LOG_ROOT)/perf/$(BENCH))
TOPIC_INCLUDE_DIRS := $(CLIP_INCLUDES) $(ROOT)/util/lib/cpp
TOPIC_REQUIRED_FILES := $(CLIP_FILES) $(ROOT)/util/lib/cpp/perf/timer.hpp
TOPIC_LDLIBS := $(filter -fopenmp,$(CLIP_FLAGS)) -pthread -lm
CLIP_DATA_FLAG := -DPLANE_CLIP_HIGH_RETENTION=$(if $(filter high-retention,$(BENCH)),1,0)
ifneq ($(filter subset-%,$(BENCH)),)
CLIP_ACCESS := $(word 2,$(subst -, ,$(BENCH)))
CLIP_RETENTION := $(word 3,$(subst -, ,$(BENCH)))
CLIP_MIN_LEVEL := $(if $(filter low,$(CLIP_RETENTION)),7,$(if $(filter high,$(CLIP_RETENTION)),1,4))
CLIP_DATA_FLAG += $(call sh_quote,-DPLANE_CLIP_BENCHMARK="$(BENCH)") \
  $(call sh_quote,-DPLANE_CLIP_SUBSET_ORDER="$(CLIP_ACCESS)") -DPLANE_CLIP_MIN_LEVEL=$(CLIP_MIN_LEVEL)
endif
override MODE_FLAGS_compiler-auto-vec += $(CLIP_DATA_FLAG)
override MODE_FLAGS_rvv += $(CLIP_DATA_FLAG)

NM ?= $(CROSS_PREFIX)nm
OBJDUMP ?= $(CROSS_PREFIX)objdump
NM_EXECUTABLE := $(call tool_path,$(NM))
OBJDUMP_EXECUTABLE := $(call tool_path,$(OBJDUMP))

include $(ROOT)/mk/topic.mk

.PHONY: verify asm check-asm-tools
verify: build check-qemu
	$(call run_program,compiler-auto-vec,$(BENCH),--check)
ifneq ($(TOPIC_VERSION),v0)
	$(call run_program,rvv,$(BENCH),--check)
endif
ifeq ($(DRY_RUN),0)
	@$(PRINT_STATUS) pass verify $(call sh_quote,$(PROGRAM_NAME))
endif

check-asm-tools:
	@$(CHECK_INPUTS) --label $(call sh_quote,$(PROGRAM_NAME)/asm) \
	  --tool NM $(call sh_quote,$(NM_EXECUTABLE)) --tool OBJDUMP $(call sh_quote,$(OBJDUMP_EXECUTABLE))

define inspect_clip
@$(RUN_COMMAND) --phase asm --label $(call sh_quote,$(PROGRAM_NAME)/$(1)) $(PREVIEW_OPTION) \
  --log $(call sh_quote,$(TOPIC_LOG_ROOT)/clip-$(1).asm) -- \
  $(TOPIC_PYTHON) $(call sh_quote,$(TOPIC_DIR)/perf/util/inspect_binary.py) \
  $(call sh_quote,$(NM_EXECUTABLE)) $(call sh_quote,$(OBJDUMP_EXECUTABLE)) \
  $(CLIP_SOURCE_VERSION) $(1) $(call sh_quote,$(call binary,$(1)))
endef

asm: build check-asm-tools
	$(call inspect_clip,compiler-auto-vec)
ifneq ($(TOPIC_VERSION),v0)
	$(call inspect_clip,rvv)
endif
ifeq ($(DRY_RUN),0)
	@$(PRINT_STATUS) info asm $(call sh_quote,$(PROGRAM_NAME)) --path $(call sh_quote,$(TOPIC_LOG_ROOT))
endif
