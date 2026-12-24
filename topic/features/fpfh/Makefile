# 用途：在 PCL 头文件副本上验证 FPFH 加权候选。
# 输入：PCL 原头、主题补丁、上游测试、工作台用例和支撑安装。
# 输出：两种模式的测试或性能程序、日志和实板采样产物。
# 使用：从根目录运行 make help TOPIC=features/fpfh。
# 文件说明：doc/mirror/topic/features/fpfh/Makefile.md
TOPIC_DIR := $(ROOT)/topic/$(TOPIC)
FEATURE_HEADERS := $(PCL_SOURCE_ROOT)/features/include
FPFH_CURRENT_VERSION := v3
TOPIC_VERSION ?= $(FPFH_CURRENT_VERSION)
TOPIC_ADOPTED_PATCH_VERSION ?= $(FPFH_CURRENT_VERSION)
TOPIC_VERSION_FILES := features/include/pcl/features/fpfh.h features/include/pcl/features/impl/fpfh.hpp
include $(ROOT)/mk/topic-version.mk
FPFH_SOURCE_VERSION := $(if $(filter pcl,$(TOPIC_VERSION)),$(TOPIC_ADOPTED_PATCH_VERSION),$(TOPIC_VERSION))
PCL_HEADERS := $(PCL_INSTALL_ROOT)/include/pcl-1.15
PCL_LIB_DIR := $(PCL_INSTALL_ROOT)/lib
FLANN_LIB_DIR := $(DEPENDENCY_INSTALL_ROOT)/flann/lib
LZ4_LIB_DIR := $(DEPENDENCY_INSTALL_ROOT)/lz4/lib
PCL_SUPPORT_DIRS := $(PCL_LIB_DIR) $(FLANN_LIB_DIR) $(LZ4_LIB_DIR)
empty :=
space := $(empty) $(empty)
PCL_RUNTIME_PATH := $(subst $(space),:,$(PCL_SUPPORT_DIRS))

FPFH_INCLUDE_DIRS = $(TOPIC_DIR)/test/include $(FEATURE_HEADERS) \
  $(PCL_SOURCE_ROOT)/common/include $(PCL_HEADERS) \
  $(DEPENDENCY_INSTALL_ROOT)/eigen/include/eigen3 $(DEPENDENCY_INSTALL_ROOT)/boost/include
FPFH_LINK_LIBS := $(addprefix $(PCL_LIB_DIR)/libpcl_,$(addsuffix .so,features search common))
FPFH_RUNTIME_LIBS := $(addprefix $(PCL_LIB_DIR)/libpcl_,$(addsuffix .so.1.15,features filters sample_consensus search kdtree octree common)) \
  $(FLANN_LIB_DIR)/libflann_cpp.so.1.9 $(LZ4_LIB_DIR)/liblz4.so.1
FPFH_REQUIRED_FILES := $(FEATURE_HEADERS)/pcl/features/fpfh.h \
  $(FEATURE_HEADERS)/pcl/features/impl/fpfh.hpp \
  $(PCL_HEADERS)/pcl/pcl_config.h $(DEPENDENCY_INSTALL_ROOT)/eigen/include/eigen3/Eigen/Core \
  $(DEPENDENCY_INSTALL_ROOT)/boost/include/boost/version.hpp $(FPFH_LINK_LIBS) $(FPFH_RUNTIME_LIBS)
FPFH_LDLIBS := $(FPFH_LINK_LIBS) $(foreach dir,$(PCL_SUPPORT_DIRS),-Wl,-rpath-link,$(dir)) -pthread -lm
override MODE_FLAGS_compiler-auto-vec := -U__RVV10__
override MODE_FLAGS_rvv = -D__RVV10__ $(if $(TOPIC_PATCH_VERSION),-I$(call sh_quote,$(PCL_OVERLAY_ROOT)/features/include))

NM ?= $(CROSS_PREFIX)nm
NM_EXECUTABLE := $(call tool_path,$(NM))
BINARY_INSPECTOR := $(call sh_quote,$(PYTHON_EXECUTABLE)) -B \
  $(call sh_quote,$(TOPIC_DIR)/perf/util/inspect_binary.py) --nm $(call sh_quote,$(NM_EXECUTABLE)) \
  $(if $(filter v2 v3,$(FPFH_SOURCE_VERSION)),--unified-bins) \
  $(if $(filter v3,$(FPFH_SOURCE_VERSION)),--lane-sums)
define check_weighting
@$(RUN_COMMAND) --phase symbol --label $(call sh_quote,$(TOPIC)/$(1)) $(PREVIEW_OPTION) \
  --log $(call sh_quote,$(TOPIC_LOG_ROOT)/weighting-symbol-$(1).log) -- \
  $(BINARY_INSPECTOR) $(call test_check_args,$(1)) --mode $(1) $(call sh_quote,$(call binary,$(1)))
endef

PROGRAM_NAME := test_fpfh
ifeq ($(PROGRAM_NAME),bench_weighted_spfh)
include $(TOPIC_DIR)/perf/mk/bench.mk
else
CASE_DIR := $(TOPIC_DIR)/test/src/case
PCL_TEST_DIR := $(PCL_SOURCE_ROOT)/test
GTEST_ROOT := $(DEPENDENCY_INSTALL_ROOT)/gtest
TEST_SOURCES := $(PCL_TEST_DIR)/features/test_fpfh_weighting.cpp \
  $(CASE_DIR)/test_weighted_bins.cpp $(CASE_DIR)/test_empty_neighbors.cpp \
  $(CASE_DIR)/test_variable_bins.cpp
ifneq ($(filter v2 v3,$(FPFH_SOURCE_VERSION)),)
RVV_TEST_SOURCE := $(CASE_DIR)/test_variable_rvv.cpp
else
RVV_TEST_SOURCE := $(CASE_DIR)/test_rvv_guard.cpp
endif
# 原生测试和工作台用例都直接编译所选头中的加权模板。
override CPPFLAGS += -include pcl/features/impl/fpfh.hpp
test_headers = $(if $(and $(filter rvv,$(1)),$(TOPIC_PATCH_VERSION)),$(PCL_OVERLAY_ROOT)/features/include,$(FEATURE_HEADERS))
test_check_args = --test-headers $(call sh_quote,$(call test_headers,$(1))) \
  $(foreach obj,$(call objects,$(1)),--dependency $(call sh_quote,$(obj).d))
PROGRAM_SOURCES_compiler-auto-vec := $(TEST_SOURCES)
PROGRAM_SOURCES_rvv := $(PROGRAM_SOURCES_compiler-auto-vec) $(RVV_TEST_SOURCE)

TOPIC_INCLUDE_DIRS := $(FPFH_INCLUDE_DIRS) $(PCL_TEST_DIR)/include $(GTEST_ROOT)/include
TOPIC_REQUIRED_FILES := $(FPFH_REQUIRED_FILES) $(GTEST_ROOT)/include/gtest/gtest.h \
  $(GTEST_ROOT)/lib/libgtest_main.so $(GTEST_ROOT)/lib/libgtest.so
TOPIC_LDLIBS := -L$(GTEST_ROOT)/lib -Wl,-rpath-link,$(GTEST_ROOT)/lib -lgtest_main -lgtest $(FPFH_LDLIBS)
TOPIC_RUNTIME_LIBRARY_PATH = $(PCL_RUNTIME_PATH):$(GTEST_ROOT)/lib

include $(ROOT)/mk/topic.mk

GTEST_ARGS := --gtest_color=no --gtest_fail_if_no_test_linked --gtest_fail_if_no_test_selected
TEST_FILTER ?=
.PHONY: verify list-tests
list-tests:
	@printf '%s\n' $(foreach source,$(TEST_SOURCES) $(if $(filter rvv,$(BUILD_MODES)),$(RVV_TEST_SOURCE)),$(call sh_quote,$(patsubst $(ROOT)/%,%,$(abspath $(source)))))

verify: build check-qemu
	$(call check_weighting,compiler-auto-vec)
ifneq ($(TOPIC_VERSION),v0)
	$(call check_weighting,rvv)
endif
ifeq ($(strip $(TEST_FILTER)),)
	$(call run_program,compiler-auto-vec,weighting,$(GTEST_ARGS))
ifneq ($(TOPIC_VERSION),v0)
	$(call run_program,rvv,weighting,$(GTEST_ARGS))
endif
else
	$(call run_program,$(lastword $(BUILD_MODES)),selection,$(GTEST_ARGS) $(call sh_quote,--gtest_filter=$(TEST_FILTER)))
endif
ifeq ($(DRY_RUN),0)
	@$(PRINT_STATUS) info qemu $(call sh_quote,$(TOPIC)) --path $(call sh_quote,$(TOPIC_LOG_ROOT))
	@$(PRINT_STATUS) pass verify $(call sh_quote,$(TOPIC))
endif

.PHONY: list-benches perf-build perf-check perf-asm perf-summary
list-benches:
	@printf '%s\n' weighted_spfh

TOPIC_HELP := $(TOPIC_VERSION_HELP) '  make list-benches       List the FPFH benchmark ID' \
  '  make perf-build         Build the weighted SPFH benchmark for the selected version' \
  '  make perf-check         Check weighted SPFH outputs in QEMU' \
  '    FPFH_CHECK_PROFILE="B1 B2 B3 ORDER"   Check a selected bin and row-order profile' \
  '  make perf-asm           Inspect the linked weighting path and hot functions' \
  '  make check-board        Check physical RVV board and CPU affinity over SSH' \
  '  make board-benchmark    Build, deploy, measure paired rounds and show the report' \
  '  make report             Show medians by neighbor count (optional RUN_ID=...)' \
  '  make report-detail      Show paired ranges and per-round measurements' \
  '  make plot               Plot a saved board run (optional RUN_ID=...)' \
  '  make print-run-id | make print-run-dir   Locate the latest board attempt' \
  '  make perf-summary SAMPLE_FILE=path/to/sample.jsonl   Summarize paired samples on the host'
perf-build: perf_goal := build
perf-check: perf_goal := verify
perf-asm: perf_goal := asm
perf-build perf-check perf-asm:
	@$(MAKE) --no-print-directory -f $(call sh_quote,$(ROOT)/Makefile) \
	  PROGRAM_NAME=bench_weighted_spfh RUN_ID=$(call sh_quote,$(RUN_ID)) $(perf_goal)

sample_file := $(value SAMPLE_FILE)
perf-summary:
	@if [[ -z $(call sh_quote,$(strip $(sample_file))) ]]; then \
	  $(PRINT_STATUS) fail summary $(TOPIC) --detail 'set SAMPLE_FILE=path/to/sample.jsonl'; exit 2; \
	fi
	@$(RUN_COMMAND) --phase summary --label $(TOPIC) $(PREVIEW_OPTION) --echo -- \
	  $(call sh_quote,$(PYTHON_EXECUTABLE)) -B $(call sh_quote,$(ROOT)/util/perf/summarize.py) \
	  --benchmark weighted_spfh --baseline compiler-auto-vec --candidate rvv -- \
	  $(call sh_quote,$(call root_path,$(sample_file)))

include $(TOPIC_DIR)/perf/mk/board.mk
endif
