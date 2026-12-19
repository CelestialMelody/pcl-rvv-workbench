# 从工作台根选择点到平面最小二乘的源码、测试和板卡任务。
# 用 make help TOPIC=registration/point-to-plane-lls/estimate-rigid-transformation 查看入口。
# 文件说明见 doc/mirror/topic/registration/point-to-plane-lls/estimate-rigid-transformation/Makefile.md。
TOPIC_DIR := $(ROOT)/topic/$(TOPIC)
LLS_CURRENT_VERSION := v6
TOPIC_VERSION ?= $(LLS_CURRENT_VERSION)
TOPIC_ADOPTED_PATCH_VERSION ?= $(LLS_CURRENT_VERSION)
TOPIC_VERSION_OPTIONS := v0 pcl
TOPIC_VERSION_FILES := registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls.hpp
include $(ROOT)/mk/topic-version.mk

LLS_OVERLAY_INCLUDE = $(PCL_OVERLAY_ROOT)/registration/include
override MODE_FLAGS_compiler-auto-vec := -U__RVV10__
override MODE_FLAGS_rvv = -D__RVV10__ $(if $(TOPIC_PATCH_VERSION),-I$(call sh_quote,$(LLS_OVERLAY_INCLUDE)))

COMMON_HEADERS := $(PCL_SOURCE_ROOT)/common/include
REGISTRATION_HEADERS := $(PCL_SOURCE_ROOT)/registration/include
PCL_HEADERS := $(PCL_INSTALL_ROOT)/include/pcl-1.15
PCL_LIB_DIR := $(PCL_INSTALL_ROOT)/lib
EIGEN_HEADERS := $(DEPENDENCY_INSTALL_ROOT)/eigen/include/eigen3
BOOST_HEADERS := $(DEPENDENCY_INSTALL_ROOT)/boost/include
LLS_INCLUDES := $(REGISTRATION_HEADERS) $(COMMON_HEADERS) $(PCL_HEADERS) $(EIGEN_HEADERS) $(BOOST_HEADERS)
LLS_FILES := $(PCL_HEADERS)/pcl/pcl_config.h $(EIGEN_HEADERS)/Eigen/Core \
  $(REGISTRATION_HEADERS)/pcl/registration/transformation_estimation_point_to_plane_lls.h \
  $(PCL_SOURCE_ROOT)/$(TOPIC_VERSION_FILES) $(PCL_LIB_DIR)/libpcl_common.so
ifneq ($(TOPIC_VERSION),v0)
LLS_FILES += $(COMMON_HEADERS)/pcl/rvv_point_traits.h
endif

ifneq ($(filter v4 v5 v6 pcl,$(TOPIC_VERSION)),)
LLS_FILES += $(COMMON_HEADERS)/pcl/rvv_point_load.h $(COMMON_HEADERS)/pcl/impl/rvv_point_load.hpp
endif

LLS_PAIR_VARIANTS := contiguous local random near-degenerate near-degenerate-random
BENCHMARKS := point-normal pointxyz-to-pointnormal pointxyz-to-pointxyzinormal \
  $(foreach pairing,corrs source-indices both-indices,$(addprefix $(pairing)-,$(LLS_PAIR_VARIANTS)))
BENCH ?= pointxyz-to-pointnormal
ifneq ($(words $(BENCH)),1)
$(error BENCH must name one of $(BENCHMARKS))
endif
ifeq ($(filter $(BENCHMARKS),$(BENCH)),)
$(error unknown BENCH '$(BENCH)'; available: $(BENCHMARKS))
endif

PROGRAM_NAME := test_point_to_plane_lls
ifeq ($(PROGRAM_NAME),bench_$(BENCH))
include $(TOPIC_DIR)/perf/mk/bench.mk
else
empty :=
space := $(empty) $(empty)
TEST_ROOT := $(PCL_SOURCE_ROOT)/test
GTEST_ROOT := $(DEPENDENCY_INSTALL_ROOT)/gtest
TEST_LIB_DIRS := $(PCL_LIB_DIR) $(foreach dep,gtest boost zlib libpng flann lz4,$(DEPENDENCY_INSTALL_ROOT)/$(dep)/lib)
TEST_SCAN := $(TEST_ROOT)/bun0.pcd
PROGRAM_SOURCES := $(sort $(wildcard $(TOPIC_DIR)/test/src/case/*.cpp))
# 与原生 registration_api 共用公开行为测试。接入前的源码树仍使用本地长度检查。
LLS_NATIVE_TEST := $(TEST_ROOT)/registration/test_point_to_plane_lls.cpp
ifneq ($(findstring test_point_to_plane_lls.cpp,$(file <$(TEST_ROOT)/registration/CMakeLists.txt)),)
PROGRAM_SOURCES += $(LLS_NATIVE_TEST)
override MODE_FLAGS_compiler-auto-vec += -DLLS_NATIVE_INDEXED_TESTS
override MODE_FLAGS_rvv += -DLLS_NATIVE_INDEXED_TESTS
endif
TOPIC_INCLUDE_DIRS := $(TOPIC_DIR)/test/include $(LLS_INCLUDES) $(TEST_ROOT)/include $(GTEST_ROOT)/include
TOPIC_REQUIRED_FILES := $(LLS_FILES) $(TEST_SCAN) $(TEST_ROOT)/include/pcl/test/gtest.h \
  $(GTEST_ROOT)/include/gtest/gtest.h $(GTEST_ROOT)/lib/libgtest.so $(GTEST_ROOT)/lib/libgtest_main.so \
  $(addprefix $(PCL_LIB_DIR)/libpcl_,$(addsuffix .so,features search kdtree io))
TOPIC_LDLIBS := $(foreach dir,$(TEST_LIB_DIRS),-L$(call sh_quote,$(dir)) -Wl,-rpath-link,$(call sh_quote,$(dir))) \
  -lgtest_main -lgtest -lpcl_features -lpcl_search -lpcl_io -lpcl_common -pthread -lm
TOPIC_RUNTIME_LIBRARY_PATH := $(subst $(space),:,$(TEST_LIB_DIRS))
LLS_IMPLEMENTATION := $(if $(filter pcl,$(TOPIC_VERSION)),$(TOPIC_ADOPTED_PATCH_VERSION),$(TOPIC_VERSION))
ifneq ($(filter v5 v6,$(LLS_IMPLEMENTATION)),)
override MODE_FLAGS_rvv += -DLLS_INDEXED_CANDIDATE
endif
ifeq ($(LLS_IMPLEMENTATION),v6)
override MODE_FLAGS_rvv += -DLLS_DIRECT_RETRY
endif
ifneq ($(filter v1 v2,$(LLS_IMPLEMENTATION)),)
override MODE_FLAGS_rvv += -DLLS_EXPECT_FLOAT_ACCUMULATION
endif
ifneq ($(filter v1 v2 v3,$(LLS_IMPLEMENTATION)),)
override MODE_FLAGS_rvv += -DLLS_SUBTRACT_COORDINATES
endif
ifeq ($(LLS_IMPLEMENTATION),v1)
override MODE_FLAGS_rvv += -DLLS_EXPECT_LEGACY_OVERFLOW
endif
endif

include $(ROOT)/mk/topic.mk

ifneq ($(PROGRAM_NAME),bench_$(BENCH))
TEST_FILTER ?=
TEST_MODE ?=
ifneq ($(strip $(TEST_MODE)),)
ifneq ($(words $(TEST_MODE)),1)
$(error TEST_MODE must name one of $(BUILD_MODES))
endif
ifeq ($(filter $(TEST_MODE),$(BUILD_MODES)),)
$(error TEST_MODE must name one of $(BUILD_MODES))
endif
endif
TEST_MODES := $(or $(TEST_MODE),$(BUILD_MODES))
# 普通模式验证已知变换。旧向量版本仍可显式选择新回归，复现历史偏差。
indexed_filter := PointToPlaneLLSIndexed.*:PCL.TransformationEstimationPointToPlaneLLSIndexed
ordinary_filter := PointToPlaneLLS.*:PointToPlaneLLSConditioning.*:PointToPlaneLLSAccumulation.*:PointToPlaneLLSProjection.*:$(indexed_filter)
vector_filter := PointToPlaneLLS.*:PointToPlaneLLSRVV.*:$(indexed_filter)
ifneq ($(filter v2 v3 v4 v5 v6,$(LLS_IMPLEMENTATION)),)
vector_filter := $(vector_filter):PointToPlaneLLSConditioning.*
endif
ifneq ($(filter v3 v4 v5 v6,$(LLS_IMPLEMENTATION)),)
vector_filter := $(vector_filter):PointToPlaneLLSAccumulation.*
endif
ifneq ($(filter v4 v5 v6,$(LLS_IMPLEMENTATION)),)
vector_filter := $(vector_filter):PointToPlaneLLSProjection.*
endif
default_test_filter = $(if $(filter rvv,$(1)),$(vector_filter),$(ordinary_filter))
test_args = --gtest_color=no --gtest_fail_if_no_test_linked --gtest_fail_if_no_test_selected \
  $(call sh_quote,--gtest_filter=$(or $(TEST_FILTER),$(call default_test_filter,$(1))))

.PHONY: list-tests verify list-benches perf-build perf-check perf-asm
list-tests:
	@printf '%s\n' $(foreach source,$(PROGRAM_SOURCES),$(call sh_quote,$(source)))

verify: export PCL_LLS_SCAN := $(TEST_SCAN)
ifeq ($(DRY_RUN),1)
verify: build check-qemu
else
verify: $(foreach mode,$(TEST_MODES),$(call binary,$(mode))) check-qemu
endif
ifneq ($(filter compiler-auto-vec,$(TEST_MODES)),)
	$(call run_program,compiler-auto-vec,lls,$(call test_args,compiler-auto-vec))
endif
ifneq ($(filter rvv,$(TEST_MODES)),)
	$(call run_program,rvv,lls,$(call test_args,rvv))
endif
ifeq ($(DRY_RUN),0)
	@$(PRINT_STATUS) pass verify $(call sh_quote,$(TOPIC))
endif

list-benches:
	@printf '%s\n' $(BENCHMARKS)

perf-build: perf_goal := build
perf-check: perf_goal := verify
perf-asm: perf_goal := asm
perf-build perf-check perf-asm:
	@$(MAKE) --no-print-directory -f $(call sh_quote,$(ROOT)/Makefile) \
	  PROGRAM_NAME=bench_$(BENCH) BENCH=$(BENCH) RUN_ID=$(call sh_quote,$(RUN_ID)) $(perf_goal)

TOPIC_HELP := $(TOPIC_VERSION_HELP) \
  '  make verify TEST_FILTER=Suite.Case TEST_MODE=rvv   Run a selected case' \
  '  make list-benches | make perf-check | make perf-asm   Select and check a workload' \
  '  make check-board | make board-benchmark              Check or measure the physical board' \
  '  make report | make report-detail | make plot          Review a board run (RUN_ID=...)' \
  '  make print-run-id | make print-run-dir                Locate a board run'

include $(TOPIC_DIR)/perf/mk/board.mk
endif
