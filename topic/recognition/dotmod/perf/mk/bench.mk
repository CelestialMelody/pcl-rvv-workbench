# 用途：构建 DOTMOD 性能程序并检查公开分流和输出。
# 输入：打补丁的 PCL 编译单元和合成量化图生成程序。
# 输出：两份 ELF、QEMU 检查日志和反汇编。
# 使用：在工作台根运行 make perf-check 或 make perf-asm TOPIC=recognition/dotmod。
TOPIC_BUILD_ROOT := $(TOPIC_BUILD_ROOT)/perf
PROGRAM_SOURCES := $(TOPIC_DIR)/perf/src/$(PROGRAM_NAME).cpp $(DOTMOD_SUPPORT_SOURCES)
TOPIC_INCLUDE_DIRS := $(ROOT)/util/lib/cpp $(DOTMOD_INCLUDES)
TOPIC_REQUIRED_FILES := $(DOTMOD_FILES)
TOPIC_LOG_ROOT := $(TOPIC_LOG_ROOT)/perf

include $(ROOT)/mk/topic.mk

DOTMOD_ASM := --objdump $(call sh_quote,$(call tool_path,$(OBJDUMP)))
.PHONY: verify asm
verify: build check-qemu
	$(call check_dotmod,compiler-auto-vec,,symbol)
	$(call run_program,compiler-auto-vec,detect,--check)
ifneq ($(TOPIC_VERSION),v0)
	$(call check_dotmod,rvv,,symbol)
	$(call run_program,rvv,detect,--check)
endif
ifeq ($(DRY_RUN),0)
	@$(PRINT_STATUS) info qemu $(PROGRAM_NAME) --path $(call sh_quote,$(TOPIC_LOG_ROOT))
	@$(PRINT_STATUS) pass verify $(PROGRAM_NAME)
endif

asm: build
	$(call check_dotmod,compiler-auto-vec,$(DOTMOD_ASM),asm)
ifneq ($(TOPIC_VERSION),v0)
	$(call check_dotmod,rvv,$(DOTMOD_ASM),asm)
endif
ifeq ($(DRY_RUN),0)
	@$(PRINT_STATUS) info asm $(PROGRAM_NAME) --path $(call sh_quote,$(TOPIC_LOG_ROOT))
endif
