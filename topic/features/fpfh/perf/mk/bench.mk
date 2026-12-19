# 文件说明：doc/mirror/topic/features/fpfh/perf/mk/bench.mk.md
# 用途：构建两种 FPFH 加权性能程序，执行 QEMU 输出检查和反汇编。
# 输入：主题的程序、PCL 实现头副本与当前交叉配置。
# 输出：分模式二进制、.command、检查日志与反汇编日志。
# 使用：从根目录执行 make perf-check TOPIC=features/fpfh 或 make perf-asm TOPIC=features/fpfh。
PROGRAM_SOURCES := $(TOPIC_DIR)/perf/src/$(PROGRAM_NAME).cpp $(WEIGHTING_SOURCE)
TOPIC_BUILD_ROOT := $(TOPIC_BUILD_ROOT)/perf
TOPIC_INCLUDE_DIRS := $(TOPIC_DIR)/perf/include $(ROOT)/util/lib/cpp $(FPFH_INCLUDE_DIRS)
TOPIC_REQUIRED_FILES := $(FPFH_REQUIRED_FILES)
TOPIC_LDLIBS := $(FPFH_LDLIBS)
TOPIC_RUNTIME_LIBRARY_PATH := $(PCL_RUNTIME_PATH)
TOPIC_LOG_ROOT := $(TOPIC_LOG_ROOT)/perf

include $(ROOT)/mk/topic.mk

OBJDUMP ?= $(CROSS_PREFIX)objdump
OBJDUMP_EXECUTABLE := $(call tool_path,$(OBJDUMP))
define dump_weighting
@$(RUN_COMMAND) --phase asm --label $(call sh_quote,$(TOPIC)/$(1)) $(PREVIEW_OPTION) \
  --log $(call sh_quote,$(TOPIC_LOG_ROOT)/weighting-$(1).asm) -- \
  $(BINARY_INSPECTOR) --objdump $(call sh_quote,$(OBJDUMP_EXECUTABLE)) --mode $(1) $(call sh_quote,$(call binary,$(1)))
endef

.PHONY: verify asm
FPFH_CHECK_PROFILE ?=
verify: build check-qemu
	$(call check_weighting,compiler-auto-vec)
	$(call run_program,compiler-auto-vec,weighting,--check $(foreach arg,$(FPFH_CHECK_PROFILE),$(call sh_quote,$(arg))))
ifneq ($(TOPIC_VERSION),v0)
	$(call check_weighting,rvv)
	$(call run_program,rvv,weighting,--check $(foreach arg,$(FPFH_CHECK_PROFILE),$(call sh_quote,$(arg))))
endif
ifeq ($(DRY_RUN),0)
	@$(PRINT_STATUS) info qemu $(PROGRAM_NAME) --path $(call sh_quote,$(TOPIC_LOG_ROOT))
	@$(PRINT_STATUS) pass verify $(PROGRAM_NAME)
endif

asm: build
	$(call dump_weighting,compiler-auto-vec)
ifneq ($(TOPIC_VERSION),v0)
	$(call dump_weighting,rvv)
endif
ifeq ($(DRY_RUN),0)
	@$(PRINT_STATUS) info asm $(PROGRAM_NAME) --path $(call sh_quote,$(TOPIC_LOG_ROOT))
endif
