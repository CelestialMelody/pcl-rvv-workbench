# 用当前 PCL 模板构建双模式驱动，在 QEMU 核对内点计数并在板卡上配对计时。
# 从根目录运行 make help TOPIC=sample_consensus/normal-plane/count-within-distance，运行记录写入 log/topic/。
# 构建副本和头文件来源的说明见 doc/mirror/topic/sample_consensus/normal-plane/count-within-distance/Makefile.md。
TOPIC_DIR := $(ROOT)/topic/$(TOPIC)
COUNT_PATCH_ROOT := $(TOPIC_DIR)/patch
COUNT_PATCH_VERSIONS := $(filter-out v0,$(patsubst $(COUNT_PATCH_ROOT)/%/,%,$(wildcard $(COUNT_PATCH_ROOT)/v*/)))
COUNT_CURRENT_VERSION := v4
COUNT_VERSION ?= $(COUNT_CURRENT_VERSION)
COUNT_VERSIONS := v0 $(COUNT_PATCH_VERSIONS) pcl
ifneq ($(words $(COUNT_VERSION)),1)
$(error COUNT_VERSION must name one of $(COUNT_VERSIONS))
endif
ifeq ($(filter $(COUNT_VERSIONS),$(COUNT_VERSION)),)
$(error unknown COUNT_VERSION '$(COUNT_VERSION)'; available: $(COUNT_VERSIONS))
endif
TOPIC_BUILD_ROOT := $(TOPIC_BUILD_ROOT)/$(COUNT_VERSION)
TOPIC_LOG_ROOT := $(TOPIC_LOG_ROOT)/$(COUNT_VERSION)

TOPIC_PYTHON = env PYTHONPATH=$(call sh_quote,$(ROOT))$${PYTHONPATH:+:"$$PYTHONPATH"} $(call sh_quote,$(PYTHON_EXECUTABLE)) -B
PCL_COMMON_HEADERS := $(PCL_SOURCE_ROOT)/common/include
POINT_ACCESS_INCLUDE := $(ROOT)/topic/common/rvv-point-kernel/include
PCL_SAC_HEADERS := $(PCL_SOURCE_ROOT)/sample_consensus/include
PCL_HEADERS := $(PCL_INSTALL_ROOT)/include/pcl-1.15
PCL_LIB_DIR := $(PCL_INSTALL_ROOT)/lib
PCL_TEST_DIR := $(PCL_SOURCE_ROOT)/test
PCL_TEST_SOURCE := $(PCL_TEST_DIR)/sample_consensus/test_sample_consensus_plane_models.cpp
PCL_TEST_DATA := $(PCL_TEST_DIR)/sac_plane_test.pcd
GTEST_ROOT := $(DEPENDENCY_INSTALL_ROOT)/gtest
EIGEN_DIR := $(DEPENDENCY_INSTALL_ROOT)/eigen/include/eigen3
PCL_IMPL_PATH := pcl/sample_consensus/impl/sac_model_normal_plane.hpp
PCL_MATH_PATH := pcl/common/impl/rvv_math.hpp
PCL_PLANE_PATH := pcl/sample_consensus/sac_model_plane.h
PCL_NORMAL_PLANE_PATH := pcl/sample_consensus/sac_model_normal_plane.h
PCL_POINT_TRAITS_PATH := pcl/rvv_point_traits.h
PCL_IMPL := $(PCL_SAC_HEADERS)/$(PCL_IMPL_PATH)
PCL_MATH := $(PCL_COMMON_HEADERS)/$(PCL_MATH_PATH)
ifneq ($(filter $(COUNT_PATCH_VERSIONS),$(COUNT_VERSION)),)
PCL_PATCH_FILES := $(addprefix sample_consensus/include/,$(PCL_PLANE_PATH) $(PCL_NORMAL_PLANE_PATH) $(PCL_IMPL_PATH))
PCL_BASE_PATCHES := $(sort $(wildcard $(COUNT_PATCH_ROOT)/$(COUNT_VERSION)/*.patch))
PCL_PATCHES := $(PCL_BASE_PATCHES)
ifeq ($(strip $(PCL_PATCHES)),)
$(error COUNT_VERSION '$(COUNT_VERSION)' has no patch files)
endif
COUNT_OVERLAY_INCLUDES = $(PCL_OVERLAY_ROOT)/sample_consensus/include
ifneq ($(wildcard $(COUNT_PATCH_ROOT)/$(COUNT_VERSION)/rvv_math.hpp.patch),)
PCL_PATCH_FILES += common/include/$(PCL_MATH_PATH)
COUNT_OVERLAY_INCLUDES += $(PCL_OVERLAY_ROOT)/common/include
endif
endif

empty :=
space := $(empty) $(empty)
LIB_DIRS := $(PCL_LIB_DIR) $(foreach dep,gtest boost zlib libpng,$(DEPENDENCY_INSTALL_ROOT)/$(dep)/lib)

# 在驱动内实例化 PCL 模板，并显式保留普通浮点运算顺序。
COUNT_FLAGS := -DPCL_NO_PRECOMPILE -fno-fast-math -ffp-contract=off
ifeq ($(COUNT_VERSION),v0)
override BUILD_MODES := compiler-auto-vec
else
override BUILD_MODES := compiler-auto-vec rvv
endif
override MODE_FLAGS_compiler-auto-vec := -U__RVV10__ $(COUNT_FLAGS)
override MODE_FLAGS_rvv = -D__RVV10__ $(COUNT_FLAGS) $(foreach dir,$(COUNT_OVERLAY_INCLUDES),-I$(call sh_quote,$(dir)))

COUNT_INCLUDES := $(POINT_ACCESS_INCLUDE) $(PCL_SAC_HEADERS) $(PCL_COMMON_HEADERS) \
  $(PCL_HEADERS) $(EIGEN_DIR) $(DEPENDENCY_INSTALL_ROOT)/boost/include
COUNT_FILES := $(PCL_HEADERS)/pcl/pcl_config.h $(PCL_IMPL) $(PCL_MATH) \
  $(PCL_SAC_HEADERS)/$(PCL_PLANE_PATH) $(PCL_SAC_HEADERS)/$(PCL_NORMAL_PLANE_PATH) \
  $(PCL_COMMON_HEADERS)/$(PCL_POINT_TRAITS_PATH) \
  $(POINT_ACCESS_INCLUDE)/rvv_point_load_candidate.hpp \
  $(PCL_COMMON_HEADERS)/pcl/rvv_point_load.h $(EIGEN_DIR)/Eigen/Core

BENCHMARKS := count count-contiguous count-ordered nan-tail count-precomputed-angle count-precomputed-angle-ordered
BENCH ?= count
ifneq ($(words $(BENCH)),1)
$(error BENCH must name one of $(BENCHMARKS))
endif
ifeq ($(filter $(BENCHMARKS),$(BENCH)),)
$(error unknown BENCH '$(BENCH)'; available: $(BENCHMARKS))
endif

PROGRAM_NAME := test_normal_plane
ifeq ($(PROGRAM_NAME),bench_$(BENCH))
include $(TOPIC_DIR)/perf/mk/bench.mk
else
PROGRAM_SOURCES := $(PCL_TEST_SOURCE) $(sort $(wildcard $(TOPIC_DIR)/test/src/case/*.cpp))
TOPIC_INCLUDE_DIRS := $(TOPIC_DIR)/test/include $(COUNT_INCLUDES) $(PCL_TEST_DIR)/include $(GTEST_ROOT)/include
TOPIC_REQUIRED_FILES := $(COUNT_FILES) $(PCL_TEST_DATA) \
  $(GTEST_ROOT)/include/gtest/gtest.h $(GTEST_ROOT)/lib/libgtest.so \
  $(addprefix $(PCL_LIB_DIR)/libpcl_,$(addsuffix .so,io io_ply octree common)) \
  $(DEPENDENCY_INSTALL_ROOT)/boost/lib/libboost_iostreams.so \
  $(DEPENDENCY_INSTALL_ROOT)/libpng/lib/libpng16.so $(DEPENDENCY_INSTALL_ROOT)/zlib/lib/libz.so
TOPIC_LDLIBS := $(foreach dir,$(LIB_DIRS),-L$(dir) -Wl,-rpath-link,$(dir)) \
  -lgtest -lpcl_io -lpcl_common -pthread -lm
TOPIC_RUNTIME_LIBRARY_PATH := $(subst $(space),:,$(LIB_DIRS))
endif

include $(ROOT)/mk/topic.mk

ifneq ($(PROGRAM_NAME),bench_$(BENCH))
GTEST_ARGS := --gtest_color=no --gtest_fail_if_no_test_linked --gtest_fail_if_no_test_selected
TEST_FILTER ?=
TEST_LABEL := $(if $(strip $(TEST_FILTER)),selection,count)
TEST_ARGS := $(call sh_quote,$(PCL_TEST_DATA)) $(GTEST_ARGS) \
  $(if $(strip $(TEST_FILTER)),$(call sh_quote,--gtest_filter=$(TEST_FILTER)))

.PHONY: list-tests verify
list-tests:
	@printf '%s\n' $(foreach source,$(PROGRAM_SOURCES),$(call sh_quote,$(patsubst $(ROOT)/%,%,$(source))))

verify: build check-qemu
	$(call run_program,compiler-auto-vec,$(TEST_LABEL),$(TEST_ARGS))
ifneq ($(COUNT_VERSION),v0)
	$(call run_program,rvv,$(TEST_LABEL),$(TEST_ARGS))
endif
ifeq ($(DRY_RUN),0)
	@$(PRINT_STATUS) info qemu $(call sh_quote,$(TOPIC)) --path $(call sh_quote,$(TOPIC_LOG_ROOT))
	@$(PRINT_STATUS) pass verify $(call sh_quote,$(TOPIC))
endif

TOPIC_HELP := '  COUNT_VERSION=$(COUNT_VERSION)  Choose v0, a patch version, or pcl' \
  '  make verify TEST_FILTER=Suite.Case   Run a named test for the selected version' \
  '  make list-benches                    List the count workloads' \
  '  make perf-build | make perf-check | make perf-asm   Build or inspect BENCH=$(BENCH)' \
  '  make check-board | make board-benchmark            Check or measure the physical board' \
  '  make report | make report-detail | make plot       Review a board run (RUN_ID=...)' \
  '  make print-run-id | make print-run-dir              Locate a board run'

.PHONY: list-benches perf-build perf-check perf-asm
list-benches:
	@printf '%s\n' $(BENCHMARKS)

perf-build: perf_goal := build
perf-check: perf_goal := verify
perf-asm: perf_goal := asm
perf-build perf-check perf-asm:
	@$(MAKE) --no-print-directory -f $(call sh_quote,$(ROOT)/Makefile) \
	  PROGRAM_NAME=bench_$(BENCH) BENCH=$(BENCH) RUN_ID=$(call sh_quote,$(RUN_ID)) $(perf_goal)

include $(TOPIC_DIR)/perf/mk/board.mk
endif
