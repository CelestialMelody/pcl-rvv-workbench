# 输入为工作台数学核、拟合系数与测试。
# 使用 make help TOPIC=common/rvv-math/atan2 查看构建、QEMU、采集和报告入口。
# 文件说明见 doc/mirror/topic/common/rvv-math/atan2/Makefile.md。
TOPIC_DIR := $(ROOT)/topic/$(TOPIC)
# 日志编号和最近板卡尝试的指针共用主题目录。
ifneq ($(filter latest-board latest-board-%,$(RUN_ID)),)
$(error RUN_ID is reserved for a board-run pointer)
endif
ifeq ($(filter verify-patch verify-pcl,$(MAKECMDGOALS)),)
ifneq ($(strip $(TOPIC_VERSION)),)
$(error standalone atan2 uses method IDs, leave TOPIC_VERSION empty)
endif
endif
GTEST_ROOT := $(DEPENDENCY_INSTALL_ROOT)/gtest

MATH_SOURCE := $(TOPIC_DIR)/experiment/atan2.cpp
MATH_INCLUDES := $(TOPIC_DIR)/experiment
MATH_FILES := $(MATH_INCLUDES)/atan2.hpp $(MATH_INCLUDES)/atan2_coefficients.hpp
override BUILD_MODES := compiler-auto-vec rvv
MATH_FLAGS := -fno-fast-math
override MODE_FLAGS_compiler-auto-vec := -U__RVV10__ $(MATH_FLAGS)
override MODE_FLAGS_rvv := -D__RVV10__ $(MATH_FLAGS)

BENCHMARKS := atan2 atan2-register atan2-mixed
BENCH ?= atan2
ifneq ($(words $(BENCH)),1)
$(error BENCH must name one of $(BENCHMARKS))
endif
ifeq ($(filter $(BENCHMARKS),$(BENCH)),)
$(error unknown BENCH '$(BENCH)'; available: $(BENCHMARKS))
endif
PROGRAM_NAME := test_rvv_math
ifneq ($(filter bench_%,$(PROGRAM_NAME)),)
include $(TOPIC_DIR)/perf/mk/bench.mk
else

TEST_SOURCES := $(sort $(wildcard $(TOPIC_DIR)/test/src/case/*.cpp))
PROGRAM_SOURCES := $(TEST_SOURCES) $(MATH_SOURCE)
TOPIC_INCLUDE_DIRS := $(MATH_INCLUDES) $(GTEST_ROOT)/include
TOPIC_REQUIRED_FILES := $(MATH_FILES) $(GTEST_ROOT)/include/gtest/gtest.h \
  $(GTEST_ROOT)/lib/libgtest.so $(GTEST_ROOT)/lib/libgtest_main.so
TOPIC_LDLIBS := -L$(GTEST_ROOT)/lib -lgtest_main -lgtest -pthread -lm
TOPIC_RUNTIME_LIBRARY_PATH := $(GTEST_ROOT)/lib

ifneq ($(filter verify-patch verify-pcl,$(MAKECMDGOALS)),)
ifneq ($(words $(MAKECMDGOALS)),1)
$(error run verify-patch or verify-pcl separately)
endif
TOPIC_VERSION_FILES := common/include/pcl/common/impl/rvv_math.hpp test/common/test_rvv_math.cpp
ifeq ($(MAKECMDGOALS),verify-patch)
TOPIC_VERSION_OPTIONS :=
else
TOPIC_VERSION ?= pcl
TOPIC_VERSION_OPTIONS := pcl
endif
include $(ROOT)/mk/topic-version.mk

ifeq ($(MAKECMDGOALS),verify-patch)
# 工作台数组与寄存器逐项比较。这里只需重放实现头。
PCL_PATCH_FILES := common/include/pcl/common/impl/rvv_math.hpp
PCL_BASE_PATCHES := $(filter %/rvv_math.hpp.patch,$(PCL_BASE_PATCHES))
PCL_PATCHES := $(filter %/rvv_math.hpp.patch,$(PCL_PATCHES))
TOPIC_INCLUDE_DIRS := $(PCL_OVERLAY_ROOT)/common/include $(TOPIC_INCLUDE_DIRS)
override MODE_FLAGS_rvv += -DWORKBENCH_CHECK_ATAN2_PATCH
.PHONY: verify-patch
verify-patch: verify
else
# 原生测试源和数学头必须来自同一版本，单独命名程序以免与数组驱动混用。
override BUILD_MODES := rvv
PROGRAM_NAME := test_pcl_atan2
MATH_ROOT := $(if $(TOPIC_PATCH_VERSION),$(PCL_OVERLAY_ROOT),$(PCL_SOURCE_ROOT))
PROGRAM_SOURCES := $(MATH_ROOT)/test/common/test_rvv_math.cpp
TOPIC_INCLUDE_DIRS := $(MATH_ROOT)/common/include $(PCL_SOURCE_ROOT)/common/include \
  $(PCL_INSTALL_ROOT)/include/pcl-1.15 $(PCL_SOURCE_ROOT)/test/include \
  $(DEPENDENCY_INSTALL_ROOT)/eigen/include/eigen3 $(DEPENDENCY_INSTALL_ROOT)/boost/include $(GTEST_ROOT)/include
TOPIC_REQUIRED_FILES := $(if $(filter pcl,$(TOPIC_VERSION)),$(addprefix $(PCL_SOURCE_ROOT)/,$(TOPIC_VERSION_FILES))) \
  $(PCL_INSTALL_ROOT)/include/pcl-1.15/pcl/pcl_config.h $(PCL_SOURCE_ROOT)/test/include/pcl/test/gtest.h \
  $(GTEST_ROOT)/lib/libgtest.so $(GTEST_ROOT)/lib/libgtest_main.so
.PHONY: verify-pcl
verify-pcl: build check-qemu
	$(call run_math_test,rvv,native,$(call sh_quote,--gtest_filter=$(or $(TEST_FILTER),RVVMath.Atan2*)))
endif

# 上游没有这两个文件。只在两者都缺失时从本主题的固定前置补丁开始。
ifeq ($(TOPIC_VERSION),v1)
ifeq ($(wildcard $(addprefix $(PCL_SOURCE_ROOT)/,$(TOPIC_VERSION_FILES))),)
PCL_PATCH_FILES := $(TOPIC_VERSION_FILES) common/CMakeLists.txt test/common/CMakeLists.txt
PCL_BASE_PATCHES := $(TOPIC_DIR)/baseline/upstream.patch
PCL_PATCHES := $(PCL_BASE_PATCHES) $(PCL_PATCHES)
endif
endif
endif

include $(ROOT)/mk/topic.mk

GTEST_ARGS := --gtest_color=no --gtest_fail_if_no_test_linked --gtest_fail_if_no_test_selected
TEST_FILTER ?=
TEST_MODE ?= rvv
TEST_DETAIL ?= 0
ifneq ($(TEST_DETAIL),0)
ifneq ($(TEST_DETAIL),1)
$(error TEST_DETAIL must be 0 or 1)
endif
endif
ifneq ($(filter $(TEST_MODE),$(BUILD_MODES)),$(TEST_MODE))
$(error TEST_MODE must be compiler-auto-vec or rvv)
endif
ifneq ($(words $(TEST_MODE)),1)
$(error TEST_MODE must name one mode)
endif

# 诊断仍由公共运行器完整落盘，日常回显取 GoogleTest 的实际通过数。
define show_test_count
@counts=$$(sed -nE 's/^\[  PASSED  \] ([0-9]+ tests?)\.$$/\1 passed/p' \
  $(call sh_quote,$(TOPIC_LOG_ROOT)/verify-$(1)-$(2).log)); \
if [[ -n "$$counts" ]]; then \
  $(PRINT_STATUS) info test $(call sh_quote,$(1)) --detail "$$counts"; \
fi
endef

define run_math_test
$(call run_program,$(1),$(2),$(GTEST_ARGS) $(3),$(if $(filter 0,$(TEST_DETAIL)),log-only))
$(if $(filter 0:0,$(DRY_RUN):$(TEST_DETAIL)),$(call show_test_count,$(1),$(2)))
endef

.PHONY: verify list-tests fit list-benches perf-build perf-check perf-asm perf-summary
list-tests:
	@printf '%s\n' $(patsubst $(ROOT)/%,%,$(TEST_SOURCES))

verify: build check-qemu
ifeq ($(strip $(TEST_FILTER)),)
	$(call run_math_test,compiler-auto-vec,precision)
	$(call run_math_test,rvv,precision)
else
	$(call run_math_test,$(TEST_MODE),selection,$(call sh_quote,--gtest_filter=$(TEST_FILTER)))
endif
ifeq ($(DRY_RUN),0)
	@$(PRINT_STATUS) info qemu $(TOPIC) --path $(call sh_quote,$(TOPIC_LOG_ROOT))
	@$(PRINT_STATUS) pass verify $(TOPIC)
endif

TOPIC_HELP := '  BENCH=atan2-register | atan2-mixed   Compare standard, array and register loops' \
  '  make verify-pcl          Check native atan2 tests (pcl by default, v1 to replay)' \
  '  make verify-patch        Compare the isolated Split-17 header (TOPIC_VERSION=v1)' \
  '  make fit                 Rebuild and verify atan2 coefficients' \
  '  make list-benches       List the math benchmark IDs' \
  '  make perf-build         Build both modes (BENCH=$(BENCH))' \
  '  make perf-check         Check arrays in QEMU (BENCH=atan2)' \
  '  make perf-asm           Disassemble the linked math kernels' \
  '  make check-board        Check the physical RVV board and CPU affinity' \
  '  make board-benchmark    Measure rotating paired rounds (BENCH=atan2)' \
  '  make report | make report-detail | make plot    Review a board run (RUN_ID=...)' \
  '  make print-run-id | make print-run-dir   Locate the latest board run for BENCH' \
  '  make perf-summary SAMPLE_FILE=path/to/sample.jsonl   Summarize paired samples'

FIT_PYTHON ?= $(PYTHON)
FIT_EXECUTABLE := $(call tool_path,$(FIT_PYTHON))
FIT_RESULT := $(TOPIC_LOG_ROOT)/fit.json
FIT_PROTECTED_DIRS := $(wildcard $(TOPIC_DIR)/ $(PCL_SOURCE_ROOT)/ \
  $(PCL_INSTALL_ROOT)/ $(DEPENDENCY_INSTALL_ROOT)/)

fit:
	@$(CHECK_INPUTS) --label $(call sh_quote,$(TOPIC)/fit) \
	  --tool FIT_PYTHON $(call sh_quote,$(FIT_EXECUTABLE)) --name RUN_ID $(call sh_quote,$(RUN_ID)) \
	  --output LOG_ROOT $(call sh_quote,$(TOPIC_LOG_ROOT)) \
	  $(foreach dir,$(FIT_PROTECTED_DIRS),--directory readonly $(call sh_quote,$(dir)))
	@$(RUN_COMMAND) --phase fit --label $(call sh_quote,atan2) $(PREVIEW_OPTION) \
	  --log $(call sh_quote,$(TOPIC_LOG_ROOT)/fit.log) -- env OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1 \
	  $(call sh_quote,$(FIT_EXECUTABLE)) -B $(call sh_quote,$(TOPIC_DIR)/fit/fit.py) \
	  $(call sh_quote,$(FIT_RESULT)) $(call sh_quote,$(RUN_ID))

list-benches:
	@printf '%s\n' $(BENCHMARKS)

perf-build: perf_goal := build
perf-check: perf_goal := verify
perf-asm: perf_goal := asm
perf-build perf-check perf-asm:
	@$(MAKE) --no-print-directory -f $(call sh_quote,$(ROOT)/Makefile) \
	  PROGRAM_NAME=bench_$(BENCH) RUN_ID=$(call sh_quote,$(RUN_ID)) $(perf_goal)

include $(TOPIC_DIR)/perf/mk/board.mk
endif
