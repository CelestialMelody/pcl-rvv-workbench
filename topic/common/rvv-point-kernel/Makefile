# 用途：构建主题测试和 xyz 读写性能程序。
# 输入：test/、perf/ 中的源码、候选补丁、选定 PCL 源码和支撑安装。
# 输出：分模式的程序、对象、验证日志与性能热函数的反汇编。
# 使用：make list-tests、make verify、make list-benches、make perf-check BENCH=...。
# 文件说明：doc/mirror/topic/common/rvv-point-kernel/Makefile.md
TOPIC_DIR := $(ROOT)/topic/$(TOPIC)
POINT_HEADERS := $(addprefix common/include/pcl/,rvv_point_traits.h \
  rvv_point_load.h impl/rvv_point_load.hpp rvv_point_store.h impl/rvv_point_store.hpp)
TOPIC_VERSION_FILES := common/CMakeLists.txt $(POINT_HEADERS)
include $(ROOT)/mk/topic-version.mk
ifneq ($(TOPIC_PATCH_VERSION),)
POINT_OVERLAY_INCLUDE = $(PCL_OVERLAY_ROOT)/common/include
endif
PCL_INCLUDE_DIRS := $(PCL_SOURCE_ROOT)/common/include \
  $(PCL_INSTALL_ROOT)/include/pcl-1.15 $(DEPENDENCY_INSTALL_ROOT)/eigen/include/eigen3 \
  $(DEPENDENCY_INSTALL_ROOT)/boost/include
PCL_REQUIRED_FILES := $(PCL_INSTALL_ROOT)/include/pcl-1.15/pcl/pcl_config.h \
  $(DEPENDENCY_INSTALL_ROOT)/eigen/include/eigen3/Eigen/Core \
  $(DEPENDENCY_INSTALL_ROOT)/boost/include/boost/version.hpp \
  $(if $(filter pcl,$(TOPIC_VERSION)),$(addprefix $(PCL_SOURCE_ROOT)/,$(POINT_HEADERS)))

# 每次共享构建规则接收一个程序。性能短命令在子 Make 中选择自己的源与模式。
ACCESS_PROGRAMS := bench_access_matrix bench_access_plane bench_access_sphere capture_access_neighbors
BENCHMARKS := $(filter-out access_matrix access_plane access_sphere,$(patsubst bench_%,%,$(basename $(notdir $(wildcard $(TOPIC_DIR)/perf/src/bench_*.cpp)))))
BENCH ?= strided_xyz_load
ifneq ($(words $(BENCH)),1)
$(error BENCH must name one of $(BENCHMARKS))
endif
ifeq ($(filter $(BENCHMARKS),$(BENCH)),)
$(error unknown BENCH '$(BENCH)'; available: $(BENCHMARKS))
endif
PROGRAM_NAME := test_point_kernel
ifneq ($(filter $(ACCESS_PROGRAMS),$(PROGRAM_NAME)),)
include $(TOPIC_DIR)/perf/mk/access_build.mk
else ifneq ($(filter $(addprefix bench_,$(BENCHMARKS)),$(PROGRAM_NAME)),)
include $(TOPIC_DIR)/perf/mk/bench.mk
else
ifeq ($(TOPIC_VERSION),v0)
# V0 从普通点类型构建读写程序。接口单测需要 V1 提供的 RVV 头。
.PHONY: check-config build verify list-tests
check-config build verify:
	@$(MAKE) --no-print-directory PROGRAM_NAME=$(call sh_quote,bench_$(BENCH)) \
	  RUN_ID=$(call sh_quote,$(RUN_ID)) $@

list-tests:
	@printf '%s\n' $(call sh_quote,topic/$(TOPIC)/perf/src/bench_$(BENCH).cpp)
else
TEST_DIR := $(TOPIC_DIR)/test
CASE_DIR := $(TEST_DIR)/src/case
TEST_SOURCES := $(addprefix $(CASE_DIR)/,\
  test_field_offsets.cpp test_index_offset_bound.cpp \
  test_strided_load3.cpp test_strided_load3_m1.cpp test_indexed_load3.cpp test_indexed_store3.cpp \
  test_indexed_normal3.cpp test_strided_store3.cpp test_intensity_field.cpp \
  test_normal_field.cpp test_curvature_indexed.cpp test_strided_store4.cpp \
  test_indexed_store4.cpp test_contiguous_store.cpp test_masked_store.cpp)
COMPILE_SOURCE := $(TEST_DIR)/src/compile_api.cpp
PROGRAM_SOURCES := $(TEST_SOURCES) $(COMPILE_SOURCE)
PROGRAM_SOURCES_compiler-auto-vec := $(CASE_DIR)/test_field_offsets.cpp $(CASE_DIR)/test_index_offset_bound.cpp $(COMPILE_SOURCE)
PROGRAM_SOURCES_rvv := $(PROGRAM_SOURCES)
MODE_FLAGS_compiler-auto-vec := -U__RVV10__
MODE_FLAGS_rvv := -D__RVV10__

TOPIC_INCLUDE_DIRS := $(TEST_DIR)/include $(TOPIC_DIR)/include $(POINT_OVERLAY_INCLUDE) \
  $(PCL_INCLUDE_DIRS) $(DEPENDENCY_INSTALL_ROOT)/gtest/include
TOPIC_REQUIRED_FILES := $(PCL_REQUIRED_FILES) \
  $(TOPIC_DIR)/include/rvv_point_load_candidate.hpp \
  $(DEPENDENCY_INSTALL_ROOT)/gtest/include/gtest/gtest.h \
  $(DEPENDENCY_INSTALL_ROOT)/gtest/lib/libgtest_main.so \
  $(DEPENDENCY_INSTALL_ROOT)/gtest/lib/libgtest.so
TOPIC_LDLIBS := -L$(DEPENDENCY_INSTALL_ROOT)/gtest/lib \
  -Wl,-rpath-link,$(DEPENDENCY_INSTALL_ROOT)/gtest/lib -lgtest_main -lgtest -pthread -lm
TOPIC_RUNTIME_LIBRARY_PATH := $(DEPENDENCY_INSTALL_ROOT)/gtest/lib

include $(ROOT)/mk/topic.mk

GTEST_ARGS := --gtest_color=no --gtest_fail_if_no_test_linked --gtest_fail_if_no_test_selected
TEST_FILTER ?=
.PHONY: verify list-tests
list-tests:
	@printf '%s\n' $(foreach source,$(TEST_SOURCES),$(call sh_quote,$(patsubst $(ROOT)/%,%,$(source))))

verify: build check-qemu
ifeq ($(strip $(TEST_FILTER)),)
	$(call run_program,compiler-auto-vec,traits,$(GTEST_ARGS) '--gtest_filter=RVVPointTraits.*')
	$(call run_program,rvv,traits,$(GTEST_ARGS) '--gtest_filter=RVVPointTraits.*')
	$(call run_program,rvv,load-store,$(GTEST_ARGS) '--gtest_filter=RVVPointLoadStore.*')
else
	$(call run_program,rvv,selection,$(GTEST_ARGS) $(call sh_quote,--gtest_filter=$(TEST_FILTER)))
endif
ifeq ($(DRY_RUN),0)
	@$(PRINT_STATUS) info qemu $(call sh_quote,$(TOPIC)) --path $(call sh_quote,$(TOPIC_LOG_ROOT))
	@$(PRINT_STATUS) pass verify $(call sh_quote,$(TOPIC))
endif
endif

.PHONY: list-benches perf-build perf-check perf-asm perf-summary
list-benches:
	@printf '%s\n' $(BENCHMARKS)

TOPIC_HELP := $(TOPIC_VERSION_HELP) '  make list-benches       List the xyz benchmark IDs' \
  '  make perf-build         Build the selected benchmark (BENCH=$(BENCH))' \
  '  make perf-check         Check xyz outputs in QEMU (optional BENCH=...)' \
  '  make perf-asm           Disassemble the selected benchmark functions' \
  '  make check-board        Check physical RVV board and CPU affinity over SSH' \
  '  make board-benchmark    Build, deploy, measure paired rounds and show the report' \
  '  make report             Show medians by input size (optional RUN_ID=...)' \
  '  make report-detail      Show paired ranges and per-round measurements' \
  '  make plot               Plot a saved board run (optional RUN_ID=...)' \
  '  make print-run-id | make print-run-dir   Locate the latest board attempt' \
  '  make perf-summary SAMPLE_FILE=path/to/sample.jsonl   Summarize paired samples on the host'
perf-build: perf_goal := build
perf-check: perf_goal := verify
perf-asm: perf_goal := asm
perf-build perf-check perf-asm:
	@$(MAKE) --no-print-directory -f $(call sh_quote,$(ROOT)/Makefile) \
	  PROGRAM_NAME=$(call sh_quote,bench_$(BENCH)) RUN_ID=$(call sh_quote,$(RUN_ID)) $(perf_goal)

# 主题声明比较对象。主机汇总直接读取样本文件。
sample_file := $(value SAMPLE_FILE)
perf-summary:
	@if [[ -z $(call sh_quote,$(strip $(sample_file))) ]]; then \
	  $(PRINT_STATUS) fail summary $(TOPIC) --detail 'set SAMPLE_FILE=path/to/sample.jsonl'; exit 2; \
	fi
	@$(RUN_COMMAND) --phase summary --label $(TOPIC) $(PREVIEW_OPTION) --echo -- \
	  $(call sh_quote,$(PYTHON_EXECUTABLE)) -B $(call sh_quote,$(ROOT)/util/perf/summarize.py) \
	  --benchmark $(call sh_quote,$(BENCH)) --baseline compiler-auto-vec \
	  --candidate field-wise --candidate segment -- $(call sh_quote,$(call root_path,$(sample_file)))

include $(TOPIC_DIR)/perf/mk/board.mk
include $(TOPIC_DIR)/perf/mk/access_workflow.mk
endif
