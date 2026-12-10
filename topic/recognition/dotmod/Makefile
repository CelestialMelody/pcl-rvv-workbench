# 用途：从 PCL 源码副本构建两种 DOTMOD 检测实现。
# 输入：PCL 编译单元、主题补丁、支撑安装的配置头和 GoogleTest。
# 输出：测试与性能程序、编译记录、验证日志和实板采样。
# 使用：在工作台根运行 make help TOPIC=recognition/dotmod。
TOPIC_DIR := $(ROOT)/topic/$(TOPIC)
RECOGNITION := $(PCL_SOURCE_ROOT)/recognition
TOPIC_VERSION_FILES := recognition/include/pcl/recognition/dotmod.h recognition/src/dotmod.cpp
include $(ROOT)/mk/topic-version.mk
PCL_HEADERS := $(PCL_INSTALL_ROOT)/include/pcl-1.15
BOOST_HEADERS := $(DEPENDENCY_INSTALL_ROOT)/boost/include
DOTMOD_SOURCE := $(RECOGNITION)/src/dotmod.cpp
DOTMOD_RVV_ROOT = $(if $(TOPIC_PATCH_VERSION),$(PCL_OVERLAY_ROOT)/recognition,$(RECOGNITION))
DOTMOD_SUPPORT_SOURCES := $(addprefix $(RECOGNITION)/src/,quantizable_modality.cpp mask_map.cpp)
DOTMOD_INCLUDES = $(RECOGNITION)/include \
  $(PCL_SOURCE_ROOT)/common/include $(PCL_HEADERS) $(BOOST_HEADERS)
DOTMOD_FILES := $(addprefix $(RECOGNITION)/include/pcl/recognition/,dotmod.h dot_modality.h quantized_map.h mask_map.h) \
  $(RECOGNITION)/src/dotmod.cpp $(PCL_HEADERS)/pcl/pcl_config.h $(BOOST_HEADERS)/boost/preprocessor/arithmetic/add.hpp
BENCHMARK := dotmod_detect_templates
override MODE_FLAGS_compiler-auto-vec := -U__RVV10__
override MODE_FLAGS_rvv = -D__RVV10__ $(if $(TOPIC_PATCH_VERSION),-I$(call sh_quote,$(DOTMOD_RVV_ROOT)/include))
PROGRAM_SOURCES_compiler-auto-vec = $(PROGRAM_SOURCES) $(DOTMOD_SOURCE)
PROGRAM_SOURCES_rvv = $(PROGRAM_SOURCES) $(DOTMOD_RVV_ROOT)/src/dotmod.cpp

NM ?= $(CROSS_PREFIX)nm
OBJDUMP ?= $(CROSS_PREFIX)objdump
DOTMOD_INSPECTOR := $(call sh_quote,$(PYTHON_EXECUTABLE)) -B \
  $(call sh_quote,$(TOPIC_DIR)/perf/util/inspect_binary.py) --nm $(call sh_quote,$(call tool_path,$(NM)))
define check_dotmod
@$(RUN_COMMAND) --phase $(3) --label $(call sh_quote,$(TOPIC)/$(1)) $(PREVIEW_OPTION) \
  --log $(call sh_quote,$(TOPIC_LOG_ROOT)/dotmod-$(1).$(3)) -- \
  $(DOTMOD_INSPECTOR) --mode $(1) $(2) $(call sh_quote,$(call binary,$(1)))
endef

PROGRAM_NAME ?= test_dotmod
ifeq ($(PROGRAM_NAME),bench_$(BENCHMARK))
include $(TOPIC_DIR)/perf/mk/bench.mk
else
PCL_TEST_DIR := $(PCL_SOURCE_ROOT)/test
GTEST_ROOT := $(DEPENDENCY_INSTALL_ROOT)/gtest
TEST_SOURCES := $(PCL_TEST_DIR)/recognition/test_dotmod.cpp \
  $(TOPIC_DIR)/test/src/case/test_detection_order.cpp

PROGRAM_SOURCES := $(TEST_SOURCES) $(DOTMOD_SUPPORT_SOURCES)
TOPIC_INCLUDE_DIRS := $(DOTMOD_INCLUDES) $(PCL_TEST_DIR)/include $(GTEST_ROOT)/include
TOPIC_REQUIRED_FILES := $(DOTMOD_FILES) $(PCL_TEST_DIR)/include/pcl/test/gtest.h \
  $(GTEST_ROOT)/include/gtest/gtest.h $(GTEST_ROOT)/lib/libgtest_main.so $(GTEST_ROOT)/lib/libgtest.so
TOPIC_LDLIBS := -L$(GTEST_ROOT)/lib -lgtest_main -lgtest -pthread
TOPIC_RUNTIME_LIBRARY_PATH := $(GTEST_ROOT)/lib

include $(ROOT)/mk/topic.mk

TEST_FILTER ?=
GTEST_ARGS := --gtest_color=no --gtest_fail_if_no_test_linked --gtest_fail_if_no_test_selected \
  $(if $(strip $(TEST_FILTER)),$(call sh_quote,--gtest_filter=$(TEST_FILTER)))
.PHONY: verify list-tests
list-tests:
	@printf '%s\n' $(foreach source,$(TEST_SOURCES),$(call sh_quote,$(patsubst $(ROOT)/%,%,$(abspath $(source)))))

verify: build check-qemu
	$(call check_dotmod,compiler-auto-vec,,symbol)
	$(call run_program,compiler-auto-vec,detect,$(GTEST_ARGS))
ifneq ($(TOPIC_VERSION),v0)
	$(call check_dotmod,rvv,,symbol)
	$(call run_program,rvv,detect,$(GTEST_ARGS))
endif
ifeq ($(DRY_RUN),0)
	@$(PRINT_STATUS) info qemu $(call sh_quote,$(TOPIC)) --path $(call sh_quote,$(TOPIC_LOG_ROOT))
	@$(PRINT_STATUS) pass verify $(call sh_quote,$(TOPIC))
endif

.PHONY: list-benches perf-build perf-check perf-asm perf-summary
list-benches:
	@printf '%s\n' $(BENCHMARK)

TOPIC_HELP := $(TOPIC_VERSION_HELP) '  make list-benches       List the DOTMOD benchmark ID' \
  '  make perf-build         Build the DOTMOD benchmark for the selected version' \
  '  make perf-check         Check ordered DOTMOD results in QEMU' \
  '  make perf-asm           Check the linked DOTMOD branch and hot instructions' \
  '  make check-board        Check the physical board and CPU affinity over SSH' \
  '  make board-benchmark    Build, deploy and collect paired timings' \
  '  make report             Show per-call latency and paired speedup (optional RUN_ID=...)' \
  '  make report-detail      Show the report with individual paired rounds' \
  '  make plot               Plot a saved board run (optional RUN_ID=...)' \
  '  make print-run-id | make print-run-dir   Locate the latest board attempt' \
  '  make perf-summary SAMPLE_FILE=path/to/sample.jsonl   Summarize paired samples on the host'

perf-build: perf_goal := build
perf-check: perf_goal := verify
perf-asm: perf_goal := asm
perf-build perf-check perf-asm:
	@$(MAKE) --no-print-directory -f $(call sh_quote,$(ROOT)/Makefile) \
	  PROGRAM_NAME=bench_$(BENCHMARK) RUN_ID=$(call sh_quote,$(RUN_ID)) $(perf_goal)

sample_file := $(value SAMPLE_FILE)
perf-summary:
	@if [[ -z $(call sh_quote,$(strip $(sample_file))) ]]; then \
	  $(PRINT_STATUS) fail summary $(TOPIC) --detail 'set SAMPLE_FILE=path/to/sample.jsonl'; exit 2; \
	fi
	@$(RUN_COMMAND) --phase summary --label $(TOPIC) $(PREVIEW_OPTION) --echo -- \
	  $(call sh_quote,$(PYTHON_EXECUTABLE)) -B $(call sh_quote,$(ROOT)/util/perf/summarize.py) \
	  --benchmark $(BENCHMARK) --baseline compiler-auto-vec --candidate rvv -- \
	  $(call sh_quote,$(call root_path,$(sample_file)))

include $(TOPIC_DIR)/perf/mk/board.mk
endif
