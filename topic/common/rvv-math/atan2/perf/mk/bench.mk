# 从根运行 make perf-build、perf-check 或 perf-asm TOPIC=common/rvv-math/atan2 BENCH=atan2。
# 输出两模式 ELF、QEMU 结果和相应热函数反汇编。
PROGRAM_SOURCES := $(TOPIC_DIR)/perf/src/bench_math.cpp $(MATH_SOURCE)
TOPIC_INCLUDE_DIRS := $(MATH_INCLUDES) $(ROOT)/util/lib/cpp
TOPIC_REQUIRED_FILES := $(MATH_FILES)
TOPIC_LDLIBS := -lm
TOPIC_BUILD_ROOT := $(TOPIC_BUILD_ROOT)/perf/$(BENCH)
TOPIC_LOG_ROOT := $(or $(MATH_BOARD_BUILD_LOG),$(TOPIC_LOG_ROOT)/perf/$(BENCH))
# 对照任务单独构建。两种模式用相同标志，只有 RVV 侧调用寄存器助手。
ifneq ($(BENCH),atan2)
override CPPFLAGS += -DMATH_REGISTER
ifeq ($(BENCH),atan2-mixed)
override CPPFLAGS += -DMATH_MIXED
endif
TOPIC_INCLUDE_DIRS := $(PCL_SOURCE_ROOT)/common/include $(TOPIC_INCLUDE_DIRS)
TOPIC_REQUIRED_FILES += $(PCL_SOURCE_ROOT)/common/include/pcl/common/impl/rvv_math.hpp
endif
include $(ROOT)/mk/topic.mk

OBJDUMP ?= $(CROSS_PREFIX)objdump
OBJDUMP_EXECUTABLE := $(call tool_path,$(OBJDUMP))
.PHONY: verify asm check-objdump
verify: build check-qemu
	$(call run_program,compiler-auto-vec,$(BENCH),--check)
	$(call run_program,rvv,$(BENCH),--check)
ifeq ($(DRY_RUN),0)
	@$(PRINT_STATUS) info qemu $(PROGRAM_NAME) --path $(call sh_quote,$(TOPIC_LOG_ROOT))
	@$(PRINT_STATUS) pass verify $(PROGRAM_NAME)
endif

check-objdump:
	@$(CHECK_INPUTS) --label $(PROGRAM_NAME)/asm --tool OBJDUMP $(call sh_quote,$(OBJDUMP_EXECUTABLE))

define dump_math
@$(RUN_COMMAND) --phase asm --label $(PROGRAM_NAME)/$(1) $(PREVIEW_OPTION) \
  --log $(call sh_quote,$(TOPIC_LOG_ROOT)/$(BENCH)-$(1).asm) -- \
  $(call sh_quote,$(PYTHON_EXECUTABLE)) -B $(call sh_quote,$(TOPIC_DIR)/perf/util/inspect_binary.py) \
  $(call sh_quote,$(OBJDUMP_EXECUTABLE)) $(BENCH) $(1) $(call sh_quote,$(call binary,$(1)))
endef
asm: build check-objdump
	$(call dump_math,compiler-auto-vec)
	$(call dump_math,rvv)
ifeq ($(DRY_RUN),0)
	@$(PRINT_STATUS) info asm $(PROGRAM_NAME) --path $(call sh_quote,$(TOPIC_LOG_ROOT))
endif
# 文件说明见 doc/mirror/topic/common/rvv-math/atan2/perf/mk/bench.mk.md。
