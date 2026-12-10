# 编译当前 PCL 普通选点和版本化头文件副本，复用原生 RANSAC 驱动运行具名测试。
# 从工作台根运行 make help TOPIC=sample_consensus/normal-plane/select-within-distance。
# 说明见 doc/mirror/topic/sample_consensus/normal-plane/select-within-distance/Makefile.md。
TOPIC_DIR := $(ROOT)/topic/$(TOPIC)
SELECT_CURRENT_VERSION := v8
SELECT_VERSION ?= $(SELECT_CURRENT_VERSION)
SELECT_PATCH_VERSIONS := v1 v2 v3 v4 v5 v6 v7 v8
SELECT_VERSIONS := v0 $(SELECT_PATCH_VERSIONS) pcl
ifneq ($(words $(SELECT_VERSION)),1)
$(error SELECT_VERSION must name one of $(SELECT_VERSIONS))
endif
ifeq ($(SELECT_VERSION),v0)
override BUILD_MODES := compiler-auto-vec
else ifeq ($(SELECT_VERSION),pcl)
override BUILD_MODES := compiler-auto-vec rvv
else ifneq ($(filter $(SELECT_PATCH_VERSIONS),$(SELECT_VERSION)),)
override BUILD_MODES := compiler-auto-vec rvv
PCL_PATCH_FILES := sample_consensus/include/pcl/sample_consensus/sac_model_normal_plane.h \
  sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_plane.hpp
PCL_PATCHES := $(TOPIC_DIR)/patch/$(SELECT_VERSION)/sac_model_normal_plane.h.patch \
  $(TOPIC_DIR)/patch/$(SELECT_VERSION)/sac_model_normal_plane.hpp.patch
PCL_BASE_PATCHES := $(TOPIC_DIR)/patch/$(SELECT_CURRENT_VERSION)/sac_model_normal_plane.h.patch \
  $(TOPIC_DIR)/patch/$(SELECT_CURRENT_VERSION)/sac_model_normal_plane.hpp.patch
SELECT_OVERLAY_INCLUDE = $(PCL_OVERLAY_ROOT)/sample_consensus/include
else
$(error unknown SELECT_VERSION '$(SELECT_VERSION)'; available: $(SELECT_VERSIONS))
endif
TOPIC_BUILD_ROOT := $(TOPIC_BUILD_ROOT)/$(SELECT_VERSION)
TOPIC_LOG_ROOT := $(TOPIC_LOG_ROOT)/$(SELECT_VERSION)

TOPIC_PYTHON = env PYTHONPATH=$(call sh_quote,$(ROOT))$${PYTHONPATH:+:"$$PYTHONPATH"} $(call sh_quote,$(PYTHON_EXECUTABLE)) -B
PCL_SAC_HEADERS := $(PCL_SOURCE_ROOT)/sample_consensus/include
PCL_COMMON_HEADERS := $(PCL_SOURCE_ROOT)/common/include
PCL_HEADERS := $(PCL_INSTALL_ROOT)/include/pcl-1.15
PCL_LIB_DIR := $(PCL_INSTALL_ROOT)/lib
PCL_TEST_DIR := $(PCL_SOURCE_ROOT)/test
PCL_TEST_SOURCE := $(PCL_TEST_DIR)/sample_consensus/test_sample_consensus_plane_models.cpp
PCL_TEST_DATA := $(PCL_TEST_DIR)/sac_plane_test.pcd
GTEST_ROOT := $(DEPENDENCY_INSTALL_ROOT)/gtest
EIGEN_DIR := $(DEPENDENCY_INSTALL_ROOT)/eigen/include/eigen3

# 两侧在驱动内实例化选点，采用相同的浮点和目标指令集选项。
# 按候选选择测试和性能输出检查的预期值。
SELECT_RESIDUAL_TOLERANCE := $(if $(filter v2 v3 v4 v5 v6 v7 v8 pcl,$(SELECT_VERSION)),0.0001,0.0)
SELECT_DIRECT_THRESHOLD := $(if $(filter v4 v5 v6 v7 v8 pcl,$(SELECT_VERSION)),1,0)
SELECT_DIRECT_INPUT_FORMULA := $(if $(filter v7 v8 pcl,$(SELECT_VERSION)),1,0)
SELECT_FLAGS := -DPCL_NO_PRECOMPILE -fno-fast-math -ffp-contract=off \
  -DNORMAL_PLANE_SELECT_RESIDUAL_TOLERANCE=$(SELECT_RESIDUAL_TOLERANCE) \
  -DNORMAL_PLANE_SELECT_DIRECT_THRESHOLD=$(SELECT_DIRECT_THRESHOLD) \
  -DNORMAL_PLANE_SELECT_DIRECT_INPUT_FORMULA=$(SELECT_DIRECT_INPUT_FORMULA)
override MODE_FLAGS_compiler-auto-vec := -U__RVV10__ $(SELECT_FLAGS)
override MODE_FLAGS_rvv = -D__RVV10__ $(SELECT_FLAGS) $(if $(SELECT_OVERLAY_INCLUDE),-I$(call sh_quote,$(SELECT_OVERLAY_INCLUDE)))
SELECT_INCLUDES := $(PCL_SAC_HEADERS) $(PCL_COMMON_HEADERS) $(PCL_HEADERS) \
  $(EIGEN_DIR) $(DEPENDENCY_INSTALL_ROOT)/boost/include
SELECT_FILES := $(PCL_HEADERS)/pcl/pcl_config.h $(EIGEN_DIR)/Eigen/Core \
  $(PCL_SAC_HEADERS)/pcl/sample_consensus/sac_model_plane.h \
  $(PCL_SAC_HEADERS)/pcl/sample_consensus/sac_model_normal_plane.h \
  $(PCL_SAC_HEADERS)/pcl/sample_consensus/impl/sac_model_normal_plane.hpp \
  $(PCL_COMMON_HEADERS)/pcl/rvv_point_traits.h $(PCL_COMMON_HEADERS)/pcl/rvv_point_load.h

BENCHMARKS := select select-dense
BENCH ?= select
ifneq ($(words $(BENCH)),1)
$(error BENCH must name one of $(BENCHMARKS))
endif
ifeq ($(filter $(BENCHMARKS),$(BENCH)),)
$(error unknown BENCH '$(BENCH)'; available: $(BENCHMARKS))
endif

PROGRAM_NAME := test_normal_plane_select
ifeq ($(PROGRAM_NAME),bench_$(BENCH))
include $(TOPIC_DIR)/perf/mk/bench.mk
else
empty :=
space := $(empty) $(empty)
LIB_DIRS := $(PCL_LIB_DIR) $(foreach dep,gtest boost zlib libpng,$(DEPENDENCY_INSTALL_ROOT)/$(dep)/lib)
SELECT_CASES := $(sort $(wildcard $(TOPIC_DIR)/test/src/case/*.cpp))
ifeq ($(filter v5 v6 v7 v8 pcl,$(SELECT_VERSION)),)
SELECT_CASES := $(filter-out %/test_plane_direction.cpp,$(SELECT_CASES))
endif
ifeq ($(SELECT_VERSION),v2)
# 这个历史候选有意按整段普通回退，调用级验收不要求保存同段的向量残差。
SELECT_CASES := $(filter-out %/test_mixed_order.cpp,$(SELECT_CASES))
endif
PROGRAM_SOURCES := $(PCL_TEST_SOURCE) $(SELECT_CASES)
TOPIC_INCLUDE_DIRS := $(TOPIC_DIR)/test/include $(SELECT_INCLUDES) $(PCL_TEST_DIR)/include $(GTEST_ROOT)/include
TOPIC_REQUIRED_FILES := $(SELECT_FILES) $(PCL_TEST_DATA) \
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
TEST_FILTER ?= SampleConsensusModelNormalPlane.RANSAC:NormalPlaneSelect.*
TEST_ARGS := $(call sh_quote,$(PCL_TEST_DATA)) --gtest_color=no --gtest_fail_if_no_test_linked \
  --gtest_fail_if_no_test_selected $(call sh_quote,--gtest_filter=$(TEST_FILTER))

.PHONY: list-tests verify
list-tests:
	@printf '%s\n' $(foreach source,$(PROGRAM_SOURCES),$(call sh_quote,$(source)))

verify: build check-qemu
	$(call run_program,compiler-auto-vec,select,$(TEST_ARGS))
ifneq ($(SELECT_VERSION),v0)
	$(call run_program,rvv,select,$(TEST_ARGS))
endif
ifeq ($(DRY_RUN),0)
	@$(PRINT_STATUS) pass verify $(call sh_quote,$(TOPIC))
endif

TOPIC_HELP := '  SELECT_VERSION=$(SELECT_VERSION)     Choose from $(SELECT_VERSIONS)' \
  '  make verify TEST_FILTER=Suite.Case   Run a named test for the selected version' \
  '  make list-benches                    List selection workloads' \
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
