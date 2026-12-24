# 从 make perf-build、perf-check 或 perf-asm 进入，输出计数程序和热点反汇编。
# 说明见 doc/mirror/topic/sample_consensus/sphere/count-within-distance/perf/mk/bench.mk.md。
PROGRAM_SOURCES := $(TOPIC_DIR)/perf/src/bench_sphere_count.cpp \
  $(PCL_SOURCE_ROOT)/sample_consensus/src/sac_model_sphere.cpp
ifeq ($(SPHERE_LMUL),m1)
override MODE_FLAGS_rvv += -DSPHERE_M1
endif
ifneq ($(filter study-check,$(MAKECMDGOALS)),)
ifneq ($(TOPIC_VERSION),v5)
$(error study-check requires V5)
endif
TOPIC_BUILD_ROOT := $(TOPIC_BUILD_ROOT)/study
TOPIC_LOG_ROOT := $(TOPIC_LOG_ROOT)/study
SPHERE_INCLUDES += $(TOPIC_DIR)/perf/include $(ROOT)/topic/common/rvv-point-kernel/perf/include
override MODE_FLAGS_rvv += -DSPHERE_STUDY
override MODE_FLAGS_compiler-auto-vec += -DSPHERE_STUDY
.PHONY: study-check
study-check: verify asm
	$(call run_program,compiler-auto-vec,study,--study-check plain)
	$(call run_program,rvv,study,--study-check $(SPHERE_LMUL))
endif
TOPIC_BUILD_ROOT := $(TOPIC_BUILD_ROOT)/perf/count
TOPIC_LOG_ROOT := $(or $(SPHERE_BOARD_BUILD_LOG),$(TOPIC_LOG_ROOT)/perf/count)
TOPIC_INCLUDE_DIRS := $(ROOT)/util/lib/cpp $(SPHERE_INCLUDES)
TOPIC_REQUIRED_FILES := $(SPHERE_FILES) $(ROOT)/util/lib/cpp/perf/timer.hpp $(PCL_LIB_DIR)/libpcl_common.so
TOPIC_LDLIBS := $(call sh_quote,$(PCL_LIB_DIR)/libpcl_common.so) -pthread -lm
TOPIC_RUNTIME_LIBRARY_PATH := $(PCL_LIB_DIR)

NM ?= $(CROSS_PREFIX)nm
OBJDUMP ?= $(CROSS_PREFIX)objdump
NM_EXECUTABLE := $(call tool_path,$(NM))
OBJDUMP_EXECUTABLE := $(call tool_path,$(OBJDUMP))
# 性能程序使用 XYZ 相邻的 PointXYZ，直接编译 PCL 时核对当前接入的读法。
SPHERE_INDEXED_LOAD := $(if $(filter v5 pcl,$(TOPIC_VERSION)),segment,fields)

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

define dump_sphere_count
@$(RUN_COMMAND) --phase asm --label $(call sh_quote,$(PROGRAM_NAME)/$(1)) $(PREVIEW_OPTION) \
  --log $(call sh_quote,$(TOPIC_LOG_ROOT)/count-$(1).asm) -- \
  env PYTHONPATH=$(call sh_quote,$(ROOT))$${PYTHONPATH:+:"$$PYTHONPATH"} \
  $(call sh_quote,$(PYTHON_EXECUTABLE)) -B $(call sh_quote,$(TOPIC_DIR)/perf/util/inspect_binary.py) \
  $(call sh_quote,$(NM_EXECUTABLE)) $(call sh_quote,$(OBJDUMP_EXECUTABLE)) $(1) $(call sh_quote,$(call binary,$(1))) \
  --indexed-load $(SPHERE_INDEXED_LOAD) $(if $(filter v5,$(TOPIC_VERSION)),--lmul $(SPHERE_LMUL))
endef

asm: build check-asm-tools
	$(call dump_sphere_count,compiler-auto-vec)
ifneq ($(filter rvv,$(BUILD_MODES)),)
	$(call dump_sphere_count,rvv)
endif
ifeq ($(DRY_RUN),0)
	@$(PRINT_STATUS) info asm $(call sh_quote,$(PROGRAM_NAME)) --path $(call sh_quote,$(TOPIC_LOG_ROOT))
endif
